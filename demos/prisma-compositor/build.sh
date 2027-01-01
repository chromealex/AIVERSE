#!/usr/bin/env bash
set -euo pipefail
out=${1:?Supply an external build directory}
root=$(cd "$(dirname "$0")/../.." && pwd)
if [[ $(uname -s) == Darwin ]]; then
    . "$root/tools/env/build_volume.sh"
    volume=$(nemi_build_volume || true)
    [[ -n "$volume" && -d "$volume" && "$out" == "$volume"/AIVERSE-builds/* ]] || { echo "Mac output must be under \$BUILD_VOLUME/AIVERSE-builds" >&2; exit 2; }
fi
mkdir -p "$out"
cd "$root"
# The engine's Fledge code.
CC=emcc bash tools/fledge/object.sh "$out/nemi_fdg.o"
CC=emcc bash tools/fledge/object.sh "$out/nemi_gl_fdg.o" gl
em++ -std=c++20 -O2 -fexceptions -I. demos/prisma-compositor/demo.cpp \
    engine/core/Fixed.cpp engine/data/Json.cpp engine/gfx/gl/fledge/OpenGLDevice.cpp engine/render/graph/ShaderGraph.cpp \
    engine/fledge/Graphs.cpp engine/gfx/fledge/GpuChoice.cpp engine/gfx/fledge/GpuShares.cpp "$out/nemi_fdg.o" "$out/nemi_gl_fdg.o" \
    engine/render/{Prisma,PrismaData,PrismaCompositor,PrismaScreenLighting,PrismaVolumeData,PrismaDlssStub,PhysicalSky,LocalFog}.cpp \
    -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sALLOW_MEMORY_GROWTH -sNO_EXIT_RUNTIME=1 \
    -sEXPORTED_RUNTIME_METHODS=ccall -o "$out/prisma.js"
cp demos/prisma-compositor/index.html "$out/"
