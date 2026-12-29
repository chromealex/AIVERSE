cd @REPO@/engine/fledge; F=@FLEDGE@; for f in fx_table fx_world fx_spawn fx_step fx_draw exports/view; do $F check $f.fdg 2>&1 | python3 -c "
import sys,json
d=json.loads(sys.stdin.read().split(chr(10))[0]); print('$f',d['ok'],*[(e.get('file',''),e['at'],e['message'][:140],e['source'][:170]) for e in d.get('errors',[])][:14],sep='\n')"; done
