/**
 *
 * where the plugins live and which are loaded, as ViceHook for linux tells it
 */
#pragma once
#include <vicehook/main.h>

#include <cstdint>
#include <string>

namespace vl {

/**
 *
 * the plugins folder with a trailing slash: plugins/ beside ViceHook.log in ViceHook's package. a plugin runs from a
 * copy in the data folder, so its own path doesn't say where its files are
 *
 * @returns {std::string} the folder, "" when ViceHook doesn't say
 */
inline std::string pluginsFolder() {
    char log[4096] = "";
    const int n = getLogPath(log, sizeof(log));
    if (n <= 0 || n >= static_cast<int>(sizeof(log))) return "";
    const std::string path(log, static_cast<size_t>(n));
    const size_t slash = path.rfind('/');
    return slash == std::string::npos ? "" : path.substr(0, slash) + "/plugins/";
}

/**
 *
 * whether a plugin of ViceHook's list is loaded now
 *
 * @param file its file name in plugins/
 *
 * @returns {bool} true when it is listed and loaded
 */
inline bool pluginLoaded(const char* file) {
    const int count = getPluginCount();
    for (int i = 0; i < count; i++) {
        char name[256] = "";
        uint32_t error = 1;
        if (getPluginInfo(i, name, sizeof(name), &error) > 0 && error == 0 && std::string(name) == file) return true;
    }
    return false;
}

}  // namespace vl
