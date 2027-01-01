# old and new window under Wine: wine.sh DISPLAY MODE...
cd ${WORK}/sys/w; D=$1; shift; Xvfb :$D -screen 0 1024x768x24 +extension GLX >/dev/null 2>&1 & X=$!; sleep 1
P=${WORK}/wh$D; [ -d $P ] || cp -a ${WORK}/wh $P
run() { env -i HOME=$P PATH=/usr/bin:/bin WINEDEBUG=-all DISPLAY=:$D NEMI_AGENT= "$@"; }
for m in "$@"; do e=$(echo "$m" | cut -s -d: -f2); o=${m%%:*}; for w in old new; do run MODE="$o" ${e:-A=1} timeout 60 wine $w.exe > $w.$D 2>&1; echo "exit $?" >> $w.$D; done
 sed -i "/^  e2 .* d0,0 /{/x50 y-6/!d}" old.$D new.$D
 if cmp -s old.$D new.$D; then echo "same $m ($(wc -l < new.$D))"; else echo "differs $m"; diff old.$D new.$D | head -${N:-10}; fi; done
env -i HOME=$P PATH=/usr/bin:/bin wineserver -k; kill $X
