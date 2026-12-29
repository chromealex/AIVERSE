#!/bin/sh
# The C++ that was, against engine/fledge, with random matches of people and worlds that last. See README.md.
#   run.sh build                          programs of both sides, into $WORK
#   run.sh matches "ENV..." N KIND...     N matches of each kind, played by the C++, then again by Fledge
#   run.sh lasting "ENV..." N KIND...     the same with every tick on the disk; the folders have to be equal
#   run.sh ledgers FROM TO                sessions of a ledger alone, damaged files too
# OLD: a worktree of the commit before (f1d8e34c1). LIBS: libnemi_*.a of its build, and in LIBS/game the objects of engine/game. FLEDGE: the compiler.
set -e
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../../.." && pwd)
: "${WORK:?a folder for programs and records}"; mkdir -p "$WORK"
what=$1; shift
case $what in
build)
    : "${OLD:?}" "${LIBS:?}" "${FLEDGE:?}"
    # Since then left and right are the other way round for cars; three places of the C++ are changed so.
    mkdir -p "$WORK/patched/engine/mechanics"
    sed 's/in\.steer=fxClamp(a\.right/in.steer=fxClamp(-a.right/' "$OLD/engine/mechanics/VehicleDrive.h" > "$WORK/patched/engine/mechanics/VehicleDrive.h"
    sed 's/v\.yaw+=Real::fromRatio(input\.right/v.yaw-=Real::fromRatio(input.right/' "$OLD/engine/actor/ActorSystems.cpp" > "$WORK/ActorSystems.cpp"
    cd "$OLD"
    cc="g++ -O2 -DNDEBUG -std=c++20 -w -I$WORK/patched -I. -Iengine/actor -Ilibraries/include -isystem third_party/box3d/include -c"
    $cc "$WORK/ActorSystems.cpp" -o "$WORK/systems.o"
    $cc engine/actor/ActorVehicles.cpp -o "$WORK/vehicles.o"
    $cc -D__EMSCRIPTEN__ engine/world/AsyncChunkStream.cpp -o "$WORK/chunks.o" # pieces of a world without a thread, always at the same tick
    libs=$(ls "$LIBS"/*.a | grep -vE "imgui|gpu|plugins|menus|scripts|demos|anatomy|wreck|strata_|editor|build_fledge|vivid")
    for p in matches lasting_matches ledgers; do
        $cc "$here/$p.cpp" -o "$WORK/$p.o"
        g++ "$WORK/$p.o" "$WORK/chunks.o" "$WORK/systems.o" "$WORK/vehicles.o" "$LIBS"/game/*.o -Wl,--start-group $libs -Wl,--end-group -Wl,--allow-multiple-definition -lpthread -ldl -o "$WORK/${p}_old"
    done
    rm -rf "$WORK/fledge"; mkdir "$WORK/fledge"
    cp -r "$root"/engine/fledge/*.fdg "$root"/engine/fledge/*.c "$root"/engine/fledge/fledge.* "$root/engine/fledge/game" "$root"/tests/fledge/modules/* "$here/ledgers.fdg" "$WORK/fledge"
    cd "$WORK/fledge"
    printf 'use actor_match_record as record\n\nfn main() { if let _ = record.play(args()[0], len(args())>1 ? int(args()[1]) : -1) { return } else e { print("failed: "+e) } }\n' > play_matches.fdg
    printf 'use actor_keeper_record as record\n\nfn main() { if let _ = record.play(args()[0], args()[1]) { return } else e { print("failed: "+e) } }\n' > play_lasting.fdg
    "$FLEDGE" fetch
    "$FLEDGE" build play_matches.fdg -o "$WORK/matches_new"
    "$FLEDGE" build play_lasting.fdg -o "$WORK/lasting_matches_new"
    "$FLEDGE" build ledgers.fdg -o "$WORK/ledgers_new" ;;
matches)
    cd "$WORK"; env=$1; n=$2; shift 2
    for k in "$@"; do env $env ./matches_old "m$k.txt" "$n" "$k" 2>/dev/null; echo "kind $k: $(./matches_new "m$k.txt" | tail -3)"; done ;;
lasting)
    cd "$WORK"; env=$1; n=$2; shift 2
    for k in "$@"; do
        rm -rf "folders/$k"; mkdir -p "folders/$k/old" "folders/$k/new"
        env REGIONS=1 DISK="$WORK/folders/$k/old" $env ./lasting_matches_old "l$k.txt" "$n" "$k" 2>/dev/null
        echo "kind $k: $(./lasting_matches_new "l$k.txt" "folders/$k/new" | tail -3)"; diff -rq "folders/$k/old" "folders/$k/new" || true
    done ;;
ledgers)
    cd "$WORK"; python3 "$here/ledgers.py" "$1" "$2" ;;
esac
