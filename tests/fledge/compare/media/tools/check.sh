cd ${REPO}/engine/fledge; F=${FLEDGE}
for f in "$@"; do $F fmt $f.fdg | grep -v '"ok":true'; $F check $f.fdg | python3 -c "
import json,sys
d=json.loads(sys.stdin.read()); print(d['ok']); [print(e['code'],e['message'],e.get('file',''),e.get('at'),'|',e.get('source','')) for e in d.get('errors',[])]"; done
