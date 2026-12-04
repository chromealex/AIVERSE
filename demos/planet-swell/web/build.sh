#!/bin/sh
set -eu
out=${1:?pass the web-demo output directory}
src=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
mkdir -p "$out"
"${EMXX:-em++}" "$src/swell.cpp" "$src/../../../engine/core/Fixed.cpp" "$src/../../../engine/core/FixedMath.cpp" -I"$src/../../.." -std=c++20 -Oz --no-entry \
  -sMODULARIZE=1 -sEXPORT_ES6=1 -sENVIRONMENT=web \
  '-sEXPORTED_RUNTIME_METHODS=["UTF8ToString","HEAPF32","HEAPU32"]' -o "$out/engine.js"
cp "$src/index.html" "$src/viewer.js" "$out/"
# Include the exact runtime licenses supplied by the compiler used for this build.
compiler=$(command -v "${EMXX:-em++}")
sdk=$(dirname "$compiler")
cat "$src/../../../LICENSE" "$sdk/LICENSE" "$sdk/system/lib/libcxx/LICENSE.TXT" \
  "$sdk/system/lib/libc/musl/COPYRIGHT" | tr -d '\r' > "$out/THIRD_PARTY_NOTICES.txt"
