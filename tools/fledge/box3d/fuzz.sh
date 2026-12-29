#!/bin/bash
# fuzz.sh [count] [kinds...]: every kind of fuzz, C against Fledge
. "$(dirname "$0")/common.sh"; N=${1:-2000}; shift; K=${@:-$(seq 0 23)}
one() { ./fuzz_none $1 0 $2 0 > t/fn_$1; timeout 60 ./fuzz_fdg $1 0 $2 0 > t/ff_$1 2>t/fe_$1
d=$(diff t/fn_$1 t/ff_$1 | grep -c '^<'); echo "$1 differ $d first $(diff t/fn_$1 t/ff_$1 | grep -m1 '^<' | cut -d' ' -f2) $(head -c 200 t/fe_$1)"; }
export -f one; echo $K | tr ' ' '\n' | xargs -P4 -I{} bash -c "one {} $N" | sort -n
