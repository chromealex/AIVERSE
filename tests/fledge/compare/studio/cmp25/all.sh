cd $NEMI_COMPARE/cmp25; bash fb.sh & bash cc1.sh cmp cmp.o & wait; bash link.sh
for s in 1 2 3 4; do timeout 100 ./cmp $1 $s > out$s.txt & done; wait; grep -ah "differ" out*.txt | head -12; tail -n 22 out1.txt | cut -c1-900
