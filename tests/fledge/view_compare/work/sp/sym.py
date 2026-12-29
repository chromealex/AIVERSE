import sys,subprocess,bisect,collections
s=[l.split() for l in subprocess.run(['nm','-C','--defined-only','samp'],capture_output=True,text=True).stdout.splitlines()]
s=sorted((int(x[0],16),' '.join(x[2:])) for x in s if x[1] in 'tTwWi'); a=[x[0] for x in s]
c=collections.Counter(); ad=collections.Counter()
for l in sys.stdin:
    p=int(l,16); i=bisect.bisect(a,p)-1; c[s[i][1]]+=1; ad[p]+=1
t=sum(c.values()); print(t)
for k,v in c.most_common(int(sys.argv[1])): print('%5.1f%% %s'%(100*v/t,k[:80]))
if len(sys.argv)>2:
    for k,v in ad.most_common(25): print(hex(k),v,s[bisect.bisect(a,k)-1][1])
