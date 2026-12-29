#!/usr/bin/env bash
# fledge.sh OUT.o: the Fledge code of the small demos for the web, with the flags of platform/cmake/Fledge.cmake
set -euo pipefail
cd "$(dirname "$0")/../.."
emcc -std=gnu11 -O3 -fwrapv -fno-math-errno -fno-trapping-math -ffp-contract=off -fno-strict-aliasing -w -D__wasi__ -mno-simd128 -fno-lto \
    -ffile-prefix-map="$PWD"=. -c demos/shared/fledge/generated/nemi_demos_fdg.c -o "${1:?Pass the object file}"
