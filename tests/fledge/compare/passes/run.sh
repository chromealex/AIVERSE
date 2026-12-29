#!/bin/bash
# run.sh NAME CXX FROM TO: random cases FROM..TO, the old C++ against Fledge. NAME: queue rows choice batches card clusters. After setup.sh CXX.
# FROM and TO count the cases; four parts run beside each other. LOOK=1 shows all that the program says, for one case that differs.
. "$(dirname "$0")/env.sh"
N=$1 X=$2 A=$3 B=$4; S=$OLD; T=$WORK/$N$X; M=$WORK/${N}_fdg; mkdir -p "$T" "$M"
main=$(cd "$HERE/$N" && ls *_inputs.fdg trial_rows.fdg 2>/dev/null | head -1)
# The side in Fledge
(cd "$REPO/engine/fledge" && tar ch --exclude=./generated .) | tar x -C "$M"
cp "$HERE/shared_look_inputs.fdg" "$M/look_inputs.fdg"; cp "$HERE/$N"/*.fdg "$M/"
(cd "$M" && "$FLEDGE" build --release --lib shared "$main" -o "$WORK/$N.so" 2>&1 | cut -c1-1500 | tail -15)
# The side in C++. gfx::DeviceDoor and gpu.c lend the recording device to the Fledge side.
F="-std=c++20 -O1 -g1 -ffp-contract=off -fno-math-errno -w -I$S -I$S/libraries/include -I$S/third_party/lua -I$S/third_party -I$T"
cp "$REPO/tests/fledge/recorder.h" "$T/"
src=$HERE/$N/t.cpp; more=
if [ -f "$HERE/$N/make.py" ]; then
	python3 "$HERE/$N/make.py" "$HERE" "$S" "$T" || exit 1
	src=$T/t.cpp; more="$T/c.o"
	[ -f "$T/c.o" ] || $X $F -x c++ -c "$T/commands.inc" -o "$T/c.o" 2>&1 | grep error
fi
if [ "$N" = clusters ]; then
	more="$more $T/k.o $T/s.o"
	[ -f "$T/k.o" ] || $X $F -c "$S/engine/spatial/fledge/BoxGpu.cpp" -o "$T/k.o"
	[ -f "$T/s.o" ] || $X $F -c "$S/engine/render/StrataGpuCulling.cpp" -o "$T/s.o" 2>&1 | grep error
fi
case $N in choice | batches | card | clusters)
	more="$more $T/gpu.o $T/door.o"
	[ -f "$T/gpu.o" ] || gcc -O1 -c "$REPO/engine/fledge/gpu.c" -o "$T/gpu.o"
	[ -f "$T/door.o" ] || $X $F -c "$S/engine/compute/fledge/DeviceDoor.cpp" -o "$T/door.o" ;;
esac
case $N in batches | card | clusters)
	more="$more $T/m.o"
	[ -f "$T/m.o" ] || $X $F -c "$HERE/batches/m.cpp" -o "$T/m.o" ;;
esac
now=$(cat "$T"/*.inc "$src" "$T/recorder.h" 2>/dev/null | md5sum)
if [ ! -f "$T/t.o" ] || [ "$now" != "$(cat "$T/t.sum" 2>/dev/null)" ]; then rm -f "$T/t.o"; $X $F -c "$src" -o "$T/t.o" 2>&1 | grep error | head -20; echo "$now" > "$T/t.sum"; fi
$X -rdynamic "$T/t.o" $more "$WORK/renderer_$X"/*.o "$WORK/support_$X.a" "$WORK/allfdg_old.o" -Wl,-z,muldefs -lm -lpthread -ldl -o "$T/t" 2>&1 |
	grep -E 'undefined|error|cannot' | sort -u | head -12
[ -x "$T/t" ] || exit 1
if [ -n "$LOOK" ]; then "$T/t" "$A" "$B" "$WORK/$N.so" "$5"; exit; fi
step=$(((B - A + 3) / 4)); P=
for i in 0 1 2 3; do a=$((A + i * step)); b=$((a + step)); [ $b -gt "$B" ] && b=$B; [ $a -lt $b ] && { "$T/t" $a $b "$WORK/$N.so" > "$T/out$i.txt" 2>&1 & P="$P $!"; } || : > "$T/out$i.txt"; done
wait $P; cat "$T"/out?.txt | grep -v '^#define\|^): \|^model shader' | cut -c1-600 | tail -60
