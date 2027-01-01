#!/usr/bin/env bash
# link.sh EMSCRIPTEN_CMAKE_BUILD OUT_JS ARG...: compiles and links sources with the engine libraries of the web client
# (nemibuild --target web, or ninja nemi_client). ARG: absolute source paths and more em++ flags.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${2:?Pass the output script}
cd "${1:?Pass the Emscripten CMake build directory}"
shift 2
rsp=CMakeFiles/nemi_client.dir
if [ ! -f "$rsp/includes_CXX.rsp" ]; then # a Ninja build keeps the same lists in its commands
    ninja -t commands nemi_client | python3 -c '
import re, sys
lines = sys.stdin.read().splitlines()
compile = next(l for l in lines if "apps/client/main.cpp.o" in l and " -c " in l)
print("\n".join(dict.fromkeys(re.findall(r"-I\S+|-DNEMI_VIDEO_WEB=1", compile))), file=open(sys.argv[1], "w"))
print("\n".join(re.findall(r"\S*lib\S+\.a(?=\s|$)|(?<=\s)-lm(?=\s)", lines[-1])), file=open(sys.argv[2], "w"))
' "$rsp/includes_CXX.rsp" "$rsp/linkLibs.rsp"
fi
em++ -std=c++20 -O2 -flto -DNDEBUG -DRMLUI_STATIC_LIB -ffile-prefix-map="$root"=. -I"$root" -I"$root/libraries/include" -isystem "$root/third_party/box3d/include" @"$rsp/includes_CXX.rsp" \
    "$@" @"$rsp/linkLibs.rsp" -o "$out" \
    -sUSE_WEBGL2=1 -sMAX_WEBGL_VERSION=2 -sMIN_WEBGL_VERSION=2 -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=2097152 \
    -lidbfs.js --js-library "$root/engine/platform/web/fledge/generated/nemi_web_fdg.js"
