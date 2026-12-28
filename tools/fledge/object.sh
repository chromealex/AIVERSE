#!/usr/bin/env bash
# Compiles the engine's Fledge code (or the editor's) into one object, with the flags of platform/cmake/Fledge.cmake, for
# scripts and checks that compile a few engine files by hand: engine/data/Json.cpp and most of the engine call it.
# Usage: tools/fledge/object.sh <out.o> [engine|editor]. CC chooses the compiler; emcc is built for the web.
set -euo pipefail
out="${1:?object to write}"
root="$(cd "$(dirname "$0")/../.." && pwd)"
case "${2:-engine}" in
    engine) source="$root/engine/fledge/generated/nemi_fdg.c" ;;
    editor) source="$root/apps/editor/fledge/generated/nemi_editor_fdg.c" ;;
    *) echo "unknown library: $2" >&2; exit 2 ;;
esac
cc="${CC:-cc}"
flags=(-std=gnu11 "${NEMI_FLEDGE_OPT:--O3}" -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing
       -ffunction-sections -fdata-sections -w)
if [[ "$(basename "$cc")" == emcc* ]]; then flags+=(-D__wasi__ -mno-simd128 -fno-lto); fi
"$cc" "${flags[@]}" -I "$root" -c "$source" -o "$out"
