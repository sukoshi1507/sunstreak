#!/bin/bash
# autopilot pacing for every stage, in parallel, against the real clock
cd "$(dirname "$0")/.."; E="timeout 110 build/emu sunstreak.gba build/game.sym"
one() { st=$1; if [ $st = 0 ]; then $E run:200 run:3:1 set:g_auto=1 run:300 secs:3; else $E run:$((200+st*7)) run:3:1 set:g_auto=1 run:600 set:g_warp=$((60+st*3240-300)) run:3 secs:4; fi | sed "s/^/st$((st+1)) /"; }
for g in "0 1 2 3" "4 5 6 7"; do for s in $g; do one $s & done; wait; done
