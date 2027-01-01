cd ${WORK}/sys; ok=0; bad=0
for F in none odd busy nofmt fmtfail switch nostride,full noparm half onebuf noquery noon intr; do for m in "1280 720 30" "300 200 0" "1920 1080 60" "640 480 10"; do for d in "" /dev/video1 /dev/video0 /dev/none; do
 [ -n "$d" ] && [ "$m" != "1280 720 30" ] && continue
 for w in Old New; do FAKE=$F LD_PRELOAD=./shim.so timeout 20 ./cam$w $m $d > o$w 2> e$w; echo "exit $?" >> o$w; done
 if cmp -s oOld oNew && cmp -s eOld eNew; then ok=$((ok+1)); else bad=$((bad+1)); echo "== $F $m $d"; diff oOld oNew | head -5; diff eOld eNew | head -5; fi
done; done; done; echo same $ok different $bad
