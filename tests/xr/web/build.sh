#!/usr/bin/env bash
# Builds the WebXR host browser test with Emscripten (emcc on PATH). Usage: tests/xr/web/build.sh <out-dir>
set -euo pipefail
root="$(cd "$(dirname "$0")/../../.." && pwd)"
out="${1:?output directory}"
mkdir -p "$out"
CC=emcc bash "$root/tools/fledge/object.sh" "$out/nemi_fdg.o"
CC=emcc bash "$root/tools/fledge/object.sh" "$out/nemi_web_fdg.o" web
em++ -std=c++20 -O1 -Wall -Wextra -Werror -DNEMI_WEB_XR=1 -I "$root" -I "$root/libraries/include" \
  "$root/tests/xr/web/webxr_host_test.cpp" "$root/engine/xr/WebXrHost.cpp" "$root/engine/xr/WebXrProtocol.cpp" "$root/engine/xr/ArSession.cpp" "$root/engine/xr/ArRecording.cpp" \
  "$root/engine/core/Fixed.cpp" "$root/engine/data/Json.cpp" \
  "$root"/engine/platform/input/Input*.cpp "$out/nemi_fdg.o" \
  "$root/engine/platform/web/fledge/Web.cpp" "$out/nemi_web_fdg.o" --js-library "$root/engine/platform/web/fledge/generated/nemi_web_fdg.js" \
  -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sEXPORTED_FUNCTIONS=_main \
  -sEXPORTED_RUNTIME_METHODS=ccall -sALLOW_MEMORY_GROWTH=1 -sEXIT_RUNTIME=0 \
  --shell-file "$root/tests/xr/web/shell.html" -o "$out/index.html"
