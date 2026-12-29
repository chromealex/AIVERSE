cd @WORK@/al; S=@REPO@; F="-std=c++20 -O2 -DNDEBUG -w -fno-access-control"; N="-I$S -I$S/third_party -I$S/libraries/include"
e(){ grep error | head -8 | cut -c1-250; }
g++ $F -DOLD -Dnemi=oldn -Iold $N -DRUN=oldS -DCLOCK=oldT -c run.cpp -o o/o_run.o 2>&1 | e & g++ $F $N -DRUN=newS -DCLOCK=newT -c run.cpp -o o/n_run.o 2>&1 | e & for x in ProgramAlone KeptFiles; do g++ $F $N -c $S/engine/fx/fledge/$x.cpp -o o/n_$x.o 2>&1 | e & done; wait; g++ -std=c++17 -O2 -c main.cpp -o o/main.o
