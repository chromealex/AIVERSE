#!/bin/bash
# cmp.sh TEST CXX [FLAGS]: old headers against the new code
. "$(dirname "${BASH_SOURCE[0]}")/../../env.sh"
R=$REPO; O=$OLD; N=$1; X=$2; shift 2; T=$WORK/gs_$N$X; mkdir -p $T; cp $R/tests/fledge/recorder.h $O/tests/fledge/
F="-std=c++20 -O1 -ffp-contract=off -fno-math-errno -w $*"; S=${SRC:-$R/tests/fledge/$N.cpp}
$X $F -I$R -c $S -o $T/n.o & $X $F -I$O -c $S -o $T/o.o & $X $F -I$R -c $R/engine/render/fledge/GpuCommands.cpp -o $T/g.o & $X $F -I$R -c $R/engine/compute/fledge/DeviceDoor.cpp -o $T/d.o & wait
L="$T/d.o $WORK/allfdg.o -Wl,-z,muldefs -Wl,--start-group $(ls $BUILD/libnemi_*.a) -Wl,--end-group -lm -lpthread -ldl"
for s in n o; do g=; [ $s = n ] && g=$T/g.o; ($X $T/$s.o $g $L -o $T/$s 2>&1 | grep -E 'undefined|error|cannot' | sort -u | head -8) & done; wait
for s in n o; do $T/$s > $T/$s.txt 2>&1 & done; wait; for s in n o; do echo "$X $s:"; head -${LINES_MAX:-6} $T/$s.txt; done
