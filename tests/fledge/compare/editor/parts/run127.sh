. @WORK@/env.sh; cd @WORK@; $FLEDGE build --release drive127.fdg -o new127 | grep -v true
one(){ python3 gen127.py $1 $2 g$1.txt; ./fz127 g$1.txt a >oa$1 2>ea$1; echo $?; ./new127 g$1.txt b >nb$1 2>eb$1; echo $? $(tail -c 300 eb$1); python3 cmp127.py oa$1 nb$1 $3; [ "$4" ] || rm -rf c127/$1; }
rm -rf c127; for s in $1; do one $s $2 $3 $4 > d$s 2>&1 & done; wait; for s in $1; do cat d$s; done
