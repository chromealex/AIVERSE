cd @WORK@/kb; S=@REPO@; F="-std=c++20 -O3 -DNDEBUG -w -fno-access-control -Ifake -I. -I$S -I$S/third_party"; o=o_gcc
g++ $F -Dnemi=oldn -c o.cpp -o $o/o.o & g++ $F -c n.cpp -o $o/n.o & g++ $F -c main.cpp -o $o/main.o & wait
cp ../ul/o_gcc/[no]_{Json,Fixed}.o $o/; g++ -static -Wl,--unresolved-symbols=ignore-all $o/*.o ../rs/o_gcc/fdg.o -lm -lpthread -o t_gcc
