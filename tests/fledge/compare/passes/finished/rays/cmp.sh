#!/bin/bash
# cmp.sh CXX [FLAGS]
. "$(dirname "${BASH_SOURCE[0]}")/../../env.sh"
R=$REPO; O=$OLD; X=$1; shift; T=$WORK/rays_$X; mkdir -p $T
F="-std=c++20 -O1 -ffp-contract=off -fno-math-errno -w $*"
for s in n o; do D=$R; [ $s = o ] && D=$O; for f in RtDeform RtDenoise RtReflections RtMaterials; do $X $F -I$D -c $D/engine/render/$f.cpp -o $T/$s$f.o & done; $X $F -I$D -c $R/tests/fledge/ray_passes.cpp -o $T/${s}t.o & wait; done
for s in n o; do $X $T/${s}t.o $T/${s}RtDeform.o $T/${s}RtDenoise.o $T/${s}RtReflections.o $T/${s}RtMaterials.o $WORK/allfdg.o -Wl,-z,muldefs -Wl,--start-group $(ls $BUILD/libnemi_*.a) -Wl,--end-group -lm -lpthread -ldl -o $T/$s 2>&1 | grep -E 'undefined|error|cannot' | sort -u | head -8; echo "$X $s:"; $T/$s; done
