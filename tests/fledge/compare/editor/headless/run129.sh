cd @WORK@
one(){ python3 gen129.py $1 $2 g$1.txt; HOME=@WORK@/home timeout 100 ./fz129 g$1.txt a @OLD@ $4 >oa$1 2>ea$1; echo old $? $(tail -c 200 ea$1); HOME=@WORK@/home timeout 100 ./new129 g$1.txt b @OLD@ $4 >nb$1 2>eb$1; echo new $? $(tail -c 300 eb$1); python3 cmp129.py oa$1 nb$1 $3; }
rm -rf c129; mkdir -p home; for s in $1; do one $s $2 $3 $4 > d$s 2>&1 & done; wait; for s in $1; do cat d$s; done
