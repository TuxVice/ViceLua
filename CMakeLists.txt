cmake_minimum_required(VERSION 3.21)
project(ViceLua VERSION 0.38.0 LANGUAGES C CXX)

# the ViceHook release whose lua and luau hosts this port follows
set(VICELUA_UPSTREAM "0.38.0")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "ViceLua builds for x86-64 Linux only")
endif()

option(VICELUA_TESTS "build the offline tests" ON)
# under another project (ViceMenu, which shares the lua host): only the lua host, no luau, plugins, tests or package
if(PROJECT_IS_TOP_LEVEL)
  set(VICELUA_HOST_ONLY OFF)
else()
  set(VICELUA_HOST_ONLY ON)
endif()

# the ViceHook for Linux sdk the plugins build against: its include/ and lib/libViceHook.so
set(VICEHOOK_SDK "${CMAKE_CURRENT_SOURCE_DIR}/../ViceHook/dist/sdk" CACHE PATH "the ViceHook for Linux sdk folder")
if(NOT EXISTS "${VICEHOOK_SDK}/include/vicehook/main.h" OR NOT EXISTS "${VICEHOOK_SDK}/lib/libViceHook.so")
  message(FATAL_ERROR "no ViceHook for Linux sdk at ${VICEHOOK_SDK}: build and install ViceHook, or pass -DVICEHOOK_SDK=<dir>")
endif()
add_library(vicehook SHARED IMPORTED GLOBAL)
set_target_properties(vicehook PROPERTIES
  IMPORTED_LOCATION "${VICEHOOK_SDK}/lib/libViceHook.so"
  IMPORTED_NO_SONAME OFF
  INTERFACE_INCLUDE_DIRECTORIES "${VICEHOOK_SDK}/include")
add_library(vicehook_headers INTERFACE)
target_include_directories(vicehook_headers INTERFACE "${VICEHOOK_SDK}/include")

set(VL_WARNINGS -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  # a library whose inline statics are gnu unique objects can't be unloaded, and a plugin reload needs it gone
  set(VL_NO_UNIQUE -fno-gnu-unique)
endif()

# ---- lua 5.4.7, vendored in third_party/lua -------------------------------------------------------------------
# compiled as c++, so a lua error unwinds through the host's c++ frames and runs their destructors
set(LUA_SOURCES lapi lcode lctype ldebug ldo ldump lfunc lgc llex lmem lobject lopcodes lparser lstate lstring ltable
                ltm lundump lvm lzio lauxlib lbaselib lcorolib ldblib liolib lmathlib loadlib loslib lstrlib ltablib
                lutf8lib linit)
list(TRANSFORM LUA_SOURCES PREPEND ${CMAKE_CURRENT_SOURCE_DIR}/third_party/lua/)
list(TRANSFORM LUA_SOURCES APPEND .c)
set_source_files_properties(${LUA_SOURCES} PROPERTIES LANGUAGE CXX)
add_library(lua54 STATIC ${LUA_SOURCES})
target_include_directories(lua54 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/third_party/lua)
target_compile_definitions(lua54 PUBLIC LUA_USE_LINUX)
target_compile_options(lua54 PRIVATE -w)

# ---- luau 0.750, fetched at configure time ---------------------------------------------------------------------
if(NOT VICELUA_HOST_ONLY)
include(FetchContent)
# populate, not make available: only the vm and the compiler get built, not the rest of luau's targets
if(POLICY CMP0169)
  cmake_policy(SET CMP0169 OLD)
endif()
FetchContent_Declare(luau
  URL https://github.com/luau-lang/luau/archive/refs/tags/0.750.tar.gz
  URL_HASH SHA256=a9606cd79527923a1c9fb05678e81bee8fa4b3acc7e15085b965ebfbec2bf99c
  DOWNLOAD_EXTRACT_TIMESTAMP ON)
set(LUAU_BUILD_CLI OFF CACHE BOOL "" FORCE)
set(LUAU_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_GetProperties(luau)
if(NOT luau_POPULATED)
  FetchContent_Populate(luau)
endif()
add_subdirectory(${luau_SOURCE_DIR} ${luau_BINARY_DIR} EXCLUDE_FROM_ALL SYSTEM)
# luau's own code, not ours: its warnings are its maintainers'
target_compile_options(Luau.VM PRIVATE -w)
target_compile_options(Luau.Compiler PRIVATE -w)
endif()

# ---- vh.lua and lua/lib/*.lua as bytes for lua/host.cpp, made again when they change -----------------------------
set(VL_GENERATED ${CMAKE_CURRENT_BINARY_DIR}/generated)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/vh.lua)
file(READ ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/vh.lua VH_LUA_HEX HEX)
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "char(0x\\1)," VH_LUA_HEX "${VH_LUA_HEX}")
file(GLOB VH_LIB_FILES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/lua/lib/*.lua)
set(VH_LIBS "")
set(VH_LIB_LIST "")
foreach(f ${VH_LIB_FILES})
  get_filename_component(id ${f} NAME_WE)
  file(READ ${f} hex HEX)
  string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," hex "${hex}")
  string(APPEND VH_LIBS "static const unsigned char kLib_${id}[] = {${hex}0};\n")
  string(APPEND VH_LIB_LIST "{\"${id}\", reinterpret_cast<const char*>(kLib_${id}), sizeof(kLib_${id}) - 1}, ")
endforeach()
string(APPEND VH_LIBS "struct BuiltinLib { const char* name; const char* text; size_t size; };\n")
string(APPEND VH_LIBS "static const BuiltinLib kBuiltinLibs[] = {${VH_LIB_LIST}};\n")
file(CONFIGURE OUTPUT ${VL_GENERATED}/vh_lua.h
  CONTENT "// made by CMakeLists.txt from src/lua/vh.lua and src/lua/lib, do not edit\nstatic const char kVhLua[] = {${VH_LUA_HEX}0};\n${VH_LIBS}")

# ---- the hosts, without the game: what the plugins and the tests share -------------------------------------------
add_library(luahost STATIC src/lua/host.cpp)
target_include_directories(luahost PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src PRIVATE ${VL_GENERATED})
target_link_libraries(luahost PUBLIC lua54 vicehook_headers)
target_compile_options(luahost PRIVATE ${VL_WARNINGS} ${VL_NO_UNIQUE})

if(VICELUA_HOST_ONLY)
  return()
endif()

add_library(luauhost STATIC src/luau/host.cpp)
target_include_directories(luauhost PUBLIC src)
target_link_libraries(luauhost PUBLIC Luau.VM Luau.Compiler vicehook_headers)
target_compile_options(luauhost PRIVATE ${VL_WARNINGS} ${VL_NO_UNIQUE})

# ---- the plugins: ViceLua.so and ViceLuau.so, each its own library as lua 5.4 and luau share c names ---------------
set(VL_EXPORTS ${CMAKE_CURRENT_SOURCE_DIR}/src/plugins/exports.map)
foreach(plugin ViceLua ViceLuau)
  string(TOLOWER ${plugin} source)
  add_library(${plugin} SHARED src/plugins/${source}.cpp)
  set_target_properties(${plugin} PROPERTIES PREFIX "" OUTPUT_NAME ${plugin})
  target_compile_options(${plugin} PRIVATE ${VL_WARNINGS} ${VL_NO_UNIQUE})
  target_link_options(${plugin} PRIVATE -Wl,-z,defs -Wl,--version-script=${VL_EXPORTS})
  set_property(TARGET ${plugin} APPEND PROPERTY LINK_DEPENDS ${VL_EXPORTS})
  # no rpath: the loader finds libViceHook.so by its soname, among what the game has loaded already
  set_target_properties(${plugin} PROPERTIES SKIP_BUILD_RPATH ON)
endforeach()
target_link_libraries(ViceLua PRIVATE luahost vicehook)
target_link_libraries(ViceLuau PRIVATE luauhost vicehook)

# ---- tests -----------------------------------------------------------------------------------------------------
if(VICELUA_TESTS)
  enable_testing()
  add_executable(test_lua tests/lua/host.test.cpp)
  target_include_directories(test_lua PRIVATE src tests)
  target_link_libraries(test_lua PRIVATE luahost)
  target_compile_options(test_lua PRIVATE ${VL_WARNINGS})
  add_test(NAME lua COMMAND test_lua WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

  add_executable(test_luau tests/luau/host.test.cpp)
  target_include_directories(test_luau PRIVATE src tests)
  target_link_libraries(test_luau PRIVATE luauhost)
  target_compile_options(test_luau PRIVATE ${VL_WARNINGS})
  add_test(NAME luau COMMAND test_luau WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
endif()

# ---- the package: plugins/ for ViceHook's package folder ---------------------------------------------------------
install(TARGETS ViceLua ViceLuau LIBRARY DESTINATION plugins)
install(DIRECTORY DESTINATION plugins/scripts)
# ViceHook loads only the .so files in plugins/: the rest of the package sits in a folder of its own beside them
install(FILES LICENSE NOTICE.md README.md DESTINATION plugins/ViceLua)
install(DIRECTORY docs examples DESTINATION plugins/ViceLua)
install(FILES tools/vh.d.lua DESTINATION plugins/ViceLua/tools)
