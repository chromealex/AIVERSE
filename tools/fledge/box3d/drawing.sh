#!/bin/bash
# drawing.sh scene seed step: the first differences of the drawing of one step
. "$(dirname "$0")/common.sh"; for w in none fdg; do ./scenes_$w $1 $2 $3 $3 7 > t/d_$w 2>&1; done
python3 - <<'P'
import struct
f32=lambda x:struct.pack('f',float(x))
n=open('t/d_none',errors='replace').read().split('\n'); f=open('t/d_fdg').read().split('\n')
n=n[n.index(' drawing'):n.index(' events')]; f=f[f.index(' drawing'):f.index(' events')]
c=0; print(len(n),len(f))
for i,(a,b) in enumerate(zip(n,f)):
    try: same=a==b or float(a)==float(b) or f32(a)==f32(b)
    except (ValueError,OverflowError): same=False
    if not same:
        print(i,'|',n[max(0,i-3):i],'|',a,'|',b); c+=1
        if c>3: break
P
