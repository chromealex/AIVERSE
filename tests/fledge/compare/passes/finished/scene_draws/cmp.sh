#!/bin/bash
# cmp.sh TEST GLUE OLD CXX [FLAGS]
. "$(dirname "${BASH_SOURCE[0]}")/../../env.sh"
R=$REPO; N=$1; G=$2; O=$3; X=$4; shift 4; T=$WORK/r3_$N$X; mkdir -p $T
F="-std=c++20 -O2 -ffp-contract=off -fno-math-errno -I$R -Wall $*"
$X $F -c $R/tests/fledge/$N.cpp -o $T/t.o & $X $F -c $R/engine/render/fledge/$G.cpp -o $T/n.o & $X $F -w -c $O -o $T/o.o & wait
for s in n o; do $X $T/t.o $T/$s.o $WORK/r3small.o -Wl,-z,muldefs -Wl,--start-group $(ls $BUILD/libnemi_{fledge,engine}.a 2>/dev/null) -Wl,--end-group -lm -lpthread -ldl -o $T/$s 2>&1 | grep -E 'undefined|error' | sort -u | head -5; echo "$X $s:"; $T/$s; done
