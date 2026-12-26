#!/bin/bash
# screenshots of nine points in every stage: tour.sh outdir
cd "$(dirname "$0")/.."; O=$1; mkdir -p $O
tour() { st=$1; a=""; i=0; for f in 3 14 24 36 50 58 72 80 90; do a="$a set:g_time=5000 set:g_warp=$((60+st*3240+f*3240/100)) run:${2:-150} shot:$O/$st$i.ppm"; i=$((i+1)); done; timeout 55 build/emu sunstreak.gba build/game.sym run:200 run:3:1 set:g_auto=1 run:300 $a stat | sed "s/^/stage $((st+1)) /"; }
for g in "0 1 2 3" "4 5 6 7"; do for s in $g; do tour $s $2 & done; wait; done
cd $O; magick montage 0?.ppm 1?.ppm 2?.ppm 3?.ppm -filter point -tile 6x6 -geometry 320x213+2+2 a.png & magick montage 4?.ppm 5?.ppm 6?.ppm 7?.ppm -filter point -tile 6x6 -geometry 320x213+2+2 b.png & wait
