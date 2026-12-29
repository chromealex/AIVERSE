#!/usr/bin/env bash
# Builds the WebXR host browser test with Emscripten (emcc on PATH). Usage: tests/xr/web/build.sh <out-dir>
set -euo pipefail
root="$(cd "$(dirname "$0")/../../.." && pwd)"
out="${1:?output directory}"
mkdir -p "$out"
# The part of the engine written in Fledge: the flags are those of platform/cmake/Fledge.cmake for WebAssembly.
emcc -c -std=gnu11 -O1 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -D__wasi__ -mno-simd128 \
  "$root/engine/fledge/generated/nemi_fdg.c" -o "$out/nemi_fdg.o"
em++ -std=c++20 -O1 -Wall -Wextra -Werror -DNEMI_WEB_XR=1 -I "$root" -I "$root/libraries/include" \
  "$root/tests/xr/web/webxr_host_test.cpp" "$root/engine/xr/WebXrHost.cpp" \
  "$root/engine/core/Fixed.cpp" "$root/engine/data/Json.cpp" \
  "$root"/engine/platform/input/Input*.cpp "$out/nemi_fdg.o" \
  --pre-js "$root/engine/platform/web/webxr.js" \
  -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sEXPORTED_FUNCTIONS=_main,_malloc,_free \
  -sEXPORTED_RUNTIME_METHODS=ccall -sALLOW_MEMORY_GROWTH=1 -sEXIT_RUNTIME=0 \
  --shell-file "$root/tests/xr/web/shell.html" -o "$out/index.html"
