F=@FLEDGE@
cd @REPO@/engine/fledge; $F fmt $1 >/dev/null; $F check $1 2>&1 | python3 -c "
import sys,json,re
t=sys.stdin.read()
print(t[:${2:-2500}])"; 
