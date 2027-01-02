cd @WORK@
one(){ python3 gt.py $1 $2 g$1; python3 mkl.py g$1 A$1; python3 mkl.py g$1 B$1; ./oldt g$1 A$1 >o$1 2>eo$1; echo old $?; ./newt g$1 B$1 >n$1 2>en$1; echo new $? $(tail -c 300 en$1); python3 cmpp.py $1 3; rm -rf A$1 B$1; }
for s in $1; do one $s $2 >d$s 2>&1 & done; wait; for s in $1; do cat d$s; done
