#!/usr/bin/env bash
# build.sh DEMO EMSCRIPTEN_CMAKE_BUILD OUT: links demos/DEMO/main.cpp with the engine libraries of the web client
# (aiversebuild --target web, or ninja aiverse_client) and puts the page next to it.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
demo="$root/demos/${1:?Pass the demo folder name}"
build=$(cd "${2:?Pass the Emscripten CMake build directory}" && pwd)
mkdir -p "${3:?Pass the output directory}"
out=$(cd "$3" && pwd)
cd "$build"
rsp=CMakeFiles/aiverse_client.dir
if [ ! -f "$rsp/includes_CXX.rsp" ]; then # a Ninja build keeps the same lists in its commands
    ninja -t commands aiverse_client | python3 -c '
import re, sys
lines = sys.stdin.read().splitlines()
compile = next(l for l in lines if "apps/client/main.cpp.o" in l and " -c " in l)
print("\n".join(dict.fromkeys(re.findall(r"-I\S+|-DAIVERSE_VIDEO_WEB=1", compile))), file=open(sys.argv[1], "w"))
print("\n".join(re.findall(r"\S*lib\S+\.a(?=\s|$)|(?<=\s)-lm(?=\s)", lines[-1])), file=open(sys.argv[2], "w"))
' "$rsp/includes_CXX.rsp" "$rsp/linkLibs.rsp"
fi
em++ -std=c++20 -O2 -flto -DNDEBUG -DRMLUI_STATIC_LIB -ffile-prefix-map="$root"=. -I"$root" -I"$root/libraries/include" @"$rsp/includes_CXX.rsp" \
    "$demo/main.cpp" @"$rsp/linkLibs.rsp" -o "$out/index.js" \
    -sUSE_WEBGL2=1 -sMAX_WEBGL_VERSION=2 -sMIN_WEBGL_VERSION=2 -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=2097152 \
    -sEXPORTED_RUNTIME_METHODS=UTF8ToString -lidbfs.js -sFETCH=1 -lwebsocket.js
cp "$demo/index.html" "$root/demos/shared/stage.css" "$root/demos/shared/stage.js" "$out/"
sdk=$(dirname "$(command -v em++)")
cat "$build/notices/THIRD_PARTY_NOTICES.txt" "$root/LICENSE" "$sdk/LICENSE" \
    "$sdk/system/lib/libcxx/LICENSE.TXT" "$sdk/system/lib/libc/musl/COPYRIGHT" | tr -d '\r' > "$out/THIRD_PARTY_NOTICES.txt"
