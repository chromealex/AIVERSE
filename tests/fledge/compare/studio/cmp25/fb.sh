cd $NEMI_TREE/engine/fledge && fledge build --release --lib static scene_try.fdg -o $NEMI_COMPARE/cmp25/libtry.a 2>&1 | python3 -c "
import sys,json
t=sys.stdin.read()
d=json.loads(t)
print('built',d['ok'])
if not d['ok'] and not d.get('errors'): print(t[:1500])
for e in d.get('errors',[])[:25]: print(e.get('file'),e.get('at'),e['message'][:220],'|',e.get('source','')[:140])"
