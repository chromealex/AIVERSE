#!/usr/bin/env bash
# Builds the network test of the web with Emscripten.
# Usage: tests/web/network/build.sh <out-dir>, then NODE_PATH=<where playwright is> node tests/web/network/run.mjs <out-dir>. emcc must be on PATH.
set -euo pipefail
root="$(cd "$(dirname "$0")/../../.." && pwd)"
out="$(mkdir -p "${1:?output directory}" && cd "$1" && pwd)"
cd "$root"
CC=emcc bash tools/fledge/object.sh "$out/nemi_fdg.o"
CC=emcc bash tools/fledge/object.sh "$out/nemi_web_fdg.o" web
em++ -std=c++20 -O1 -ffile-prefix-map="$root"=. -I. -Iengine -Iengine/pack -Ilibraries/include \
  tests/web/network/network.cpp engine/system/http/HttpWeb.cpp engine/net/WebSocket.cpp engine/grpc/WebTransport.cpp \
  engine/grpc/GrpcUtil.cpp engine/fledge/NetWeb.cpp engine/pack/fledge/Digests.cpp engine/platform/web/fledge/Web.cpp \
  "$out/nemi_fdg.o" "$out/nemi_web_fdg.o" --js-library engine/platform/web/fledge/generated/nemi_web_fdg.js \
  -sALLOW_MEMORY_GROWTH -sFORCE_FILESYSTEM -o "$out/index.html"
