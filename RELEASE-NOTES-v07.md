# DevilutionX Wii — CLANKERSHRINK build v07

Version `1.6.0-wii-clankershrink-v07`. Release candidate, based on
DevilutionX upstream `master` f75b0d4.

## Changes since the previous internal build (v06)

- New name and version: *DevilutionX Wii — CLANKERSHRINK build*,
  `1.6.0-wii-clankershrink-v07`, shown on the title screen and in the
  Homebrew Channel (upstream's Wii `meta.xml` template left the version empty).
- Added `README-WII.md` (fixes, controls, install, licence) and these notes.
- No gameplay or control changes. The game code is the same as v06, which was
  tested on a real Wii with a GameCube controller (buttons, exit to main
  menu, stash).

## Included Wii fixes

Exit to Main Menu in game, GameCube A/B/X/Y in the classic Wii layout, radial
0.22 stick deadzone with a 65 ms diagonal latch, raw GameCube stick polling
every frame, CRT zoom by default, FPS counter and automap text inset for
overscan, packed MPQs with Wii pad defaults, audio cleanup on the main thread.
See `README-WII.md` for details.

## Install

Copy `apps/devilutionx-clankershrink/` to `apps/` on the SD card and add your
own `DIABDAT.MPQ` (and `hellfire*.mpq` for Hellfire). Blizzard files are not
included.

## Known limits

No 16:9, no network play, settings only on the title screen, the GameCube
stick overrides another pad's stick when both are connected. Classic
Controller and Wii Remote + Nunchuk are untested on hardware.
