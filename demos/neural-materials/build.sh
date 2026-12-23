#!/usr/bin/env bash
# build.sh EMSCRIPTEN_CMAKE_BUILD OUT
here=$(cd "$(dirname "$0")" && pwd)
DEMO_FILES="$here/content" exec bash "$here/../shared/build.sh" neural-materials "$@"
