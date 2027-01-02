cd ${WORK}/sys; D=$1; shift; Xvfb :$D -screen 0 800x600x24 >/dev/null 2>&1 & X=$!; sleep 1; export DISPLAY=:$D; openbox >/dev/null 2>&1 & M=$!; sleep 1.5
for m in "$@"; do for w in Old New; do env -u CLAUDECODE PACE=1 MODE="$m" timeout 30 ./w$w > p$w.$D 2>&1; done
 if cmp -s pOld.$D pNew.$D; then echo "same $m"; else echo "differs $m"; diff pOld.$D pNew.$D | head -8; fi; done; kill $M $X
