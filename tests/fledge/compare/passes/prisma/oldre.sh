#!/bin/bash
# after a change of oldp/engine/render/Prisma.cpp: its object, the test and the comparison of N scenes (2nd argument: wide)
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
S=$OLD; T=$WORK/pcalls_oldclang++
clang++ -std=c++20 -O1 -ffp-contract=off -fno-math-errno -w -I$S -I$S/libraries/include -I$S/third_party/lua -I$S/third_party -c $S/engine/render/Prisma.cpp -o $T/Prisma.o
rm -f $T/tr; $HERE/prisma/cmpo.sh $1 $2
