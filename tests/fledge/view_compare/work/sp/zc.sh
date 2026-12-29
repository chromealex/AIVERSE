cd @WORK@/sp; S=@REPO@; F="-std=c++20 -O2 -DNDEBUG -w -fno-access-control -I$S -I$S/third_party -I$S/libraries/include"; mkdir -p zo
for x in SplashData SplashScreen SplashBoot; do [ zo/$x.o -nt $S/engine/splash/$x.cpp ] || g++ $F -c $S/engine/splash/$x.cpp -o zo/$x.o & done
g++ $F -I. -c zmain.cpp -o zo/main.o 2>&1 | grep error | head | cut -c1-250 & wait
for x in $(grep -ln 'ImageSource::' $S/engine/atlas/*.cpp); do b=$(basename $x .cpp); [ -f zo/$b.o ] || g++ $F -c $x -o zo/$b.o; done
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all zo/*.o $(ls ../sv/o/n_*.o | grep -v "_run.o\|main.o") try.o ../gx/o_gcc/{fdg,gpu,c_off}.o -lm -lpthread -o zt 2>&1 | grep -v warning | grep -o "undefined.*" | sort -u | head -20 | cut -c1-200
