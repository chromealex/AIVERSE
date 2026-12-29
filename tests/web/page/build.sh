#!/usr/bin/env bash
# Builds the test of the page of a web game with Emscripten.
# Usage: tests/web/page/build.sh <out-dir>, then NODE_PATH=<where playwright is> node tests/web/page/run.mjs <out-dir>. emcc must be on PATH.
set -euo pipefail
root="$(cd "$(dirname "$0")/../../.." && pwd)"
out="$(mkdir -p "${1:?output directory}" && cd "$1" && pwd)"
cd "$root"
CC=emcc bash tools/fledge/object.sh "$out/nemi_fdg.o"
CC=emcc bash tools/fledge/object.sh "$out/nemi_web_fdg.o" web
em++ -std=c++20 -O1 -ffile-prefix-map="$root"=. -I. -Iengine -Iengine/pack -Ilibraries/include \
  tests/web/page/page.cpp engine/platform/web/PlatformWeb.cpp engine/platform/web/fledge/Page.cpp engine/platform/web/fledge/Web.cpp \
  engine/platform/haptics/HapticsWeb.cpp engine/platform/gamepad/GamepadWeb.cpp engine/platform/speech/SystemSpeechWeb.cpp \
  engine/platform/{PlatformCommon,HostRules,KeyNames,Plugins}.cpp engine/pack/{Pack,PackCrypto,ProtectedKey,Chunks}.cpp \
  engine/pack/fledge/Digests.cpp engine/pack/http/HttpNone.cpp engine/data/Json.cpp engine/fledge/{Secrets,Zstd}.cpp \
  "$out/nemi_fdg.o" "$out/nemi_web_fdg.o" --js-library engine/platform/web/fledge/generated/nemi_web_fdg.js -lidbfs.js \
  -sUSE_WEBGL2=1 -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sEXPORTED_RUNTIME_METHODS=ccall -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=4MB \
  --shell-file tests/web/page/shell.html -o "$out/index.html"
