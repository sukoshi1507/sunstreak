#!/bin/bash
# Keep the instrumented ROM and all its generated files out of the release.
set -eu
cd "$(dirname "$0")/.."
dest=build/hardware
mkdir -p "$dest/build"
cp -r src Makefile tools "$dest/"
cp build/{data.o,data.s,data.h,tour-art.h} "$dest/build/"
cd "$dest"
touch build/data.o
sed -i '/^int main(void)/i #include "../tools/hardware-check.h"
s/u32 k = ~R16(0x130) \& 0x3FF;/u32 k = qaKeys();/
s/PR(7) tick();/PR(7) if(!qaDone)tick();/
s/drawFrame(); g_state/if(qaDone){sprBegin();qaResult();sprEnd();}else drawFrame(); g_state/
s/last = vblanks; frameReady/if(!qaDone){qaFrames++;if(G.state==RACE\&\&G.stage==5\&\&g_auto){qaDino++;if(g_load>1)qaLost+=g_load-1;}if(g_load>1)qaMiss+=g_load-1;}last = vblanks; frameReady/' src/main.c
make
