#!/usr/bin/env bash
# Build the standalone demo on the configured external build volume.
set -euo pipefail
cd "$(dirname "$0")/../.."
source tools/env/build_volume.sh
volume=$(aiverse_build_volume)
: "${BUILD_ROOT:="$volume/AIVERSE-builds/transmute-demo"}"
case "$BUILD_ROOT" in "$volume"/*) ;; *) echo "Use an external BUILD_ROOT" >&2; exit 1 ;; esac
out="$BUILD_ROOT/web"
mkdir -p "$BUILD_ROOT/tmp" "$out"
export TMPDIR="$BUILD_ROOT/tmp" EM_CACHE="$BUILD_ROOT/emcache"
sdk=$(dirname "$(command -v em++)")
sources=(demos/transmute/main.cpp engine/core/{Fixed,FixedMath}.cpp engine/sim/Simulation.cpp
         engine/data/Json.cpp engine/world/{SpatialWorld,TriangleCollision}.cpp)
em++ -std=c++20 -Oz -DNDEBUG -I. -ffile-prefix-map="$PWD"=. -sENVIRONMENT=web \
  -sALLOW_MEMORY_GROWTH=1 --no-entry "${sources[@]}" -o "$out/index.js"
cp demos/transmute/{index.html,viewer.js} "$out/"
cat LICENSE "$sdk/LICENSE" "$sdk/system/lib/libcxx/LICENSE.TXT" "$sdk/system/lib/libc/musl/COPYRIGHT" \
    | tr -d '\r' > "$out/THIRD_PARTY_NOTICES.txt"
PYTHONPATH=tools/site python3 -B - "$out" <<'PYTHON'
from pathlib import Path
from sys import argv
from web_demos import check_portable
for item in Path(argv[1]).iterdir():
    check_portable(item.read_bytes(), item.name)
print("Web bundle passed path scan")
PYTHON
