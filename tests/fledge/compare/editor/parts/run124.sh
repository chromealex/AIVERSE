. @WORK@/env.sh; cd @WORK@; $FLEDGE build --release drive.fdg -o new124 | grep -v true
one(){ python3 gen124.py $1 $2 c$1.txt; ./fz124 c$1.txt >o$1 2>e$1; a=$?; ./new124 c$1.txt >n$1 2>f$1; { echo "seed $1 $a $? $(tail -c 200 f$1)"; python3 cmp124.py o$1 n$1 ${3:-3}; } > d$1; cat d$1; rm -rf c124/$1; }
for s in $1; do one $s $2 $3 & done; wait
