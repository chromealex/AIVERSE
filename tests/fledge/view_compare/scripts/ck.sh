F=@FLEDGE@; $F fmt $1 | grep -v '"ok":true'; $F check $1 2>&1 | python3 -c "
import json,sys
for e in json.load(sys.stdin).get('errors',[])[:30]: print(e['at'],e['message'][:200],'|',e.get('source','')[:120],e.get('more_lines',''))"; $F test $1 2>&1 | cut -c1-700
