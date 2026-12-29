cd @WORK@/fp; S=@REPO@; o=o_gcc; mkdir -p $o
F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control"; I="-I$S -I$S/engine/view/game -I$S/libraries/include -I$S/third_party/box3d/include -I$S/third_party"
g++ $F -Dnemi=oldn -I. $I -c o.cpp -o $o/o.o & g++ $F $I -I. -c n.cpp -o $o/n.o & g++ $F -c main.cpp -o $o/main.o & wait
for x in engine/view/game/GamePlanet engine/view/fledge/ViewPlanet engine/world/fledge/Land; do b=$(basename $x); (g++ $F $I -c $S/$x.cpp -o $o/n_$b.o; g++ $F -Dnemi=oldn $I -c $S/$x.cpp -o $o/o_$b.o) & done; wait
for x in engine/data/Json engine/core/Fixed engine/core/ECS; do b=$(basename $x); cp ../ul/o_gcc/[no]_$b.o $o/ 2>/dev/null; done
g++ -static -Wl,--unresolved-symbols=ignore-all $o/*.o ../rs/o_gcc/fdg.o -lm -lpthread -o t_gcc
