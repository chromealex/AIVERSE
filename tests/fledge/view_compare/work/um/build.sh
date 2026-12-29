cd @WORK@/um; S=@REPO@; CC=${CC:-gcc}; CXX=${CXX:-g++}; o=o_$CC; mkdir -p $o
[ -n "$KEEP" ] || python3 ../mini.py || exit 1
F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control"; T="-I$S/libraries/include -I$S/third_party/box3d/include -I$S/third_party"
[ -n "$KEEPC" ] || $CC -O3 -DNDEBUG -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c ../mini/nemi_fdg.c -o $o/fdg.o &
[ -n "$KEEPO" ] || { $CXX $F -Dnemi=oldn -I. -Ioldroot -Ioldroot/engine/view/game -I$S $T -c o.cpp -o $o/o.o & $CXX $F -Dnemi=oldn -Ioldroot -I$S $T -c oldroot/engine/render/Animation.cpp -o $o/oa.o & }
$CXX $F -I$S -I$S/engine/view/game $T -I. -c n.cpp -o $o/n.o & $CXX $F -I$S -I$S/engine/view/game $T -c $S/engine/view/fledge/UnitMotion.cpp -o $o/w.o & $CXX $F -I$S $T -c $S/engine/render/Animation.cpp -o $o/na.o &
$CXX $F -c main.cpp -o $o/main.o & wait
$CXX -static -Wl,--unresolved-symbols=ignore-all $o/*.o -lm -lpthread -o t_$CC
