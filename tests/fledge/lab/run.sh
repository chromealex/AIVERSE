#!/bin/bash
# Compares Fledge modules that nothing calls yet with the C++ they replace:
#   FLEDGE=<compiler> BUILD=<CMake build with the libraries of the engine> tests/fledge/lab/run.sh NAME MODE [SEED...]
# NAME is a folder beside this file, MODE is x (fixed point) or f (floating point). N: how many matches or cases for each seed.
# ENGINE: the tree BUILD was made from, if it is not this one. WORK: where to write, else BUILD/fledge_lab. EXTRA: more .cpp files for MODE f,
# beside those of NAME/float_units.txt.
# An own copy of the changed modules: MODULES=<folder>, its files go over those of engine/fledge.
set -eo pipefail
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../.." && pwd)
name=$1 mode=$2; shift 2; seeds=${*:-1 1001}
: "${FLEDGE:?path of the compiler of engine/fledge/generated/VERSION}" "${BUILD:?folder of a CMake build with libnemi_engine}"
engine=${ENGINE:-$root}; work=${WORK:-$BUILD/fledge_lab}/$name; program=$here/$name/program.cpp
rm -rf "$work/src"; mkdir -p "$work/src" "$work/f"
# The modules, without the exports of the engine, and the exports of the lab in their place.
(cd "$root/engine/fledge" && find . -path ./generated -prune -o -path ./exports -prune -o -type f \( -name '*.fdg' -o -name '*.h' -o -name '*.c' -o -name 'fledge.*' \) ! -name nemi_fdg.fdg -print0 | xargs -0 cp --parents -t "$work/src")
[ -z "$MODULES" ] || cp -r "$MODULES"/*.fdg "$work/src/"
cp "$here/$name/exports.fdg" "$work/src/nemi_fdg.fdg"
[ ! -f "$here/$name/prepare.py" ] || python3 "$here/$name/prepare.py" "$work/src"
cd "$work/src"
feature=   # game/num is one kind of number, chosen when it is compiled
if [ "$mode" = f ] && grep -q '^use game/num' nemi_fdg.fdg; then feature="--feature float"; fi
"$FLEDGE" build --release $feature --lib static nemi_fdg.fdg -o x.a --emit-c lab.c | { grep -v '"ok":true' || true; } | head -c 4000
PYTHONPATH="$root/tools/fledge" PYTHONDONTWRITEBYTECODE=1 python3 -c 'import generate as g
s = open("lab.c").read(); open("lab.c", "w").write(g.with_inlined_values(g.with_likely_loops(s)))'
clang -std=gnu11 -fwrapv -O3 -fno-math-errno -fno-trapping-math -ffp-contract=off -fno-strict-aliasing -w -I. -c lab.c -o ../lab.o
clang -std=gnu11 -O2 -w -I"$engine" -I. -c gpu.c -o ../gpu.o
# A place inside a list, which the runtime of Fledge has and the emitted C only declares.
echo 'void* fdg_c_offset(void* list, long long bytes) { return (char*)list + bytes; }' | clang -O2 -x c -c - -o ../inside.o
cd ..
# The engine has exports of the same names: those of the lab get lab_ in front.
nm -g --defined-only lab.o | awk '{print $3" lab_"$3}' > names.txt
objcopy --redefine-syms=names.txt lab.o lab_named.o

flags="-std=c++20 -O1 -w -ffp-contract=off -I$here/$name -I$here/$name/shadow -I$here -I$engine -I$root -isystem $engine/third_party/box3d/include -I$engine/libraries/include -I$engine/engine/physis"
libs="-L$BUILD -Wl,--start-group -lnemi_game -lnemi_engine -lnemi_fledge -Wl,--end-group -lpthread -lm -ldl"
more=
if [ "$mode" = f ]; then   # the libraries are built for fixed point; what depends on the kind of number is built anew
	flags="$flags -DNEMI_NUMERIC_FLOAT=1"
	for u in spatial/CubeSphere physis/fledge/Files core/Fixed core/FixedMath data/Json physis/fledge/Nature physis/PhysisAutoInstall mechanics/fledge/ReactiveTargets sim/Simulation mechanics/fledge/SmallArms world/fledge/SpatialWorld game/Surface mechanics/fledge/Trades mechanics/fledge/WeaponClock $(cat "$here/$name/float_units.txt" 2>/dev/null) $EXTRA; do
		o=f/$(basename "$u").o; more="$more $o"
		[ "$o" -nt "$engine/engine/$u.cpp" ] || clang++ $flags -c "$engine/engine/$u.cpp" -o "$o" &
	done; wait
fi
wrong=0
if grep -q 'ifdef OLD' "$program"; then   # two programs that write down all calls to the device
	# The program names the exports without lab_, so it needs them declared.
	mkdir -p inc/engine/fledge/generated; cp "$engine"/engine/fledge/*.h inc/engine/fledge/; cp "$engine"/engine/fledge/generated/*.h inc/engine/fledge/generated/
	python3 - "$engine/engine/fledge/generated/nemi_fdg.h" <<'P'
import re, sys
lab, h = open('src/nemi_fdg.h').read(), open(sys.argv[1]).read()
have = set(re.findall(r'\} (\w+);', h)); types = ''
for x in re.finditer(r'^typedef (?:struct|enum|uint8_t)[^\n]*$(?:\nFL_STATIC[^\n]*)*', lab, re.M):
    n = re.findall(r'\} (\w+);', x.group(0))
    if n and n[0] not in have: types += x.group(0) + '\n'
calls = '\n'.join(l for l in lab.split('\n') if re.search(r'nemi_fdg_\w+\(.*;', l))
open('inc/engine/fledge/generated/nemi_fdg.h', 'w').write(h + types + 'extern "C" {\n' + calls + '\n}\n')
P
	clang++ $flags -DOLD "$program" $more -o "old_$mode" $libs
	g++ -Iinc $flags -c "$program" -o new.o
	objcopy --redefine-syms=names.txt new.o new_named.o
	g++ new_named.o $more lab_named.o gpu.o inside.o -o "new_$mode" $libs
	for s in $seeds; do
		for e in old new; do "./${e}_$mode" p "$s" "${N:-1}" > "${e}_${mode}_$s.txt" & done; wait
		if cmp "old_${mode}_$s.txt" "new_${mode}_$s.txt"; then echo "$name $mode $s: equal, $(wc -l < "new_${mode}_$s.txt") lines"; else wrong=1; fi
	done
else   # one program with both
	clang++ $flags -c "$program" -o "program_$mode.o"
	g++ "program_$mode.o" $more lab_named.o gpu.o inside.o -o "both_$mode" $libs
	for s in $seeds; do echo "$name $mode $s:"; "./both_$mode" "$s" "${N:-40}" || wrong=1; done
fi
exit $wrong
