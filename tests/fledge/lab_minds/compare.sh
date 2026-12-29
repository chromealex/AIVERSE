#!/bin/bash
# Compares characters in Fledge (engine/fledge/mind_*.fdg) with the old C++ headers: both sides do the same random operations and write down every answer and the
# bytes of every save.   LAB=<empty folder> FLEDGE=<compiler> tests/fledge/lab_minds/compare.sh turns_plans_groups [FIRST_SEED] [SEEDS] [TICKS]
# DUMP=1 old IN and new IN dump show the bytes instead of their sums. Run tools/fledge/generate.py first; the old side needs engine/fledge/generated.
set -e
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../.." && pwd)
name=$1; lab=${LAB:?a folder outside of the repository}; mkdir -p "$lab"/{obj,f,in,out}; lab=$(cd "$lab" && pwd)
export here root lab
one() {
	cd "$root"; local f=$1 n; n=$lab/obj/$(echo "${f%.*}" | tr / _).o
	[ "$n" -nt "$f" ] && return 0
	case $f in
	*.c) gcc -std=gnu11 -O1 -w -ffunction-sections -fdata-sections -c "$f" -o "$n" ;;
	*) g++ -std=c++20 -O1 -w -ffunction-sections -fdata-sections -I. -Iengine -Ilibraries/include -isystem third_party -isystem third_party/stb -c "$f" -o "$n" ;;
	esac
}
export -f one
old="tests/fledge/lab_minds/$name.cpp engine/sim/Simulation.cpp engine/data/Json.cpp engine/core/Fixed.cpp engine/fledge/Minds.cpp engine/fledge/Plans.cpp engine/mechanics/fledge/DecisionLod.cpp"
for x in "" _base _core _sim; do old="$old engine/fledge/generated/nemi_fdg$x.c"; done
printf '%s\n' $old | xargs -P "$(nproc)" -I{} bash -c 'one {}'
g++ -o "$lab/old" $(for f in $old; do echo "$lab/obj/$(echo "${f%.*}" | tr / _).o"; done) -Wl,--gc-sections -lpthread -lm -ldl
ln -sf "$root"/engine/fledge/*.fdg "$root"/engine/fledge/fledge.{toml,lock} "$here"/*.fdg "$lab/f/"
(cd "$lab/f" && "${FLEDGE:-fledge}" build --release "$name.fdg" -o "$lab/new")
rm -f "$lab"/in/* "$lab"/out/*; cd "$lab"
python3 "$here/$name.py" "${2:-1}" "${3:-400}" "${4:-30}"
ls in | sed 's/.txt//' | xargs -P "$(nproc)" -I{} bash -c './old in/{}.txt >out/{}.a 2>&1; echo "exit $?" >>out/{}.a; ./new in/{}.txt >out/{}.b 2>&1; echo "exit $?" >>out/{}.b; cmp -s out/{}.a out/{}.b || echo {}' | sort -n >bad.txt
echo "$(wc -l <bad.txt) of $(ls in | wc -l) differ, $(cat out/*.a | wc -l) lines"
for x in $(head -3 bad.txt); do echo "seed $x"; diff out/$x.a out/$x.b | head -8 | cut -c1-400; done
[ ! -s bad.txt ]
