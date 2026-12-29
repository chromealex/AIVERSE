cd @WORK@/fo; S=@REPO@; F="-std=c++20 -O2 -DNDEBUG -w -fno-access-control -I$S -I$S/engine/ui -I$S/third_party -I$S/libraries/include -I$S/third_party/rmlui/Include"
[ -f zo/Font.o ] || g++ $F -c $S/engine/fledge/Font.cpp -o zo/Font.o &
for x in $(ls $S/engine/i18n/TextDirection.cpp $S/engine/i18n/fledge/TextDirection.cpp 2>/dev/null); do [ -f zo/Dir.o ] || g++ $F -c $x -o zo/Dir.o & done
g++ $F -I. -c main.cpp -o zo/main.o 2>&1 | grep error | head | cut -c1-250 & wait
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all zo/*.o $(ls ../sv/o/n_Json.o ../sv/o/n_Fixed.o) try.o @BUILD@/libnemi_rmlui.a ../gx/o_gcc/{fdg,gpu,c_off}.o -lm -lpthread -o t 2>&1 | grep -v warning | head -5 | cut -c1-200
