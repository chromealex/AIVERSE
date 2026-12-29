#!/bin/bash
# fdgobj.sh <out.o> <area to optimise>...: the engine's Fledge code, each file kept by its content and level
root=$NEMI_TREE; keep=$NEMI_COMPARE/objs; mkdir -p $keep; out=$1; shift; export root keep fast=" base $* "
one(){ f=$1; b=$(basename $f .c); a=${b#nemi_fdg_}; O=-O0; [[ "$fast" == *" $a "* || $b == nemi_fdg ]] && O=-O2
 h=$(cat $f $root/engine/fledge/generated/nemi_fdg.h $root/engine/fledge/generated/nemi_fdg_start.h | sha1sum | cut -c1-16); o=$keep/$b$O.o
 [ "$(cat $o.sum 2>/dev/null)" == $h ] || { cc -std=gnu11 $O -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -ffunction-sections -fdata-sections -w -I$root -c $f -o $o && echo $h > $o.sum; }; echo $o; }
export -f one
ls -S $root/engine/fledge/generated/nemi_fdg*.c | xargs -P4 -I{} bash -c 'one {}' > $keep/list.$$; cc -r -o $out $(cat $keep/list.$$); rm $keep/list.$$
