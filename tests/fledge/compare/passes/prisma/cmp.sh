#!/bin/bash
# cmp.sh CXX FLAGS...: builds the test with the new and with the old code and prints both
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
R=$REPO; X=$1; shift; T=$WORK/pf_$X; mkdir -p $T
F="-std=c++20 -O2 -ffp-contract=off -fno-math-errno -I$R -I$HERE/prisma $*"
$X $F -c $R/tests/fledge/post_frame.cpp -o $T/t.o & $X $F -c $R/engine/render/fledge/PrismaFrame.cpp -o $T/n.o & $X $F -c $HERE/prisma/old2.cpp -o $T/o1.o 2>&1 | grep error & $X $F -c $HERE/prisma/chain_old.cpp -o $T/o2.o & $X $F -c $HERE/prisma/chain_shim.cpp -o $T/o3.o & 
for f in PrismaData PrismaCompositor graph/ShaderGraph; do $X $F -c $R/engine/render/$f.cpp -o $T/$(basename $f).o & done; wait
$X -r -nostdlib -o $T/o.o $T/o1.o $T/o2.o $T/o3.o; L="$T/t.o $T/PrismaData.o $T/PrismaCompositor.o $T/ShaderGraph.o"; for s in n o; do $X $L $T/$s.o $WORK/small.o -Wl,-z,muldefs -Wl,--start-group $(ls $BUILD/libnemi_{fledge,engine,shader_graph}.a 2>/dev/null) -Wl,--end-group -lm -lpthread -ldl -o $T/$s 2>&1 | grep -E 'undefined|error' | sort -u | head -5; echo "$X $s:"; $T/$s speed; done
