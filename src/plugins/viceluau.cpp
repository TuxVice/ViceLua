// ViceLuau.so: VISE's .luau scripts from scripts/ beside it in plugins/, run by our own Luau host (luau/host.cpp)
// through ViceHook. Loads them at the first tick, reloads one when its file changes. docs/luau.md.
#include "../game/hookgame.h"
#include "../luau/host.h"
#include "folder.h"

namespace {

HookGame g_game("ViceLuau");
lu::Host g_host(g_game);

void onKey(DWORD vk, WORD, BYTE, BOOL, BOOL, BOOL, BOOL isUpNow) { g_host.key(static_cast<int>(vk), !isUpNow); }

void scriptMain() {
    if (auto sub = hookProc<decltype(::eventSubscribe)>("eventSubscribe"))
        sub(vhThisModule(), "*", [](const char* name, const char* json, void*) { g_host.event(name, json); }, nullptr);
    // the reload key unloads the plugins: the scripts put the game back first (vise.on_unload)
    if (auto atUnload = hookProc<decltype(::unloadHandlerRegister)>("unloadHandlerRegister"))
        atUnload(vhThisModule(), [] { g_host.close("reload"); });
    g_host.loadAll(vl::pluginsFolder() + "scripts");
    for (;; WAIT(0)) g_host.frame();
}

}  // namespace

extern "C" __attribute__((visibility("default"))) void ViceHookOnLoad() {
    scriptRegister(vhThisModule(), scriptMain);
    keyboardHandlerRegister(onKey);
}
