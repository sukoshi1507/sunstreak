#!/bin/sh
# all songs in parallel
cd "$(dirname "$0")"; for s in s0 s1 s2 s3 s4 s5 s6 s7 title end sfx; do echo $s; done | xargs -P 4 -I{} node audio.cjs {}
