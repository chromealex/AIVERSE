import os,subprocess,collections,sys,bisect
BIN=os.environ.get('BIN','simp')
s=[l.split() for l in open('prof.txt')]; s=[(int(a,16),int(c)) for a,c in s]
sy=[]
for l in subprocess.run(['nm','-n',BIN],capture_output=True,text=True).stdout.splitlines():
    p=l.split()
    if len(p)==3 and p[1] in 'tTwW': sy.append((int(p[0],16),p[2]))
k=[a for a,_ in sy]; tot=sum(c for _,c in s); d=collections.Counter()
for a,c in s:
    i=bisect.bisect(k,a)-1; d[sy[i][1] if i>=0 and a<k[-1]+9999 else 'lib']+=c
for n,c in d.most_common(12): print(f'{c/tot:6.1%}',n[:80])
f=sys.argv[1] if len(sys.argv)>1 else None
if f:
    st=dict((n,a) for a,n in sy)[f]; en=k[bisect.bisect(k,st)]
    h=dict(s)
    for l in subprocess.run(['objdump','-d','--no-show-raw-insn',f'--start-address={st}',f'--stop-address={en}',BIN],capture_output=True,text=True).stdout.splitlines():
        try: a=int(l.split(':')[0],16)
        except: continue
        if h.get(a,0)>tot*0.004: print(f'{h[a]/tot:6.1%}',l[:90])
