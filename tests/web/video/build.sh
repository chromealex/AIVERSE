#!/usr/bin/env bash
# Builds the test of codecs and cameras of the web with Emscripten.
# Usage: tests/web/video/build.sh <out-dir>, then NODE_PATH=<where playwright is> node tests/web/video/run.mjs <out-dir>. emcc must be on PATH.
set -euo pipefail
root="$(cd "$(dirname "$0")/../../.." && pwd)"
out="$(mkdir -p "${1:?output directory}" && cd "$1" && pwd)"
cd "$root"
CC=emcc bash tools/fledge/object.sh "$out/nemi_fdg.o"
CC=emcc bash tools/fledge/object.sh "$out/nemi_web_fdg.o" web
em++ -std=c++20 -O1 -DNEMI_VIDEO_WEB=1 -ffile-prefix-map="$root"=. -I. -Iengine -Iengine/pack -Ilibraries/include \
  tests/web/video/video.cpp engine/video/web/{VideoCodecWeb,VideoEncoderWeb,CameraWeb}.cpp engine/platform/web/fledge/Web.cpp \
  engine/video/fledge/{VideoCodecConfig,MovieFile}.cpp engine/video/{VideoCodec,VideoPlanes,VideoColor,Mp4}.cpp \
  "$out/nemi_fdg.o" "$out/nemi_web_fdg.o" --js-library engine/platform/web/fledge/generated/nemi_web_fdg.js \
  -sEXPORTED_RUNTIME_METHODS=ccall -sALLOW_MEMORY_GROWTH --shell-file tests/web/video/shell.html -o "$out/index.html"
