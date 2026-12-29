#!/bin/bash
# seeds.sh steps mode "seeds" scenes...: many runs, prints only the ones that differ
. "$(dirname "$0")/common.sh"; st=$1; m=$2; sd=$3; shift 3; [ -z "$P" ] && P=none
one() { set +m; x=t/s_$1_$2; timeout 10 ./scenes_$P $1 $2 $3 100000 $4 2>&1 | sed "/^Box3D: unstable/,\$d" > $x.n; timeout 10 ./scenes_fdg $1 $2 $3 100000 $4 > $x.g 2>&1; n=$(wc -l < $x.n); [ $n = $(($3+1)) ] && cp $x.g $x.f || head -$n $x.g > $x.f; grep -h runtime_error $x.g >> $x.f
 if cmp -s $x.n $x.f; then echo ok; else echo "scene $1 seed $2: $(diff $x.n $x.f | sed -n 2p | cut -c1-60) | $(tail -1 $x.f | cut -c1-200)"; fi; rm -f $x.n $x.f $x.g; }
export -f one; export P
for i in "$@"; do for s in $sd; do echo $i $s; done; done | xargs -P4 -L1 bash -c 'one $0 $1 '"$st $m" | sort | uniq -c
