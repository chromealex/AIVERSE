# builds the comparison of effects of things: old header against the new side
cd @WORK@/ents; S=@REPO@; O=../gx/old; cp $S/engine/fx/fledge/EntityEffects.cpp n/engine/fx/fledge/; cp $S/engine/fx/SpectraFxEntityEffects.h n/engine/fx/
F="-std=c++20 -O1 -w"; IO="-Io -I$O -I$S/libraries/include"; IN="-In -I$S -I$S/libraries/include"; mkdir -p x
{ [ "$1" = n ] || echo "g++ $F -DRUN=old_run -Dnemi=oldn $IO -c run.cpp -o x/o_run.o"; echo "g++ $F -DRUN=new_run $IN -c run.cpp -o x/n_run.o"; echo "g++ $F -c main.cpp -o x/main.o"; echo "g++ $F $IN -c n/engine/fx/fledge/EntityEffects.cpp -o x/n_ent.o"; } | xargs -P4 -I{} bash -c '{} 2>&1 | grep -E "error" | head -8 | cut -c1-300'
P=../gx/o_gcc/play; ld -r --force-group-allocation x/o_run.o $P/o_Json.o $P/o_Fixed.o ../gx/fdgold.o -o x/all_old.o && objcopy --keep-global-symbol=$(nm x/o_run.o | grep -o "_Z7old_run.*" | head -1) x/all_old.o
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all x/main.o x/n_*.o $P/n_Json.o $P/n_Fixed.o x/all_old.o ../gx/o_gcc/fdg.o ../gx/o_gcc/gpu.o ../gx/o_gcc/c_off.o -lm -lpthread -o t 2>&1 | grep -v warning | head -5
