#!/bin/bash
# trace.sh scene seed step: every value of one step in both programs, the first differences
. "$(dirname "$0")/common.sh"; for w in none fdg; do ./scenes_$w $1 $2 $3 $3 2 > t/t_$w 2>&1 & done; wait
python3 - <<'P'
import struct
f32=lambda x:struct.pack('f',float(x))
cut=lambda p:[l for l in open(p).read().split('\n' )]; n=cut('t/t_none'); f=cut('t/t_fdg'); c=0; n=n[n.index(' events'):]; f=f[f.index(' events'):]
for i,(a,b) in enumerate(zip(n,f)):
    try: same=a==b or float(a)==float(b) or f32(a)==f32(b)
    except (ValueError,OverflowError): same=False
    if not same:
        c+=1
        if c==1:
            j=i
            while n[j][:1]!=' ' or n[j][:3]=='   ': j-=1
            print('section',n[j],'value',i-j)
        print(i,'|',a,'|',b)
        if c>5: break
P
