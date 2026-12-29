cd @WORK@/ur; S=@REPO@; mkdir -p ov/engine/fledge/generated; cp ../few/nemi_fdg*.h ov/engine/fledge/generated/
F="-include ov/engine/fledge/generated/nemi_fdg.h $(cat fl)"; [ -n "$1" ] || set -- main oldfit Tree Interface gpu
for x in $*; do case $x in main|oldfit|fw) g++ $F -c $x.cpp -o $x.o & ;; gpu) gcc -O2 -w -c $S/engine/fledge/gpu.c -o gpu.o & ;; *) g++ $F -c $S/engine/ui/fledge/$x.cpp -o $x.o & ;; esac; done 2>&1 | grep -E "error" | head -20 | cut -c1-220; wait
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all *.o ../sv/o/n_Json.o ../sv/o/n_Fixed.o @BUILD@/libnemi_rmlui.a ../few/fdg.o ../gx/o_gcc/c_off.o -lm -lpthread -o t 2>&1 | grep -v warning | head -5 | cut -c1-200
