#!/bin/bash
# many.sh TOL SEED COUNT WRONG [kind]: four batches at once
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
cd "$HERE/fbx";
for j in 0 1 2 3; do ( d=$WORK/m$j; rm -rf $d; mkdir -p $d; ./make $d $3 $(($2+j)) $4 $5; ls $d/* > $d.list
 timeout 100 ./old $(cat $d.list) > $d.old; o=$?; timeout 170 ./new $(cat $d.list) > $d.new; n=$?
 echo "batch $j exits $o $n"; python3 -I cmp.py $d.old $d.new $1 ${6:-3} ) > $WORK/m$j.log 2>&1 & done; wait; cat $WORK/m?.log; cat $WORK/m?.old | grep -a "^error" | sed 's/mesh.*:/mesh:/' | sort | uniq -c | sort -rn | head -${7:-0}
