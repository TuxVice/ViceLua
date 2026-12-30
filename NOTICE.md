# Third-party material

ViceLua for Linux is MIT licensed ([LICENSE](LICENSE)). It is a port of the Lua and Luau hosts of
[ViceHook](https://github.com/0x000NULL/vicehook) 0.38.0 by Ethan Aldrich (MIT): most of its code is ViceHook's own,
adapted to Linux. The plugins also contain the material below, each under its own licence. Ship this file with
`LICENSE` wherever you ship the binaries.

## GTA VI NativeDB (CC BY 4.0)

`src/game/natives.h` (the names and signatures Lua and Luau mods can call) is ViceHook's `menu/luanatives.h`,
unchanged. ViceHook made it with `tools/luanatives.py` from its `sdk/inc/natives.h`, which comes from the GTA VI
NativeDB of ScriptHook VI (`github.com/modpapi/scripthook-vi`, `nativedb/db/1794606036/native_table_full.json`),
licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Names, ids, argument types and confidence
come from that database. The licence covers only the rights its contributors hold in the database. It grants nothing
over GTA VI or other Rockstar Games / Take-Two material or trademarks.

## Lua 5.4.7 (MIT)

`ViceLua.so` contains [Lua](https://www.lua.org) 5.4.7, vendored unchanged in `third_party/lua/` and compiled as C++.
Its licence:

```
Copyright (C) 1994-2024 Lua.org, PUC-Rio.

Permission is hereby granted, free of charge, to any person obtaining
a copy of this software and associated documentation files (the
"Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to
permit persons to whom the Software is furnished to do so, subject to
the following conditions:

The above copyright notice and this permission notice shall be
included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```

## Luau 0.750 (MIT)

`ViceLuau.so` contains [Luau](https://github.com/luau-lang/luau) 0.750 by Roblox, its VM and compiler, fetched as
source at configure time and compiled unchanged. Its licence:

```
MIT License

Copyright (c) 2019-2026 Roblox Corporation
Copyright (c) 1994–2019 Lua.org, PUC-Rio.

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Game

ViceLua contains no game code, data or assets.
