#!/usr/bin/env bash
# build.sh EMSCRIPTEN_CMAKE_BUILD OUT
root=$(cd "$(dirname "$0")/../.." && pwd)
DEMO_LIBS="$root/engine/net/shard/WorldShard.cpp $root/engine/net/shard/ShardTrial.cpp" exec bash "$root/demos/shared/build.sh" world-servers "$@"
