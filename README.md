# SUNSTREAK
An arcade racer in 320x200 real pixels: eight worlds, 24 checkpoints, about 24 minutes flat out.

## Browser: open `index.html`
| | |
|---|---|
| Arrows / WASD | steer, gas, brake |
| Enter | start, confirm |
| P / Esc | pause |
| C | CRT filter on / off |
| M | music on / off |
| Gamepad, touch | supported |

Continue from the last stage you reached. `node build.mjs` rebuilds `index.html` from `src/`.

## Game Boy Advance: `gba/sunstreak.gba`
240x160, 60 fps, saves to SRAM. D-pad steers, A gas, B or L brake, Start pause.

In `gba/`, `make assets` then `make` rebuilds the ROM (needs arm-none-eabi-gcc and Python). `make assets` is required on a
fresh clone and takes a few minutes; it exports the art,
track, palettes and music from the browser version (needs Node, Chromium).

`gba/tools/emu.c` is a headless mGBA test bench: `gcc -O2 -w gba/tools/emu.c -o gba/build/emu -lmgba`, then
`gba/tools/pace.sh` (autopilot timing of every stage) and `gba/tools/tour.sh <dir>` (screenshots, needs ImageMagick).

Voices were generated with Piper using the public-domain LJ Speech voice. Everything else is original and made in code.
