import subprocess,bisect,collections
s=[l.split() for l in subprocess.run(['nm','-C','--defined-only','real_p'],capture_output=True,text=True).stdout.splitlines()]
s=sorted((int(x[0],16),' '.join(x[2:])) for x in s if x[1] in 'tTwWi'); a=[x[0] for x in s]
c=collections.Counter()
for l in open('prof.txt'):
    p,n=l.split(); c[s[bisect.bisect(a,int(p,16))-1][1]]+=int(n)
t=sum(c.values()); print(t)
for k,v in c.most_common(26): print('%5.1f%% %s'%(100*v/t,k[:90]))
