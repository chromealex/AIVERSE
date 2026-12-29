. @WORK@/env.sh; cd @WORK@; $FLEDGE build --release drive126.fdg -o new126 | grep -v true
one(){ python3 gen124.py $1 $2 c$1.txt; cp -r c124/$1 c124/$1_c; ./fz125 c$1.txt >o$1 2>e$1; python3 dmg.py $1 $3; wc -l <r$1.txt; ./fz126 r$1.txt >O$1 2>e$1; echo $?; ./new126 r$1.txt >N$1 2>f$1; echo $?; python3 cmp126.py O$1 N$1; rm -rf c124/$1 c124/$1_c; }
for s in $1; do one $s $2 $3 > d$s 2>&1 & done; wait; for s in $1; do cat d$s; done
