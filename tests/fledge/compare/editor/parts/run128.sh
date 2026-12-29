. @WORK@/env.sh; cd @WORK@; $FLEDGE build --release drive128.fdg -o new128 | grep -v true
one(){ rm -rf c124/$1 c124/$1_c; python3 gen124.py $1 $2 c$1.txt; python3 gen128.py $1; cp -r c124/$1 c124/$1_c; ./fz128 c$1.txt >O$1 2>e$1; echo $?; [ "$K" ] && cp -r c124/$1 c124/$1_o; rm -rf c124/$1; mv c124/$1_c c124/$1; ./new128 c$1.txt >N$1 2>f$1; echo $? $(tail -c 300 f$1); python3 cmp128.py O$1 N$1 $3; [ "$K" ] || rm -rf c124/$1; }
for s in $1; do one $s $2 $3 > d$s 2>&1 & done; wait; for s in $1; do cat d$s; done
