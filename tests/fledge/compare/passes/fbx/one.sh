. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
./old $1 > o1; ./new $1 > n1; python3 -I - $2 <<'P'
import sys,re
a=open('o1').read().split('\n');b=open('n1').read().split('\n');n=int(sys.argv[1])
def r(l): return re.sub(r'-?\d+\.\d+(e-?\d+)?',lambda m:('%.5f'%float(m[0])).rstrip('0').rstrip('.'),l)
a=[r(x) for x in a];b=[r(x) for x in b]
import difflib
for l in list(difflib.unified_diff(a,b,lineterm='',n=2))[:n]: print(l[:200])
P
