cd @WORK@/vd; S=@REPO@; CC=${CC:-gcc}; CXX=${CXX:-g++}; o=o_$CC; mkdir -p $o
[ -n "$KEEP" ] || python3 ../mini.py || exit 1
F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control"; I="-I$S -I$S/engine/view/game -I$S/libraries/include -I$S/third_party/box3d/include -I$S/third_party"; O="-Dnemi=oldn -I. $I"; W="$I -I."
[ -n "$KEEPC" ] || $CC -O3 -DNDEBUG -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c ../mini/nemi_fdg.c -o $o/fdg.o &
[ -n "$KEEPO" ] || for x in o ow op; do $CXX $F $O -c $x.cpp -o $o/$x.o & done; $CXX $F $W -c n.cpp -o $o/n.o &
for x in engine/view/fledge/TerrainLook engine/view/fledge/PlanetFile engine/view/fledge/WaterFile engine/view/fledge/MarkLook engine/view/game/GameWater engine/view/game/GamePlanet; do $CXX $F $W -c $S/$x.cpp -o $o/w_$(basename $x).o & done; wait
for x in engine/data/Json engine/game/MapGrid engine/core/Fixed; do b=$(basename $x); [ -f $o/n_$b.o ] || { $CXX $F $W -c $S/$x.cpp -o $o/n_$b.o & $CXX $F $O -c $S/$x.cpp -o $o/o_$b.o & }; done; $CXX $F -c main.cpp -o $o/main.o; wait
$CXX -static -Wl,--unresolved-symbols=ignore-all $o/*.o -lm -lpthread -o t_$CC
