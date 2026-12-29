#!/bin/bash
# one.sh scene seed steps show mode: runs both, prints the first differences
. "$(dirname "$0")/common.sh"; ./scenes_none $@ > t/n_$1; ./scenes_fdg $@ > t/f_$1 2>t/e_$1
python3 - $1 <<'P'
import sys
s=sys.argv[1]
n=open('t/n_'+s).read().split('\n'); f=open('t/f_'+s).read().split('\n')
def v(l):
    try: return [float(x) if '.' in x or 'e' in x or 'E' in x else x for x in l.split()]
    except ValueError: return l.split()
def eq(a,b):
    a=a.split(); b=b.split()
    if len(a)!=len(b): return False
    for x,y in zip(a,b):
        if x!=y:
            try:
                if len(x)>19 and '.' not in x and '.' not in y and 'e' not in x+y: return False
                if float(x)!=float(y): return False
            except ValueError: return False
    return True
bad=[i for i in range(len(n)) if i>=len(f) or not eq(n[i],f[i])]
print('scene',s,'lines',len(n),'first difference',n[bad[0]] if bad else 'none')
for i in bad[:6]: print('  c',n[i]); print('  f',f[i] if i<len(f) else '-')
print(open('t/e_'+s).read()[:400],end='')
P
