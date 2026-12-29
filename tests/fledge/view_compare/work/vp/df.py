import sys
L=open('all.txt').read().split('\n'); h=L[0]
k=[i for i in range(1,len(L)) if L[i]==h][0]; a=L[:k]; b=L[k:]
i=0
while i<min(len(a),len(b)) and a[i]==b[i]: i+=1
print(i,len(a),len(b))
for x in range(max(0,i-4),i+3):
    p,q=a[x].split(),b[x].split()
    if len(p)>30: print(len(p),len(q),[(n,u,v) for n,(u,v) in enumerate(zip(p,q)) if u!=v][:12])
    else: print(a[x],'|',b[x])
