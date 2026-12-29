cd @WORK@/fl; S=@REPO@; O="${OPT:--O3}"; CC=${CC:-gcc}; CXX=${CXX:-g++}; mkdir -p o_$CC; o=o_$CC
(cd @REPO@ && FLEDGE=@FLEDGE@ python3 tools/fledge/generate.py nemi_fdg >/tmp/gen.log 2>&1 || { tail -5 /tmp/gen.log; exit 1; }) &
F=@FLEDGE@ python3 ../mini.py || exit 1
wait
$CC $O -DNDEBUG -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c ../mini/nemi_fdg.c -o $o/fdg.o &
[ -f $o/o.o ] && [ $o/o.o -nt side.inc ] || $CXX -std=c++20 $O -DNDEBUG -w -Iold -I$S -I$S/libraries/include -c o.cpp -o $o/o.o &
$CXX -std=c++20 $O -DNDEBUG -w -I$S -I$S/libraries/include -c n.cpp -o $o/n.o &
$CXX -std=c++20 $O -DNDEBUG -w -I$S -I$S/libraries/include -c $S/engine/fx/EffectFlames.cpp -o $o/ef.o &
[ -f $o/ev.o ] && [ $o/ev.o -nt $S/engine/fx/EffectVolumes.cpp ] || $CXX -std=c++20 $O -DNDEBUG -w -I$S -I$S/libraries/include -c $S/engine/fx/EffectVolumes.cpp -o $o/ev.o &
wait
$CXX $O -std=c++20 -w -I$S -I$S/libraries/include -c main.cpp -o $o/main.o
$CXX $LD -Wl,--unresolved-symbols=ignore-all $o/*.o $(ls ../so/n_*.o | grep -vE "Particle|Render") ../so/crc.o -lm -lpthread -o t_$CC 2>&1 | grep multiple
true
