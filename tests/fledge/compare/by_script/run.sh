#!/usr/bin/env bash
# Runs a random comparison of Fledge code with the C++ that it replaces: the C++ program makes the cases, does them with the old code and writes NAME.script and NAME.old,
# the Fledge program does the same script and writes NAME.new, cases.py compares case by case. See README.md.
# Usage: FLEDGE=<compiler> tests/fledge/compare/by_script/run.sh rigid|stage PROGRAM [CASES] [SEED]. WORK is where it builds (objects are kept there).
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
export root="$(cd "$here/../../../.." && pwd)"
area="$1" program="$2" cases="${3:-200}" seed="${4:-1}"
fledge="${FLEDGE:-fledge}"
work="${WORK:-${TMPDIR:-/tmp}/nemi-lab}/$area"
export objects="$work/o"
mkdir -p "$objects" "$work/fledge"
flags="-O1 -ffp-contract=off -DNDEBUG -w -I$here/$area -I$root -I$root/libraries/include -I$root/third_party"
cd "$root"
case "$area" in
    rigid)
        flags+=" -DBOX3D_DISABLE_SIMD -Ithird_party/box3d/include -Ithird_party/box3d/src -DNEMI_ENABLE_PHYSICS=1 -DNEMI_PHYSICS_ABI=\\\"lab\\\""
        sources=(third_party/box3d/src/*.c engine/physics/*.cpp engine/physics/fledge/*.cpp engine/destruction/fledge/Destruction.cpp engine/fledge/Weather.cpp
                 engine/mechanics/fledge/Magnets.cpp engine/physis/fledge/Nature.cpp engine/core/Fixed.cpp engine/data/Json.cpp)
        main="lab_$program" ;;
    stage)
        sources=(engine/animation/director/NeuralLocomotionProvider.cpp engine/animation/fledge/*.cpp engine/core/Fixed.cpp engine/data/Json.cpp engine/fledge/Neural.cpp
                 engine/fledge/NeuralPlan.cpp engine/gfx/fledge/GpuShares.cpp engine/neural/*.cpp engine/render/Animation*.cpp engine/render/FullBodyIK.cpp engine/render/Model.cpp
                 engine/render/ModelClips.cpp engine/render/ProceduralMesh.cpp engine/render/SurfaceLocomotion.cpp engine/render/fledge/ModelRows.cpp
                 engine/render/fledge/Uploads.cpp engine/render/graph/*.cpp engine/spatial/fledge/BoxGpu.cpp)
        case "$program" in director) main=lab2 ;; stage) main=lab3 ;; ways) main=lab4 ;; *) main=lab ;; esac ;;
    *) echo "unknown area: $area" >&2; exit 2 ;;
esac
export flags
one() {
    local out="$objects/$(tr / _ <<<"$1").o"
    [ "$out" -nt "$1" ] && return
    case "$1" in *.c) eval gcc -std=gnu17 $flags -c "$1" -o "$out" ;; *) eval g++ -std=c++20 $flags -c "$1" -o "$out" ;; esac
}
export -f one
printf '%s\n' "${sources[@]}" "tests/fledge/compare/by_script/$area/$program.cpp" | xargs -P "$(getconf _NPROCESSORS_ONLN)" -I{} bash -c 'one {}'
generated="$objects/fledge.a"   # the engine's generated C: run tools/fledge/generate.py first
[ -f "$generated" ] && [ "$generated" -nt engine/fledge/generated/nemi_fdg.h ] || NEMI_FLEDGE_OPT=-O1 tools/fledge/object.sh "$generated"
list=(); for s in "${sources[@]}"; do list+=("$objects/$(tr / _ <<<"$s").o"); done
# what the program does not reach may stay without a definition
g++ -o "$work/$program.bin" "$objects/tests_fledge_compare_by_script_${area}_$program.cpp.o" "${list[@]}" "$generated" -no-pie -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all -ldl -lm -lpthread
cp engine/fledge/*.fdg engine/fledge/fledge.* engine/fledge/*.c "$here/$area"/*.fdg "$work/fledge/"
"$fledge" build --release "$work/fledge/$main.fdg" -o "$work/$main.new.bin" > "$work/build.json" || { head -c 3000 "$work/build.json"; exit 1; }
cd "$work"
if [ "$area" = rigid ]; then "./$program.bin" "$cases" "$program" "$seed"; "./$main.new.bin" "$program"
elif [ "$program" = director ]; then FIX="$root/tests/neural/fixtures" "./$program.bin" "$cases"; "./$main.new.bin" "$root/tests/neural/fixtures" "$cases"
else "./$program.bin" "$cases"; "./$main.new.bin" "$program"; fi
python3 "$here/cases.py" "$program"
