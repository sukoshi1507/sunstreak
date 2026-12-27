# SUNSTREAK 1.0

Release 1.0.2 uses the tested 0.5.1 build. [MiSTer SD and HD](https://github.com/sukoshi1507/sunstreak-pinedra) · [Performance tests](PERF-0.5.1.md)

An arcade racer in 320x200 real pixels, with an optional 640x360 HD mode: eight worlds, 24 checkpoints, about 24 minutes flat out.

[Guide de pilotage illustré en français](guide-sunstreak.html) · MiSTer, clavier et tactile.

[Grand Tour 0.5.0 · Parcours, pilotes et projet annoté](GRAND-TOUR.md)

Choose **Grand Tour** by pressing Up twice from Start Game. Preview the eight routes, then choose your lane at each of the first three finish gates. Left adds five seconds and right awards 50,000 points. Each of the five legs has a local rival. Optional flights after legs two and four can earn up to twelve seconds each. Every completed route keeps its own best score.

Brake while steering for 0.2 seconds and accelerate at **GAS!** to exit a drift. Watch for secret passes at dusk. After leg three, steer through twelve gates in **Hydro Rush** for up to six extra seconds.

In Grand Tour, follow a traffic car on the throttle for half a second and steer out at **PULL OUT!** for a 1.8-second boost. Two weather fronts per world change visibility while grip stays constant.

## Browser: open `index.html`

Start the campaign on Azure Coast to see the cassette sequence during the usual four-second countdown. Hold the accelerator for a rolling start at green. Press Enter or Space again, tap the top-right corner, or press the gamepad confirm button to switch to the normal grid view. The countdown continues. Sprints, bonus stages and later worlds keep their regular starts.

| | |
|---|---|
| Arrows / WASD | steer, gas, brake |
| Enter | start, confirm |
| P / Esc | pause |
| C | CRT filter on / off |
| M | music on / off |
| H | 320x200 / 640x360 HD (on the title screen, also in the menu) |
| Gamepad, touch | supported |

The HD mode redraws every sprite, car, texture and skyline for a 16:9 grid of 640x360 square pixels; it takes a few
seconds to draw when you switch it on. The game itself (track, traffic, clock) is the same in both.

Continue from the last stage you reached. `node build.mjs` rebuilds `index.html` from `src/`.

### Touch controls

Tap the middle of a menu row to confirm, or its sides to change the selection. Hold the left or right side to steer while accelerating. Hold the lower centre to brake. In flight, steer with the sides and slide up or down to change altitude. Tap the top centre to pause, then tap a pause menu item. On the result screen, tap the bottom left to replay or bottom right to return to the menu.

### Bonus arcade

From START GAME, press Up once to select BONUS. Left and Right cycle through five challenges. Press Enter to play. P or Esc pauses the action. On the results screen, Enter retries and Esc returns to BONUS.

| Challenge | Goal |
|---|---|
| Sunset Raid and Neon Raid | Steer the flying car with four directions. Weapons fire automatically. Skim a shot with your wings while unshielded for 150 points. Chain four kills for triple fire and beat the boss before 38 seconds. |
| Convoy Express | Pass 12 trucks before the tunnel. Accelerate directly behind a truck for half a second, then pull out and pass without touching it for 250 extra points. A close pass adds another 250. |
| Sun Chaser | Cross 18 gates. Blue scores 100 and keeps your chain. Gold builds a multiplier up to ×5. Missing both resets it. The white marker shows your position against the current gates. The yellow arrow previews the next gold gate. |
| Rival | Race your best Sprint on the selected world. The first run sets the target. Each third of the road has its own split. Yellow shows time gained on the ghost and pink shows time lost in that sector. At the finish, switch worlds with Left and Right or retry to see the ghost. |

The first four challenges award bronze, silver and gold medals based on your best score. Select a challenge to see your record and the next target. The results show how many points you needed for the next medal on that run. Existing scores count. Rival shares the Sprint times and ghosts. Campaign progress and the race clock are unaffected. The GBA build includes the classic campaign and Grand Tour. Standalone challenges and ghosts are separate from this port.

If **PROGRESS NOT SAVED** or **REPLAY NOT SAVED** appears, keep the game open. Restore access to storage and return to the title screen to retry. Unsaved times and ghosts remain playable for the current session.

### Sprint (browser)
Choose SPRINT with Down, select any of the eight worlds with Left / Right, then press Enter.
Race the first 4.3 km solo with no time limit. Each world keeps a separate local best.
At the finish, press Enter to retry, Left / Right to switch worlds or Esc to return to the menu.
Campaign progress and scores are separate.

A personal best under five minutes records a translucent ghost in this browser.
On the next run, chase the cyan car or pull ahead. A negative split means you are ahead
of your best at this point on the road. The ghost cannot collide with you. Old records
without a replay still count. Match or beat one to record its ghost.
In Rival, the yellow bar tracks your car and the cyan bar tracks the ghost. The gap
in metres stays visible even when the other car leaves the screen. The split in
seconds compares your times at the same spot on the road.

## Game Boy Advance: `gba/sunstreak.gba`
[GBA 0.5.1 performance and MiSTer tests](PERF-0.5.1.md) · [Controls](GBA-0.5.0.md#jouer). Press Down once from Start Game, then A to preview Grand Tour. Steer through the gates to choose your route. Hold A to fire in raids or use B at the briefing to skip.

240x160, targeting 60 fps, saves to SRAM. D-pad steers, A gas, B or L brake, Start pause.

In `gba/`, `make assets` then `make` rebuilds the ROM (needs arm-none-eabi-gcc and Python). `make assets` is required on a
fresh clone and takes a few minutes; it exports the art,
track, palettes and music from the browser version (needs Node, Chromium).

`gba/tools/emu.c` is a headless mGBA test bench: `gcc -O2 -w gba/tools/emu.c -o gba/build/emu -lmgba`, then
`gba/tools/pace.sh` (autopilot timing of every stage) and `gba/tools/tour.sh <dir>` (screenshots, needs ImageMagick).

Voices were generated with Piper using the public-domain LJ Speech voice. Everything else is original and made in code.

## License

[MIT](LICENSE), for the code, pictures and music. The one exception is `gba/src/logo.bin`, the logo Nintendo requires in the header of every GBA cartridge. It is not mine to license, and the ROM contains it.
