cd @WORK@/gm; S=@REPO@; CC=${CC:-gcc}; CXX=${CXX:-g++}; o=o_$CC; mkdir -p $o
[ -n "$KEEP" ] || python3 ../mini.py || exit 1
python3 ext.py
F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control"; O="-Dnemi=oldn -I$S -I$S/engine/view/game -I$S/libraries/include -I."; W="-I$S -I$S/engine/view/game -I$S/libraries/include -I."
[ -n "$KEEPC" ] || $CC -O3 -DNDEBUG -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c ../mini/nemi_fdg.c -o $o/fdg.o &
$CXX $F $O -c o.cpp -o $o/o.o & $CXX $F $W -c n.cpp -o $o/n.o & $CXX $F $W -c $S/engine/fledge/ViewMarks.cpp -o $o/vm.o & 
for x in engine/view/game/GamePlanet engine/fledge/ViewPlanet engine/render/MeshBuilder engine/spatial/CubeSphere engine/game/Surface engine/core/Fixed engine/core/FixedMath; do b=$(basename $x); [ -f $S/$x.cpp ] || { echo no $x; continue; }; [ -f $o/n_$b.o ] || { $CXX $F $W -c $S/$x.cpp -o $o/n_$b.o & $CXX $F $O -c $S/$x.cpp -o $o/o_$b.o & }; done; wait
$CXX $F -c main.cpp -o $o/main.o
$CXX -static -Wl,--unresolved-symbols=ignore-all $o/*.o ../so/n_Json2.o -lm -lpthread -o t_$CC
