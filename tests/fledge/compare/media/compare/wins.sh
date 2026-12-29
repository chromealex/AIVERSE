# compares the old and the new window; $1 = window manager or "none"
cd ${WORK}/sys; ok=0; bad=0; n=$1; D=$2
Xvfb :$D -screen 0 800x600x24 >/dev/null 2>&1 & X=$!; sleep 1; export DISPLAY=:$D; [ $n = none ] || { $n >/dev/null 2>&1 & M=$!; sleep 1; }
for m in "" min fixed aspect "min aspect" full max inside; do for e in A=1 NEMI_NO_FOCUS=1 NEMI_BACKGROUND=1 NEMI_TOUCH_EMULATE=1 NEMI_GL=desktop "NEMI_SCREENSHOT=a.ppm NEMI_EXIT_AFTER_FRAMES=9"; do
 for w in Old New; do env -u CLAUDECODE $e MODE="$m" timeout 20 ./w$w > w$w.$n 2>&1; echo "exit $?" >> w$w.$n; done
 if cmp -s wOld.$n wNew.$n; then ok=$((ok+1)); else bad=$((bad+1)); [ $bad -le 4 ] && { echo "== $m $e"; diff wOld.$n wNew.$n | head -12; }; fi
done; done; echo $n same $ok different $bad; kill $M $X
