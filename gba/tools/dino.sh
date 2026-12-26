#!/bin/bash
# Count changes of the on-screen line buffer, independently of g_load.
set -eu
cd "$(dirname "$0")/.."
dest=${1:-build/qa/dino}
mkdir -p "$dest"
gcc -O2 -w tools/emu.c -o "$dest/emu" -lmgba
"$dest/emu" "${2:-sunstreak.gba}" "${3:-build/game.sym}" \
  run:180 run:4:128 run:4 run:4:1 run:5 run:4:1 run:6 set:g_auto=1 run:290 set:g_warp=16263 poke:P:8:327680 run:30 \
  flips:500 shot:"$dest/entry.ppm" flips:1050 shot:"$dest/ash.ppm" \
  flips:800 shot:"$dest/lava.ppm" flips:1200 shot:"$dest/exit.ppm" get:g_sec
