cd @WORK@/pf; S=@REPO@; F="-std=c++20 -O3 -DNDEBUG -w -I. -I$S -I$S/third_party"; g++ $F -c main.cpp -o o_gcc/main.o & g++ $F -c $S/engine/view/fledge/PaintField.cpp -o o_gcc/w.o & wait
g++ -static -Wl,--unresolved-symbols=ignore-all o_gcc/*.o ../rs/o_gcc/fdg.o -lm -lpthread -o t_gcc
