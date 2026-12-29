#!/usr/bin/env bash
# Builds calls.fdg, the calls of gRPC of a page without any C++, with Emscripten.
# Usage: FLEDGE=<compiler> tests/web/network/build_calls.sh <out-dir>, then node tests/web/network/run.mjs <out-dir> --calls. emcc must be on PATH.
set -euo pipefail
root="$(cd "$(dirname "$0")/../../.." && pwd)"
out="$(mkdir -p "${1:?output directory}" && cd "$1" && pwd)"
source="$(mktemp -d)"
trap 'rm -rf "$source"' EXIT
cp "$root"/engine/fledge/*.fdg "$root"/engine/fledge/fledge.* "$source"
cp -r "$root/engine/platform/web/fledge/web" "$source"
cp "$root/tests/web/network/calls.fdg" "$source/calls_page.fdg"
(cd "$source" && "${FLEDGE:-fledge}" build --release --target wasm32-emscripten --lib static calls_page.fdg -o "$out/calls_page.c")
cat > "$out/main.c" <<'C'
#include "calls_page.h"
int main(void) { nemi_calls_start(); calls_page_keep(); }
C
emcc -O1 -w -std=gnu11 -fwrapv -fno-strict-aliasing -D__wasi__ -include "$root/engine/fledge/WebRandom.h" "$out/main.c" "$out/calls_page.c" \
  --js-library "$out/calls_page.js" -sALLOW_MEMORY_GROWTH -sEXIT_RUNTIME=0 -o "$out/index.html"
