cd @WORK@/pl; S=@REPO@; CC=${CC:-gcc}; CXX=${CXX:-g++}; o=o_$CC; mkdir -p $o
[ -n "$KEEP" ] || python3 ../mini.py || exit 1
python3 ext.py
F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control"; O="-Dnemi=oldn -Iold -I$S -I$S/engine/view/game -I$S/libraries/include -I."; W="-I$S -I$S/libraries/include -I."
[ -n "$KEEPC" ] || $CC -O3 -DNDEBUG -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c ../mini/nemi_fdg.c -o $o/fdg.o &
$CXX $F $O -c o.cpp -o $o/o.o & $CXX $F $O -c old/engine/view/game/GamePlanet.cpp -o $o/op.o & $CXX $F $O -c old/engine/view/game/GamePlanetDetail.cpp -o $o/od.o &
$CXX $F $W -c n.cpp -o $o/n.o & $CXX $F $W -c $S/engine/view/game/GamePlanet.cpp -o $o/np.o & $CXX $F $W -c $S/engine/fledge/ViewPlanet.cpp -o $o/vp.o &
for x in engine/spatial/CubeSphere engine/game/Surface engine/core/Fixed engine/core/FixedMath; do b=$(basename $x); [ -f $o/n_$b.o ] || { $CXX $F $W -c $S/$x.cpp -o $o/n_$b.o & $CXX $F $O -c $S/$x.cpp -o $o/o_$b.o & }; done; wait
$CXX $F -c main.cpp -o $o/main.o
$CXX -static -Wl,--unresolved-symbols=ignore-all $o/*.o ../so/n_Json2.o -lm -lpthread -o t_$CC
