import re,sys,collections
why=[]
def rd(p):
    o={};k=None
    for l in open(p,encoding='utf8',errors='surrogateescape').read().split('\n'):
        if l.startswith('== '):k=l;o[k]=[]
        elif k:l=re.sub(r'(Project document changed or duplicated: |changed ).*','CHANGED',l);o[k].append(l.replace('b/','a/'))
    return o
a,b=rd(sys.argv[1]),rd(sys.argv[2]);d=0;steps=0
for k in a:
    steps+=len(a[k])//3
    if a[k]!=b.get(k):
        d+=1;q=next(((x,y) for x,y in zip(a[k],b.get(k,[])+['<end>']*9999) if x!=y),('',''));why.append((re.sub(r"'[^']*'|\d+",'_',q[0])[:60],q[1][:12]))
        if d<=int(sys.argv[3]):
            i=next((i for i,(x,y) in enumerate(zip(a[k],b.get(k,[])+['<end>']*9999)) if x!=y),0);x,y=a[k][i],(b.get(k,[])+['<end>']*9999)[i]
            j=next((j for j,(p,q) in enumerate(zip(x,y)) if p!=q),0);print(k,i,a[k][i-(1 if i%3!=1 else 0)][:60],'\n  old',x[max(0,j-70):j+130],'\n  new',y[max(0,j-70):j+130])
print(collections.Counter(why).most_common(12));print('cases',len(a),'steps',steps,'different',d)
