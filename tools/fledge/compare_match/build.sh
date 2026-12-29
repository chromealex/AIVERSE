#!/bin/bash
# build.sh BUILD OUT: makes OUT/old_match (needs a finished build of nemi_game and nemi_actor in BUILD) and OUT/compare (needs FLEDGE=<compiler>).
set -e
cd "$(dirname "$0")/../../.."; build=$(realpath "$1"); mkdir -p "$2"; out=$(realpath "$2")
g++ -DNEMI_TEMPLATES_DIR='"/x"' -I"$build/gen" -I. -Iengine/game -Ilibraries/include -Ithird_party/lua -DNDEBUG -std=c++20 -ffp-contract=off -w -O1 \
    -c tools/fledge/compare_match/old_match.cpp -o "$out/old_match.o"
# the game library names the GPU door of Fledge, which a program without graphics does not have
echo 'void abort(void);' > "$out/no_gpu.c"
for n in address ask data make none uniforms free take; do echo "long nemi_gpu_$n(void) { abort(); }"; done >> "$out/no_gpu.c"
gcc -w -c "$out/no_gpu.c" -o "$out/no_gpu.o"
(cd "$build" && g++ -fuse-ld=gold -o "$out/old_match" "$out/old_match.o" "$out/no_gpu.o" -Wl,--start-group libnemi_game.a libnemi_net.a \
    engine/actor/libnemi_actor.a engine/actor/libnemi_content_reader.a games/voxel-sandbox/libnemi_voxelgame.a engine/actor/libnemi_world.a \
    libnemi_vehicles.a libnemi_roads.a libnemi_lua.a libnemi_engine.a libnemi_pack.a libnemi_fledge.a libnemi_system.a libnemi_native_registry.a -Wl,--end-group -lpthread -ldl -lm)
python3 tools/fledge/run.py --release "$out/compare" tools/fledge/compare_match/compare.fdg
