# ViceLua for Linux

Lua and Luau mods for GTA VI on Linux. This is a native Linux build of the two script hosts of
[ViceHook](https://github.com/0x000NULL/vicehook) 0.38.0, as plugins of
[ViceHook for Linux](https://github.com/TuxVice/ViceHook), which runs under PengVIn:

- **ViceLua.so** runs Lua 5.4 mods, each a folder with a `main.lua`, with ViceHook's `vh` API
  ([docs/lua-api.md](docs/lua-api.md)).
- **ViceLuau.so** runs VISE's `.luau` scripts and packages with the `vise` API ([docs/luau.md](docs/luau.md)).

A mod written for ViceHook on Windows runs unchanged. Each mod gets its own sandboxed state, a mod that fails is
turned off alone with its file and line in `ViceHook.log`, and saving a mod's file while the game runs reloads it.

## Requirements

- x86-64 Linux, with PengVIn and ViceHook for Linux 0.38.0 installed
- To build: CMake 3.21+, a C++20 compiler (GCC 12+ or Clang 16+), Ninja or Make, and network access the first time
  (CMake downloads Luau 0.750; Lua 5.4.7 is in `third_party/lua/`)
- The [ViceHook for Linux](https://github.com/TuxVice/ViceHook) SDK. By default the build looks for it at `../ViceHook/dist/sdk`, where
  `cmake --install build --prefix dist` in ViceHook puts it

## Building

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build
cmake --install build --prefix dist
```

Pass `-DVICEHOOK_SDK=/path/to/sdk` when the SDK is somewhere else. `dist/plugins/` holds `ViceLua.so`, `ViceLuau.so`
and an empty `scripts/` folder.

## Installing

Copy the contents of `dist/plugins/` into the `plugins/` folder of ViceHook's package (for example
`.../game/mods/ViceHook/plugins/`). Then put mods next to the plugins:

| What | Where |
| --- | --- |
| A Lua mod | `plugins/scripts/<mod>/main.lua`, with an optional `manifest.ini` |
| A Luau script | `plugins/scripts/<name>.luau` |
| Luau modules for `require` | `plugins/scripts/lib/` |
| A VISE package | `plugins/packages/<id>/vise.mod.json` |

**Insert** reloads every plugin and its mods. `ViceHook.log` lists what loaded, and why anything didn't. The
[examples](examples/) folder has three small Lua mods, a pair that call each other, and a Luau script.

## What differs from Windows

- The plugins are `.so` files in `vicehook/plugins/`, and mods live in `vicehook/plugins/scripts/`. Paths inside a
  mod use `/`; a Luau script may still write `\`.
- `vh.platform()` and `vise.platform()` return `"linux"`.
- A file another program holds on Windows is, on Linux, a file the game may not read or write. The error a mod gets
  says "access to it was denied".
- A mod can only do what ViceHook for Linux can. Functions that rest on ViceHook exports that are still stubs there
  (the game's HUD messages, map markers, the phone, sounds and more; see ViceHook's `docs/STATUS.md`) give the same
  "not here" answers they give under an older ViceHook on Windows.
- Without [ViceMenu for Linux](https://github.com/TuxVice/ViceMenu), a mod's menu pages and `vh.settings` pages are not shown, and
  `vh.ask_text` gets no answer. This is how ViceLua behaves on Windows without ViceMenu too. With `ViceMenu.so`
  loaded, ViceLua stands aside and ViceMenu runs the Lua mods with their pages.

## Layout

| Path | What it holds |
| --- | --- |
| `src/plugins/` | The two plugins' entries, and where the plugins folder is |
| `src/lua/` | The Lua 5.4 host, `vh.lua` and the libraries `require` finds built in |
| `src/luau/` | The Luau host |
| `src/game/` | The game as the hosts see it, through ViceHook's exports, and the native table |
| `src/common/` | Settings files, whole-file reads and writes, JSON, and the few Linux helpers |
| `tests/` | ViceHook's offline tests of both hosts, with stand-in games |
| `examples/` | Example mods |
| `tools/` | `vh.d.lua`, editor stubs for the `vh` API and every native name |
| `third_party/lua/` | Lua 5.4.7, unchanged |

## Licence

MIT, like ViceHook itself: see [LICENSE](LICENSE). Lua, Luau and the native names have their own licences: see
[NOTICE.md](NOTICE.md).
