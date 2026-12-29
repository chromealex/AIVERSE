cd @WORK@/ul; one(){ ./t_old $1 $2 >/tmp/uo$1 2>/tmp/uoe$1 & ./t_new $1 $2 >/tmp/un$1 2>/tmp/une$1; wait; echo "$1: $(grep "^n " /tmp/une$1 | awk '{a+=$2;b+=$3;c+=$4;d+=$5}END{print "panned "a-0" keyboard "b" fields "c" events "d}') $(tail -1 /tmp/une$1) $(cmp /tmp/uo$1 /tmp/un$1 2>&1 | cut -c1-80) err: $(cmp /tmp/uoe$1 /tmp/une$1 2>&1)"; }
for p in $*; do one ${p%-*} ${p#*-} & done; wait
