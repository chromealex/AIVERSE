cd @WORK@/sh; S=@REPO@; CC=${CC:-gcc}; CXX=${CXX:-g++}; o=o_$CC; mkdir -p $o
[ -n "$KEEP" ] || python3 ../mini.py || exit 1
F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control"; I="-I$S -I$S/engine/view/game -I$S/libraries/include"; O="-Dnemi=oldn -I. $I"; W="$I -I."
[ -n "$KEEPC" ] || $CC -O3 -DNDEBUG -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c ../mini/nemi_fdg.c -o $o/fdg.o &
$CXX $F $O -c o.cpp -o $o/o.o & $CXX $F $W -c n.cpp -o $o/n.o & $CXX $F $W -c $S/engine/fledge/ViewShores.cpp -o $o/vs.o &
for x in engine/roads/RoadKit engine/fledge/RoadPaint engine/data/Json; do b=$(basename $x); [ -f $o/n_$b.o ] || { $CXX $F $W -c $S/$x.cpp -o $o/n_$b.o & $CXX $F $O -c $S/$x.cpp -o $o/o_$b.o & }; done; wait
$CXX $F -c main.cpp -o $o/main.o
$CXX -static -Wl,--unresolved-symbols=ignore-all $o/*.o -lm -lpthread -o t_$CC
