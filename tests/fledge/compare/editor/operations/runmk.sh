# cmp.sh N CALLS SEEDS... : compare old and new, short output
N=$1; C=$2; shift 2; for s in "$@"; do timeout 280 python3 @WORK@/mk$N.py $s $C > @WORK@/r$N.$s 2>&1 & done; wait
cat @WORK@/r$N.? | grep calls | cut -c1-900; grep -h -A2 "^DIFF" @WORK@/r$N.? | cut -c1-420 | head -${L:-18}; echo; grep -h -A2 "^words" @WORK@/r$N.? | cut -c1-300 | head -${L:-18}; grep -h "FILES\|Error" @WORK@/r$N.?
