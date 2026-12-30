# Clock HUD

A Lua mod that draws the game's time in the top right corner, and the real time under it if you want.

Copy this folder to `vicehook/plugins/scripts/clock-hud/`, next to `ViceLua.so`. It loads at the next start, or when
**Insert** reloads the plugins.

Its settings (24 or 12 hours, the size) are made with `vh.settings` ([docs/lua-api.md](../../../docs/lua-api.md)).
Without ViceMenu no page shows them, so the mod uses their defaults.
