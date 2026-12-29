#!/bin/bash
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
R=$REPO; X=$1; shift; T=$WORK/pp_$X; mkdir -p $T
F="-std=c++20 -O2 -ffp-contract=off -fno-math-errno -I$R -Wall $*"
$X $F -c $R/tests/fledge/post_passes.cpp -o $T/t.o & $X $F -c $R/engine/render/fledge/PrismaFrame.cpp -o $T/n.o & $X $F -c $HERE/prisma/passes_old.cpp -o $T/o.o &
for f in PrismaData PrismaCompositor graph/ShaderGraph; do $X $F -c $R/engine/render/$f.cpp -o $T/$(basename $f).o & done; wait
L="$T/t.o $T/PrismaData.o $T/PrismaCompositor.o $T/ShaderGraph.o"; for s in n o; do $X $L $T/$s.o $WORK/small.o -Wl,-z,muldefs -Wl,--start-group $(ls $BUILD/libnemi_{fledge,engine,shader_graph}.a 2>/dev/null) -Wl,--end-group -lm -lpthread -ldl -o $T/$s 2>&1 | grep -E 'undefined|error' | sort -u | head -5; echo "$X $s:"; $T/$s speed; done
