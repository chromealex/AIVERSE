#!/bin/sh
# Tiny renderer sample. Run from repository root with the Emscripten SDK active.
set -eu
[ "$#" = 3 ] && [ "$1" = --target ] && [ "$2" = web ] || { echo "usage: build.sh --target web OUTPUT"; exit 2; }
out="$3"
mkdir -p "$out"
# The engine's Fledge code, with the flags of platform/cmake/Fledge.cmake.
emcc -std=gnu11 -O3 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -D__wasi__ -mno-simd128 \
    -c engine/fledge/generated/nemi_fdg.c -o "$out/nemi_fdg.o"
em++ -std=c++20 -I. -O2 -msimd128 -fno-fast-math -ffp-contract=off -DNDEBUG \
    -ffile-prefix-map="$PWD"=. -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 \
    -sALLOW_MEMORY_GROWTH -sENVIRONMENT=web \
    demos/liqua-optics/main.cpp engine/core/Fixed.cpp engine/gfx/gl/GfxGL.cpp engine/fluid/LiquaRender.cpp \
    engine/gfx/fledge/GpuShares.cpp engine/fledge/Liquid.cpp "$out/nemi_fdg.o" \
    -o "$out/index.js"
rm "$out/nemi_fdg.o"
cp demos/liqua-optics/index.html "$out/"
