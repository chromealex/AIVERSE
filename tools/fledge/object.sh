#!/usr/bin/env bash
# Compiles the engine's Fledge code (or that of its OpenGL backend, the browser, the editor, nemibuild or the small programs) into one object, with the flags of platform/cmake/Fledge.cmake, for
# scripts and checks that compile a few engine files by hand: engine/data/Json.cpp and most of the engine call it.
# Usage: tools/fledge/object.sh <out.o> [engine|gl|web|editor|build|tools]. CC chooses the compiler; emcc is built for the web.
set -euo pipefail
out="${1:?object to write}"
root="$(cd "$(dirname "$0")/../.." && pwd)"
case "${2:-engine}" in
    engine) sources=("$root"/engine/fledge/generated/nemi_fdg*.c) ;;   # one for each area, and the runtime
    gl) sources=("$root/engine/gfx/gl/fledge/generated/nemi_gl_fdg.c") ;;
    web) sources=("$root/engine/platform/web/fledge/generated/nemi_web_fdg.c") ;;
    editor) sources=("$root/apps/editor/fledge/generated/nemi_editor_fdg.c") ;;
    build) sources=("$root/tools/nemibuild/fledge/generated/nemi_build_fdg.c") ;;
    tools) sources=("$root/tools/programs/fledge/generated/nemi_tools_fdg.c" "$root/tools/programs/fledge/run.c") ;;   # then: cc -DNEMI_TOOL='"NAME"' tools/programs/fledge/main.c <out.o> -lm -lpthread
    *) echo "unknown library: $2" >&2; exit 2 ;;
esac
cc="${CC:-cc}"
flags=(-std=gnu11 "${NEMI_FLEDGE_OPT:--O3}" -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing
       -ffunction-sections -fdata-sections -w)
if [[ "$(basename "$cc")" == emcc* ]]; then flags+=(-D__wasi__ -mno-simd128 -fno-lto -include "$root/engine/fledge/WebRandom.h"); fi
parts="$(mktemp -d)"
trap 'rm -rf "$parts"' EXIT
export parts root cc
# as many at a time as there are processors
printf '%s\n' "${sources[@]}" | xargs -P "$(getconf _NPROCESSORS_ONLN)" -I{} \
    bash -c 'source="$1"; shift; "$cc" "$@" -I "$root" -c "$source" -o "$parts/$(basename "$source" .c).o"' _ {} "${flags[@]}"
"$cc" -r -o "$out" "$parts"/*.o
