#!/usr/bin/env bash
# Reuse the Emscripten client dependencies built by nemibuild --target web.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
demo="$root/demos/ui-model-view"
build=$(cd "${1:?Pass the Emscripten CMake build directory}" && pwd)
mkdir -p "${2:?Pass the output directory}"
out=$(cd "$2" && pwd)
cd "$build"
rsp=CMakeFiles/nemi_client.dir
em++ -std=c++20 -Oz -flto -DNDEBUG -DRMLUI_STATIC_LIB @"$rsp/includes_CXX.rsp" \
    "$demo/main.cpp" @"$rsp/linkLibs.rsp" -o "$out/index.js" \
    --preload-file="$root/demos/client-command-controls/models/portrait-animated.gltf@/content/models/portrait-animated.gltf" \
    --preload-file="$root/engine/assets/ui@/content/engine/ui" \
    --preload-file="$root/engine/assets/fonts/ui.ttf@/content/engine/fonts/ui.ttf" \
    -sUSE_WEBGL2=1 -sMAX_WEBGL_VERSION=2 -sMIN_WEBGL_VERSION=2 -sALLOW_MEMORY_GROWTH=1 \
    -lidbfs.js --js-library "$root/engine/platform/web/fledge/generated/nemi_web_fdg.js"
python3 -B "$root/tools/site/web_demos.py" --loader "$out/index.js"
cp "$demo/index.html" "$out/index.html"
