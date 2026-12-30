// ViceLua.so: Lua mods (docs/lua-api.md) without ViceMenu. It runs every scripts/<mod>/main.lua beside it in plugins/
// with the same host ViceMenu has (lua/host.cpp), so the mods work under any menu, or none.
// With ViceMenu.so loaded it stands aside: ViceMenu runs the mods then, with its pages, so no mod runs twice.
// Without ViceMenu, a mod's pages (vh.page, vh.settings) are not shown, and vh.ask_text gets no answer.
#include "../common/platform.h"
#include "../game/hookgame.h"
#include "../lua/runner.h"
#include "folder.h"

namespace {

HookGame g_game("ViceLua");
vl::Runner g_run{g_game};

/**
 *
 * hold mission_started and mission_ended while a mod listens for them: ViceHook looks for missions only while someone
 * subscribes to them by name. the "*" subscription made at start hands every event on
 */
void tickMissionEvents() {
    static int subs[2];
    static auto sub = hookProc<decltype(::eventSubscribe)>("eventSubscribe");
    static auto unsub = hookProc<decltype(::eventUnsubscribe)>("eventUnsubscribe");
    if (!sub || !unsub) return;
    const bool want = g_run.host && (g_run.host->wantsEvent("mission_started") || g_run.host->wantsEvent("mission_ended"));
    if (want == (subs[0] != 0)) return;
    static const char* const names[] = {"mission_started", "mission_ended"};
    for (int i = 0; i < 2; i++) {
        if (want) subs[i] = sub(vhThisModule(), names[i], [](const char*, const char*, void*) {}, nullptr);
        else unsub(subs[i]), subs[i] = 0;
    }
}

void onKey(DWORD vk, WORD, BYTE, BOOL, BOOL, BOOL, BOOL isUpNow) { g_run.key(static_cast<int>(vk), !isUpNow); }

void scriptMain() {
    g_run.dir = vl::pluginsFolder();
    g_run.whyOff = modAsideWhy;
    if (auto sub = hookProc<decltype(::eventSubscribe)>("eventSubscribe"))
        sub(vhThisModule(), "*", [](const char* name, const char* json, void*) {
            if (g_run.host) g_run.host->event(name, json);
        }, nullptr);
    // the reload key unloads the plugins: the mods put the game back first (vh.on_unload)
    if (auto atUnload = hookProc<decltype(::unloadHandlerRegister)>("unloadHandlerRegister"))
        atUnload(vhThisModule(), [] {
            if (g_run.host) g_run.host->close("reload");
        });
    for (uint64_t next = 0;; WAIT(0)) {
        if (vl::ticks() >= next) {
            next = vl::ticks() + 1000;
            g_run.check(vl::pluginLoaded("ViceMenu.so"));
        }
        g_run.frame();
        tickMissionEvents();
    }
}

}  // namespace

extern "C" __attribute__((visibility("default"))) void ViceHookOnLoad() {
    scriptRegister(vhThisModule(), scriptMain);
    keyboardHandlerRegister(onKey);
}
