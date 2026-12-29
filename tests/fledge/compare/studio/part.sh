#!/bin/bash
# part.sh <out dir> <area>...: only the named areas of the engine's Fledge code, for a program linked by hand
root=$NEMI_TREE; out=$1; shift; mkdir -p $out
for a in "" "$@"; do echo $root/engine/fledge/generated/nemi_fdg${a:+_$a}.c; done | xargs -P4 -I{} bash -c 'cc -std=gnu11 -O1 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -ffunction-sections -fdata-sections -w -I'$root' -c {} -o '$out'/$(basename {} .c).o'
