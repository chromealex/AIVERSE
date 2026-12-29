cd @WORK@/ov; S=@REPO@; CC=${CC:-gcc}; CXX=${CXX:-g++}; o=o_$CC; mkdir -p $o
[ -n "$KEEP" ] || python3 ../mini.py || exit 1
F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control"; I="-I$S -I$S/engine/view/game -I$S/libraries/include -I$S/third_party/box3d/include -I$S/third_party"
[ -n "$KEEPC" ] || $CC -O3 -DNDEBUG -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c ../mini/nemi_fdg.c -o $o/fdg.o &
[ -n "$KEEPO" ] || $CXX $F -Dnemi=oldn -I. -Iold $I -c o.cpp -o $o/o.o & $CXX $F $I -I. -c n.cpp -o $o/n.o & $CXX $F $I -I. -c $S/engine/view/fledge/OverlayFile.cpp -o $o/w.o &
$CXX $F -c main.cpp -o $o/main.o & wait
for x in engine/data/Json engine/core/Fixed engine/core/ECS; do b=$(basename $x); [ -f $S/$x.cpp ] && { [ -f $o/n_$b.o ] || { $CXX $F $I -c $S/$x.cpp -o $o/n_$b.o & $CXX $F -Dnemi=oldn $I -c $S/$x.cpp -o $o/o_$b.o & }; }; done; wait
$CXX -static -Wl,--unresolved-symbols=ignore-all $o/*.o -lm -lpthread -o t_$CC
