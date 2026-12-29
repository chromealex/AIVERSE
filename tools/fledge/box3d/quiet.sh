#!/bin/bash
# quiet.sh steps "seeds" scenes..: records and plays without callbacks; whatever is said is a fault
. "$(dirname "$0")/common.sh"; st=$1; sd=$2; shift 2
for i in "$@"; do for s in $sd; do echo $i $s; done; done | xargs -P4 -L1 bash -c 'x=$(timeout 60 ./scenes_fdg $0 $1 '$st' 100000 6 2>&1 | grep -v "^[0-9]\|^start" | head -3 | cut -c1-200); [ -z "$x" ] && echo ok || echo "scene $0 seed $1: $x"' | sort | uniq -c
