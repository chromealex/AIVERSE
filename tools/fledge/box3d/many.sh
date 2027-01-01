#!/bin/bash
# many.sh steps seeds scenes...: whole output compared, only faults are printed
. "$(dirname "$0")/common.sh"; S=$1; N=$2; shift 2
one() { [ "$(./scenes_none $1 $2 $3 100000 | tail -n +1)" = "$(./scenes_fdg $1 $2 $3 100000 2>&1)" ] || echo "scene $1 seed $2 differs"; }
export -f one
for s in $@; do for i in $(seq 2 $((N+1))); do echo $s $i $S; done; done | xargs -P4 -L1 bash -c 'one $0 $1 $2'; echo done
