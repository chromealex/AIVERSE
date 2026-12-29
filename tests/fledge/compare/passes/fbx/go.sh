#!/bin/bash
# go.sh TOL SHOW files...
. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
cd "$HERE/fbx"; tol=$1; show=$2; shift 2
timeout 120 ./old "$@" > old.txt; echo "old exit $?"
timeout 300 ./new "$@" > new.txt; echo "new exit $?"
python3 -I cmp.py old.txt new.txt $tol $show
