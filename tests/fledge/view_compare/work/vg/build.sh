cd @WORK@/vg; S=@REPO@; CC=${CC:-gcc}; CXX=${CXX:-g++}; o=o_$CC; mkdir -p $o
[ -n "$KEEP" ] || python3 ../mini.py || exit 1
python3 ext.py
F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control"
$CC -O3 -DNDEBUG -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c ../mini/nemi_fdg.c -o $o/fdg.o &
$CXX $F -Dnemi=oldn -Iold -I$S -I$S/engine/view/game -I$S/libraries/include -I. -c o.cpp -o $o/o.o & $CXX $F -Dnemi=oldn -Iold -I$S -I$S/engine/view/game -I$S/libraries/include -c old/engine/view/game/GameTerrainDetail.cpp -o $o/od.o &
$CXX $F -I$S -I$S/libraries/include -I. -c n.cpp -o $o/n.o & $CXX $F -I$S -c $S/engine/view/game/GameTerrainDetail.cpp -o $o/nd.o & $CXX $F -I$S -c $S/engine/fledge/ViewGround.cpp -o $o/vg.o & wait
$CXX $F -c main.cpp -o $o/main.o
$CXX -static -Wl,--unresolved-symbols=ignore-all $o/*.o ../so/n_Json2.o ../so/n_Fixed.o -lm -lpthread -o t_$CC
