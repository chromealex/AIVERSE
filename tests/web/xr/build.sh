#!/usr/bin/env bash
# Builds the test of WebXR with Emscripten.
# Usage: tests/web/xr/build.sh <out-dir>, then NODE_PATH=<where playwright is> node tests/web/xr/run.mjs <out-dir>. emcc must be on PATH.
set -euo pipefail
root="$(cd "$(dirname "$0")/../../.." && pwd)"
out="$(mkdir -p "${1:?output directory}" && cd "$1" && pwd)"
cd "$root"
CC=emcc bash tools/fledge/object.sh "$out/nemi_web_fdg.o" web
em++ -std=c++20 -O1 -DNEMI_WEB_XR=1 -ffile-prefix-map="$root"=. -I. -Iengine -Iengine/pack -Ilibraries/include \
  tests/web/xr/xr.cpp engine/xr/WebXrHost.cpp engine/platform/web/fledge/Web.cpp \
  "$out/nemi_web_fdg.o" --js-library engine/platform/web/fledge/generated/nemi_web_fdg.js \
  -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sEXPORTED_RUNTIME_METHODS=ccall -sALLOW_MEMORY_GROWTH \
  --shell-file tests/web/xr/shell.html -o "$out/index.html"
