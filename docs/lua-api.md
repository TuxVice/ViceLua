# ViceMenu Lua API

This is ViceHook 0.38.0's index of the Lua API, which ViceLua for Linux runs unchanged. The guides it links to are
in ViceHook's repository; where they name Windows paths, read them as in [the README](../README.md#installing): mods go
in `vicehook/plugins/scripts/<mod>/`, next to `ViceLua.so`.

The Lua guide moved to the wiki. Start at [Your first Lua mod](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/first-lua-mod.md) if you are new, or at [Lua mods: folder, manifest and limits](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-basics.md).

## Without ViceMenu

`ViceLua.so` runs the same mods on its own: [Without ViceMenu](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-basics.md#without-vicemenu).

## The sandbox

Which parts of Lua a mod gets: [What a mod can use](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-basics.md#what-a-mod-can-use).

## manifest.ini

Name, version and what the mod needs: [manifest.ini](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-basics.md#manifestini).

## Values

Entities, vectors, model keys and buttons: [Values](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-basics.md#values).

## Natives

Call the game's own functions: [Call the game from Lua](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-natives.md).

### `vh.native(name, ...) -> result`

By name: [Functions](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-natives.md#functions) and [Types](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-natives.md#types).

### `vh.native(id, ...)`

By number: [Call a native by id](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-natives.md#call-a-native-by-id).

#### Example: Jason's and Lucia's body

Now `vh.ped_body` and `vh.ped_body_set` do this: [Clothes and body](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-game.md#clothes-and-body). The sample with a buffer is under [Buffers](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-natives.md#buffers).

### `vh.buffer(size) -> buffer`

Memory for a native that fills in a pointer: [Buffers](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-natives.md#buffers).

### The API level and hashes

`vh.api` and `vh.has`: [About the mod and the machine](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-basics.md#about-the-mod-and-the-machine). `vh.joaat`: [Hashes](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-natives.md#hashes).

## Menu

[Menu pages in Lua](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-menu.md).

### `vh.page(title, kind) -> page`

Actions, switches, choices, links and info rows: [Pages](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-menu.md#pages).

### `vh.back()`

Close the page that's open: [Pages](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-menu.md#pages).

### `vh.ask_text(title, start, fn)`

A text box in the menu: [Ask for a text](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-menu.md#ask-for-a-text).

### `vh.asking()`

Whether a name page is open: [Ask for a text](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-menu.md#ask-for-a-text).

## Hotkeys and frames

[Keys, the pad and the mouse in a Lua mod](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-keys-and-frames.md).

### `vh.hotkey(key, fn)`

Key names: [Hotkeys](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-keys-and-frames.md#hotkeys).

### `vh.on_frame(fn)`

[Every frame](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-keys-and-frames.md#every-frame).

### `vh.on_unload(fn)`

[Clean up when the mod closes](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-modules.md#clean-up-when-the-mod-closes).

## Drawing

Text, shapes, pictures, fonts and layers: [Draw on the screen from a Lua mod](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-drawing.md).

## Input

Held keys, the pad, the mouse, and keeping input from the game: [Functions](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-keys-and-frames.md#functions).

## Widgets

[Windows with buttons and sliders in a Lua mod](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-widgets.md).

## Settings

A settings page from one table: [Settings](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-settings-and-files.md#settings).

## Timers and waiting

`vh.after`, `vh.every` and `vh.wait`: [Timers](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-timers-and-events.md#timers).

## Events

The table of events is under [Events](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-timers-and-events.md#events). Sending your own is under [Send events between mods](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-timers-and-events.md#send-events-between-mods-the-event-bus).

## JSON

[JSON](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-settings-and-files.md#json).

## Storage

Values that stay after a restart: [Store](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-settings-and-files.md#store).

## Game features

Markers, weapons, clothes, items and the story: [Map markers, weapons, clothes and story in a Lua mod](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-game.md).

## The phone: its pictures, and opening an app

[Swap the phone's icons and wallpaper](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-hud-and-phone.md#swap-the-phones-icons-and-wallpaper) and [Open one of the phone's apps](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-hud-and-phone.md#open-one-of-the-phones-apps).

## Animations

Clips from the game: [Play an animation](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-animation-and-sound.md#play-an-animation). Bones: [Turn, move or grow a bone](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-animation-and-sound.md#turn-move-or-grow-a-bone).

## Sound

Files from your mod's folder: [Play a sound at a place](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-animation-and-sound.md#play-a-sound-at-a-place).

## The game's HUD

Objectives, hints, prompts and toasts: [Messages on the HUD](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-hud-and-phone.md#messages-on-the-hud).

## Editing a mod while the game runs

Reload on save, and `vh.keep`: [Editing a mod while the game runs](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-modules.md#editing-a-mod-while-the-game-runs).

## Modules and other mods

`require`, `vh.exports` and `vh.import`: [Split a mod into files](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-modules.md#split-a-mod-into-files) and [Offer functions to other mods](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-modules.md#offer-functions-to-other-mods).

## Missions

[Missions](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-modules.md#missions).

## Drawing in the world

`require("debugdraw")`: [Draw in the world](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-drawing.md#draw-in-the-world).

## Getting a ped or a car somewhere

`require("nav")`: [Send a ped or a car somewhere](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-characters.md#send-a-ped-or-a-car-somewhere).

## Pieces for your HUD

`require("hudkit")`: [HUD pieces](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-hudkit.md).

## A cast of characters

`require("npc")`: [Characters and trips](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-characters.md).

## Messages and time

`vh.notify` and `vh.log`: [Messages and the log](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-basics.md#messages-and-the-log).

## Files

Read and write in your mod's folder: [Files](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-settings-and-files.md#files).

## Spawning and models

[Spawn cars, people and objects from a Lua mod](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-spawning.md).

## Vehicle parts

Parts, and also paint, the plate and the wheels: [Change a car from a Lua mod](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/lua-vehicles.md).
