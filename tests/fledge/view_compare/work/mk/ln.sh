cd @WORK@/mk; S=@REPO@; I="$(cat incn) -I$S"
for f in $*; do eval g++ -std=c++20 -O1 -w $I -c $S/$f.cpp -o l_$(basename $f).o 2>&1 | grep error | head -3 & [ $(jobs -r | wc -l) -ge 3 ] && wait -n; done; wait
