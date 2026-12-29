cd $NEMI_COMPARE/cmp; s=$1; m=$2
./old.exe $s $((s+300)) $m > o.$s$m 2>o.$s$m.err; a=$?; ./new.exe $s $((s+300)) $m > n.$s$m 2>n.$s$m.err; b=$?
if cmp -s o.$s$m n.$s$m && [ $a = $b ]; then echo same; rm -f o.$s$m n.$s$m o.$s$m.err n.$s$m.err; else echo "DIFF $s $m $a $b"; fi
