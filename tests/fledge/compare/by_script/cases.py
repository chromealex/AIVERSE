import sys,collections
k=sys.argv[1]
def cases(p):
    o=[]
    for x in open(p).read().split('\n'):
        if x.startswith('new '):o.append([])
        if o:o[-1].append(x)
    return o
A=cases(k+'.old');B=cases(k+'.new');bad=0;first=[];tags=collections.Counter();words=collections.Counter(x.split(' ')[0]+(x.split(' ')[1][:3] if x.startswith('result') else '') for c in A for x in c)
for i,(x,y) in enumerate(zip(A,B)):
    if x!=y:
        bad+=1
        for j in range(max(len(x),len(y))):
            p=x[j] if j<len(x) else '<end>';q=y[j] if j<len(y) else '<end>'
            if p!=q:
                tags[p.split(' ')[0]]+=1
                if len(first)<6:first.append((i,j,p[:300],q[:300]))
                break
print(k,len(A),len(B),'cases, differ',bad,dict(tags),dict(words))
for f in first:print(*f,sep='\n   ')
sys.exit(1 if bad or len(A)!=len(B) or not A else 0)
