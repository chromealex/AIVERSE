cd @WORK@/sk; S=@REPO@; F="-std=c++20 -O2 -DNDEBUG -w -fno-access-control -I$S -I$S/third_party -I$S/libraries/include"
for x in SpineSkeleton SpineRender; do [ -f zo/$x.o ] || g++ $F -c $S/engine/spine/$x.cpp -o zo/$x.o & done
g++ $F -I. -c main.cpp -o zo/main.o 2>&1 | grep error | head | cut -c1-250 & wait
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all zo/*.o $(ls ../sv/o/n_*.o | grep -v "_run.o\|main.o") try.o ../gx/o_gcc/{fdg,gpu,c_off}.o -lm -lpthread -o t 2>&1 | grep -v warning | head -5 | cut -c1-200
