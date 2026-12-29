import sys,re,collections
def rd(p):
    o={};k=None
    for l in open(p,encoding='utf8',errors='surrogateescape').read().split('\n'):
        l=re.sub(r'@WORK@/c124/\d+_?c?','R',l); l=re.sub(r' {2,}',' ',l)
        if l.startswith('== '):k=l;o[k]=[]
        elif k:o[k].append(l)
    return o
a,b=rd(sys.argv[1]),rd(sys.argv[2]);d=0;why=collections.Counter();n=int(sys.argv[3])
for k in a:
    A,B=a[k],b.get(k,[])
    if A==B: continue
    if A and B and A[0][:1]=='!' and B[0][:1]=='!': why['text of an error at open']+=1;continue
    d+=1
    i=next((i for i,(x,y) in enumerate(zip(A,B+['<end>']*999)) if x!=y),0);x,y=A[i],(B+['<end>']*999)[i]
    why[(re.sub(r'\d+|[0-9a-f]{10,}','_',x)[:50],re.sub(r'\d+|[0-9a-f]{10,}','_',y)[:50])]+=1
    if d<=n:
        j=next((j for j,(p,q) in enumerate(zip(x,y)) if p!=q),0)
        w=[l for l in A[:i] if re.match(r'(save|load|edit|touch|mark|rmside|reset) ',l)][-3:]
        print(k,i,w,'\n old',x[max(0,j-60):j+140],'\n new',y[max(0,j-60):j+140])
print(why.most_common(8));print('cases',len(a),'different',d)
