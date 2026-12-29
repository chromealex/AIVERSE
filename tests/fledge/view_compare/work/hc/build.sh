cd @WORK@/hc; S=@REPO@; F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control -I. -I$S -I$S/engine/view/game -I$S/libraries/include -I$S/third_party"; o=o_gcc
g++ $F -Dnemi=oldn -c o.cpp -o $o/o.o & g++ $F -c n.cpp -o $o/n.o & g++ $F -c main.cpp -o $o/main.o & wait
for x in engine/platform/KeyNames engine/render/fledge/Cameras; do b=$(basename $x); [ -f $o/n_$b.o ] || { g++ $F -c $S/$x.cpp -o $o/n_$b.o & g++ $F -Dnemi=oldn -c $S/$x.cpp -o $o/o_$b.o & }; done; wait
cp ../ul/o_gcc/[no]_{Json,Fixed}.o $o/; g++ -static -Wl,--unresolved-symbols=ignore-all $o/*.o ../rs/o_gcc/fdg.o -lm -lpthread -o t_gcc
