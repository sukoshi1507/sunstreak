#!/bin/sh
# exports every chunk of art in parallel from the browser build
cd "$(dirname "$0")/.."; mkdir -p build/x; sed 's/^const BW = 1024;/const BW = 512;/' ../index.html > build/page512.html
one() { p=$1; n=$(echo "$p" | tr ':/' '__'); mkdir -p build/x/$n; { echo "const PART='$p';"; cat tools/export.js; } > build/x/$n.js; T=110 node ../tools/page.mjs @build/x/$n.js build/x/$n/ 1280x1000 gba/build/page512.html | grep -v '^wrote' | sed "s|^|[$p] |"; }
if [ "$1" = one ]; then one "$2"; exit; fi
printf '%s\n' track ui hero world:0 world:1 world:2 world:3 world:4 world:5 world:6 world:7 props:0/4 props:1/4 props:2/4 props:3/4 cars:0/2 cars:1/2 | { if [ -n "$1" ]; then grep "$1"; else cat; fi; } | xargs -P 5 -I{} sh tools/export.sh one {}
