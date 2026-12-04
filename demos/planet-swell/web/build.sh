#!/usr/bin/env bash
# Reuse the Emscripten client dependencies built by aiversebuild --target web.
set -euo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
demo="$root/demos/planet-swell/web"
build=$(cd "${1:?Pass the Emscripten CMake build directory}" && pwd)
mkdir -p "${2:?Pass the output directory}"
out=$(cd "$2" && pwd)
cd "$build"
rsp=CMakeFiles/aiverse_client.dir
em++ -std=c++20 -Oz -flto -DNDEBUG -DRMLUI_STATIC_LIB -I"$root" -I"$root/libraries/include" @"$rsp/includes_CXX.rsp" \
    "$demo/swell.cpp" @"$rsp/linkLibs.rsp" -o "$out/index.js" \
    -sUSE_WEBGL2=1 -sMAX_WEBGL_VERSION=2 -sMIN_WEBGL_VERSION=2 -sALLOW_MEMORY_GROWTH=1 \
    -lidbfs.js -sFETCH=1 -lwebsocket.js
cp "$demo/index.html" "$demo/viewer.js" "$out/"
sdk=$(dirname "$(command -v em++)")
cat "$build/notices/THIRD_PARTY_NOTICES.txt" "$root/LICENSE" "$sdk/LICENSE" \
    "$sdk/system/lib/libcxx/LICENSE.TXT" "$sdk/system/lib/libc/musl/COPYRIGHT" | tr -d '\r' > "$out/THIRD_PARTY_NOTICES.txt"
