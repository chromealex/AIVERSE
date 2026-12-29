import sys,re,collections
S,base=sys.argv[1],int(sys.argv[2]) if len(sys.argv)>2 else 3
def rd(p,b):
    o=[]
    for l in open(p,errors='surrogateescape').read().split('\n'):
        l=l.replace('Unsafe texture journal path','Unsafe publication journal path');l=re.sub(r'"reason":"[^"]*/([^/"]+: )',r'"reason":"\1',l.replace('Unsafe texture journal path','Unsafe publication journal path').replace(b,'@'));l=l.replace('Unsafe material quarantine','Unsafe quarantine directory');l=re.sub(r'(\w+ ! )Cannot write publication journal',r'\1FS',l)
        if re.match(r'\w+ ! (filesystem error|fs: |Cannot (stage|open|sync|close|create|read)|\S+: ?JSON|JSON|Json)',l): l=l.split(' ')[0]+' ! FS'
        if l.startswith('== '):o.append([])
        elif o:o[-1].append(l)
    return o
a,b=rd('o'+S,'/A'+S),rd('n'+S,'/B'+S);d=0;w=collections.Counter();ok=collections.Counter()
for i,x in enumerate(a):
    y=b[i] if i<len(b) else ['none'];cur=''
    for j in range(max(len(x),len(y))):
        p=x[j] if j<len(x) else '<end>';q=y[j] if j<len(y) else '<end>'
        if p[:1]!=' ':cur=p;ok[re.sub(r'[@/:].*','',p)]+=1
        if p!=q:
            if 'dependency changed' in q and any('dependency changed' in z for z in y[:j]): w['again']+=1;break
            d+=1;w[(cur[:50],p[:60],q[:60])]+=1
            if d<=base: print('--',i,j,cur[:120],'\n old',p[:200],'\n new',q[:200])
            break
print('again',w['again'],S,len(a),len(b),'different',d);
if S=='1' : print(ok.most_common(60))
