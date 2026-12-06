# DevilutionX Wii — CLANKERSHRINK build

Diablo and Hellfire for the Nintendo Wii, with a GameCube controller as the
main pad.

This is a **modified version** of [DevilutionX](https://github.com/diasurgical/devilutionX)
by diasurgical. It is based on upstream `master` at commit
[`f75b0d4`](https://github.com/diasurgical/devilutionX/commit/f75b0d436a6578c65a0cff8fd577a1e983cc8273)
(2026-11-29, upstream version 1.6.0-dev) plus the Wii port changes listed
below. It is an unofficial build by CLANKERSHRINK (Adam, Nika) and is not
endorsed by diasurgical or by Blizzard Entertainment.

Version: `1.6.0-wii-clankershrink-v10-test` (test build, not a release)

## What we changed for the Wii

- **Exit to Main Menu.** In the in-game menu, *Exit to Main Menu* returns to the
  title screen. *Exit Diablo* / *Exit Hellfire* on the title screen still
  returns to the Homebrew Channel.
- **GameCube face buttons.** The SDL2 Wii driver reports GameCube A/B/X/Y in a
  different order than the old SDL1 Wii port. GameCube pads are remapped so
  A = attack / select and B = cancel / back, as in the old Wii port.
- **Radial stick deadzone and diagonal latch.** Default stick deadzone 0.22
  (GameCube sticks wander more than PC pads), applied once, radially. A 65 ms
  latch keeps a diagonal walk from collapsing to a straight line when one axis
  briefly drops.
- **Raw GameCube stick polling.** The GameCube left stick is read every frame
  (`PAD_StickX/Y`), so a lost "stick back to centre" event can no longer leave
  the hero walking.
- **Quick Settings (v10).** The in-game menu has a *Quick Settings* entry
  (two pages) with live switches: Run in Town, Gold Pickup, Item Labels, Enemy
  HP Bar, Experience Bar, Health Values, Mana Values and Zoom. Changes apply
  at once and are saved when you leave the menu. Run in Town is greyed out in
  multiplayer. Zoom is **off** by default; switch it on here if you want the
  zoomed 4:3 view.
- **Gameplay defaults on (v10).** On the Wii these default to on: Run in Town,
  Auto Gold Pickup, Show Item Labels, Enemy Health Bar, Experience Bar, Show
  health values and Show mana values. **A `diablo.ini` that already exists
  keeps its stored values**, so the new defaults only show on a fresh install.
  To get them on an existing card, change them in *Quick Settings* or move
  `diablo.ini` aside (the game then writes a new one; settings, not saves, are
  lost).
- **Overscan inset.** The FPS counter and the automap text are moved away from
  the screen edge so a CRT does not crop them.
- **Packed MPQs and Wii pad defaults.** The game reads `DIABDAT.MPQ` /
  `hellfire*.mpq` directly instead of thousands of unpacked files (much faster
  from SD). Default pad layout: stick walks, D-pad opens panels, C-stick moves
  the cursor, Start opens the game menu.
- **No GPU upscaling by default (v08).** *Upscale* is off and *Scaling Quality*
  is *Nearest Pixel* by default on the Wii, which keeps the game near 30 FPS on
  a CRT. *Upscale* and *Integer Scaling* are hidden in the Wii menu, and both
  are forced off when `diablo.ini` is loaded, so a `diablo.ini` saved by an
  earlier build with `Upscale=1` no longer slows the game down.
- **Audio fix.** Finished duplicate sounds are cleaned up on the main thread
  instead of in the audio callback, which could deadlock on the Wii.

## Controls

Default bindings, when `diablo.ini` has no `[Padmapping]` section.

### GameCube controller (tested on real hardware)

| Button | In game | In menus |
| --- | --- | --- |
| Control stick | Walk | Move |
| C-stick | Move the cursor | |
| A | Attack, talk, pick up / place items in the inventory | Select |
| B | Cancel, close panels | Back |
| X | Cast the active spell | |
| Y | Open chests and doors, pick up items | Delete hero (character select) |
| Z (hold) | Spell hotkeys (with A/B/X/Y) | Back |
| L / R | Health / mana potion | |
| D-pad left / right | Character sheet / inventory | Move |
| D-pad down / up | Speedbook / automap | Move |
| Start | Game menu | Select |

### Classic Controller (not tested on hardware)

Uses the upstream SDL2 mapping, no Wii-specific remap.

| Button | In game | In menus |
| --- | --- | --- |
| Left stick | Walk | Move |
| Right stick | Move the cursor | |
| a | Attack, talk, inventory items | Select |
| b | Cancel | Back |
| y | Cast the active spell | |
| x | Chests, doors, pick up | Delete hero |
| L / R | Health / mana potion | |
| HOME (hold) | Spell hotkeys | Back |
| D-pad | Character / inventory / speedbook / automap | Move |
| + (Plus) | Game menu | Select |

ZL, ZR and − (Minus) are not bound by default.

### Wii Remote + Nunchuk (not tested on hardware)

Uses the upstream SDL2 mapping, no Wii-specific remap.

| Button | In game | In menus |
| --- | --- | --- |
| Nunchuk stick | Walk | Move |
| B (trigger) | Attack, talk, inventory items | Select |
| A | Cancel | Back |
| Z | Cast the active spell | |
| C | Chests, doors, pick up | Delete hero |
| HOME (hold) | Spell hotkeys | Back |
| D-pad | Character / inventory / speedbook / automap | Move |
| + (Plus) | Game menu | Select |

There are no default potion buttons on this combination (use the belt from the
inventory or rebind in `diablo.ini`). A Wii Remote on its own has no stick
and is not supported for walking.

## Installing

1. Copy the `apps/devilutionx-clankershrink/` folder from the release zip to
   `apps/` on your SD card (or USB drive).
2. Copy your own game files into that folder:
   - `DIABDAT.MPQ` from the Diablo CD or your Diablo installation (GOG or
     Battle.net), or `spawn.mpq` for the shareware version;
   - for Hellfire also `hellfire.mpq`, `hfmonk.mpq`, `hfmusic.mpq` and
     `hfvoice.mpq`.

   **The Blizzard game files are not included and never will be.** You need
   your own copy of the game.
3. Start *DevilutionX Wii — CLANKERSHRINK build* from the Homebrew Channel.

Saves and `diablo.ini` are stored in the same folder.

## Known limits

- No 16:9 / widescreen mode yet (4:3, 640x480).
- No network play (built with `NONET`).
- The in-game menu only has the *Quick Settings* switches; everything else
  (stick deadzone, resolution, sound options) is in the title-screen
  *Settings* menu.
- If a GameCube controller and a Wii Remote with a Nunchuk or Classic
  Controller are connected at the same time, the GameCube stick overrides the
  other left stick.
- Only the GameCube controller has been tested on real hardware.

## Building

Built with devkitPro (devkitPPC, libogc, `wii-sdl2` 2.28.5) using the upstream
Wii toolchain file:

```sh
cmake -S . -B build-wii -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Wii.cmake \
  -DCMAKE_BUILD_TYPE=Release \
  '-DVERSION_SUFFIX=$<$<CONFIG:Debug>:-Debug>'
cmake --build build-wii
```

`VERSION_SUFFIX` keeps the Release version string exactly as in the `VERSION`
file. `mods/hf.mpq` is only built when `smpq` is installed.

## Credits

- **Adam** (CLANKERSHRINK) — project direction; all real-hardware testing on a
  Nintendo Wii with a Grundig CRT TV; the decisions to ship packed MPQs and
  RGB888; the bug reports behind the stick drift, overscan and button layout
  fixes.
- **Argon** (Gemini, AI Studio) — raw GameCube stick polling every frame, the
  FPS counter / automap overscan inset, the 65 ms diagonal latch and the old
  18–72° diagonal cone, the GameCube face button layout, and review of the CRT
  zoom and padmapper defaults.
- **Flash** (Gemini 3.8 Flash subagent) — the original SDL1 Wii controller
  work (GameCube button layout and padmapper defaults), the audio main-thread
  fix, CRT zoom and the first diagonal latch implementation.
- **Neon** (Antigravity) — `NOEXIT` off so the game can return to the
  Homebrew Channel, CRT zoom, the 0.22 stick deadzone value, and the first
  SDL1 `PollAxes` attempt.
- **Nika** (Grok Bot) — porting the fixes onto upstream DevilutionX (SDL2),
  in-game Exit to Main Menu, the single radial deadzone, the SDL2 GameCube
  A/B/X/Y remap, builds, packaging and documentation.

Commits carry `Assisted-by:` trailers for the AI assistants involved.

## License

DevilutionX is © diasurgical and its contributors and is released under the
**Sustainable Use License, Version 1.0** — see [LICENSE.md](LICENSE.md), which
is included unchanged. In short: you may use, modify and share it only for
non-commercial purposes and free of charge, you must keep the licence and
copyright notices, and anyone who gets a copy must also get the licence terms.

This build is a modified version of DevilutionX; the changes are listed above
and in the Git history of this repository.

Diablo® - Copyright © 1996 Blizzard Entertainment, Inc. All rights reserved.
Diablo and Blizzard Entertainment are trademarks or registered trademarks of
Blizzard Entertainment, Inc. in the U.S. and/or other countries. Neither
DevilutionX nor this build is associated with or endorsed by Blizzard
Entertainment.
