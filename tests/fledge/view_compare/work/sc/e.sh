# exports of one file, fast
S=@REPO@; cp $S/engine/fledge/exports/view_scene.fdg $S/engine/fledge/try_scene.fdg; time @FLEDGE@ build --release --lib static $S/engine/fledge/try_scene.fdg -o try.a 2>&1 | cut -c1-300; rm $S/engine/fledge/try_scene.fdg; ld -r --whole-archive try.a -o try.o
for n in $(nm try.o | awk '$2=="T"&&$3~/^try_scene_/{print $3}'); do echo "$n nemi_fdg_${n#try_scene_}"; done > names; objcopy --redefine-syms=names try.o
