#!/usr/bin/env bash
# build.sh EMSCRIPTEN_CMAKE_BUILD OUT
# The reader answers unclear sentences with exceptions, and the web client is built without them: it is compiled here.
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
DEMO_LIBS="-fexceptions $root/engine/playtest/MechanicComposer.cpp $root/engine/game/MechanicTrial.cpp" exec bash "$here/../shared/build.sh" mechanic-composer "$@"
