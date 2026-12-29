cd @WORK@/ck; S=@REPO@; CC=${CC:-gcc}; CXX=${CXX:-g++}; o=o_$CC; mkdir -p $o
[ -n "$KEEP" ] || python3 ../mini.py || exit 1
F="-std=c++20 -O3 -DNDEBUG -w"
$CC -O3 -DNDEBUG -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c ../mini/nemi_fdg.c -o $o/fdg.o &
$CXX $F -Iold -I$S -I$S/libraries/include -c o.cpp -o $o/o.o & $CXX $F -I$S -I$S/libraries/include -c n.cpp -o $o/n.o &
$CXX $F -I$S -I$S/libraries/include -c $S/engine/fledge/CheckpointFiles.cpp -o $o/vf.o & wait
$CXX $F -c main.cpp -o $o/main.o & $CXX $F -c crc.cpp -o $o/crc.o & wait
$CXX -static -Wl,--unresolved-symbols=ignore-all $o/*.o ../so/n_Json.o ../so/n_Fixed.o -lm -lpthread -o t_$CC
