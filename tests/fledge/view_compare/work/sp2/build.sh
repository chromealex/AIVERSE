cd @WORK@/sp2; S=@REPO@; F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control -I$S -I$S/engine/view/game -I$S/libraries/include -I$S/third_party -I$S/third_party/stb"; o=o_gcc
g++ ${F//$S/old} -Dnemi=oldn -c o.cpp -o $o/o.o 2>$o/o.log & g++ $F -c n.cpp -o $o/n.o 2>$o/n.log & g++ $F -c main.cpp -o $o/main.o & wait
for x in engine/render/SpriteBatch; do b=$(basename $x); [ -f $o/n_$b.o ] || { g++ $F -c $S/$x.cpp -o $o/n_$b.o & g++ $F -Dnemi=oldn -c $S/$x.cpp -o $o/o_$b.o & }; done; wait
cp ../ul/o_gcc/[no]_{Json,Fixed}.o $o/; grep -h error $o/*.log | head -${N:-12} | cut -c1-260
g++ -static -Wl,--unresolved-symbols=ignore-all $o/*.o ../rs/o_gcc/fdg.o -lm -lpthread -o t_gcc 2>&1 | head -5
