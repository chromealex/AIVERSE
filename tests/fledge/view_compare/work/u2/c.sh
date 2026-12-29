cd @WORK@/u2; S=@REPO@
g++ $(cat fl) -c main.cpp -o zo/main.o 2>&1 | grep error | head; for x in Renderer Letters Linear Interface; do g++ $(cat fl) -c $S/engine/ui/fledge/$x.cpp -o zo/n_$x.o & done; wait
for x in fledge/Font compute/fledge/DeviceDoor i18n/TextDirection; do b=$(basename $x); [ -f zo/$b.o ] || g++ $(cat fl) -c $S/engine/$x.cpp -o zo/$b.o; done
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all zo/*.o ../sv/o/n_Json.o ../sv/o/n_Fixed.o @BUILD@/libnemi_rmlui.a ../gx/o_gcc/{fdg,gpu,c_off}.o -lm -lpthread -o t 2>&1 | grep -v warning | head -5 | cut -c1-200
