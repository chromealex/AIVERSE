#!/bin/bash
# one.sh FILES: new objects of these files, then cmpo.sh $N
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
S=$REPO; T=$WORK/pcalls_newclang++
for f in "$@"; do b=$(basename $f .cpp); [ $b = Prisma ] && o=$T/Prisma.o || o=$T/$b.x.o; clang++ -std=c++20 -O1 -ffp-contract=off -fno-math-errno -w -I$S -I$S/libraries/include -I$S/third_party/lua -I$S/third_party -c $S/engine/render/$f -o $o & done; wait
rm -f $T/tr; $HERE/prisma/cmpo.sh ${N:-1}
