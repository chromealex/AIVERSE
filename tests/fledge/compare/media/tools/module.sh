cd ${REPO}/engine/fledge; for f in "$@"; do timeout 100 ${FLEDGE} test $f.fdg 2>&1 | python3 -c "
import sys,json
for l in sys.stdin:
  if l[0]=='{':
    d=json.loads(l); d.pop('warnings',0); l=str(d)
  print(l.rstrip()[:900])"; done
