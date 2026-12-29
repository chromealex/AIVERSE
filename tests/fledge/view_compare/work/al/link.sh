# exports of view_alone, fast
cd @WORK@/al; S=@REPO@; cp $S/engine/fledge/exports/view_alone.fdg $S/engine/fledge/try_alone.fdg; @FLEDGE@ build --release --lib static $S/engine/fledge/try_alone.fdg -o try.a 2>&1 | cut -c1-300 | grep -v '"ok":true'; rm $S/engine/fledge/try_alone.fdg; ld -r --whole-archive try.a -o try.o
for n in $(nm try.o | awk '$2=="T"&&$3~/^try_alone_/{print $3}'); do echo "$n nemi_fdg_${n#try_alone_}"; done > names; objcopy --redefine-syms=names try.o
g++ -static -Wl,-z,muldefs -Wl,--unresolved-symbols=ignore-all o/*.o $(ls ../sv/o/*.o | grep -v "main.o\|_run.o") try.o ../gx/o_gcc/{fdg,gpu,c_off}.o -lm -lpthread -o t 2>&1 | grep -v warning | grep -o "undefined.*" | sort -u | head -20 | cut -c1-200
