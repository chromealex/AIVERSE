import json,random,sys,hashlib
s,per=int(sys.argv[1]),int(sys.argv[2]);R=random.Random(s)
junk=lambda:R.choice([None,True,"x",5,-3,1.25,[],{},"",4294967296,2139095040,2143289344,"zz","00","0011","../a","a/../b","a//b","/a","a/","c:x","a\\b","maps/x.r16",-1,200,1e3])
def walk(x,acc):
    if isinstance(x,dict):
        for k in x: acc.append((x,k)); walk(x[k],acc)
    elif isinstance(x,list):
        for i in range(min(len(x),12)): acc.append((x,i)); walk(x[i],acc)
    return acc
D=lambda j:json.dumps(j,separators=(',',':'),ensure_ascii=False)
def damage(j,n=1):
    for _ in range(n):
        a=walk(j,[])
        if not a:return
        if R.random()<.5: a=[x for x in a if not isinstance(x[1],int)] or a
        o,k=R.choice(a)
        if R.random()<.25:
            if isinstance(o,dict): o.pop(k,None)
            else: o.pop(k)
        elif isinstance(o[k],str) and len(o[k])>8 and R.random()<.6:
            t=o[k];p=R.randrange(len(t));o[k]=R.choice([t[:p],t[:p]+R.choice('gF0-')+t[p+1:],t+t[:4],t[:-4]])
        elif isinstance(o,list) and R.random()<.3: o.append(o[k])
        else: o[k]=junk()
out=[]
cases=[json.loads(l) for l in open(f'c{s}.txt') if l.strip()]
hdr=[l[3:].strip() for l in open(f'o{s}',errors='ignore') if l.startswith('== ')]
refused=set();cur=None
for l in open(f'o{s}',errors='ignore'):
    if l.startswith('== '):cur=l[3:].strip()
    elif l.startswith('! '):refused.add(cur)
n=-1
for c in cases:
    if c['file'] in refused: continue
    n+=1;root=c['root']+'_c'
    for v in ('v1','v2'):
        try: t=open(f'{root}/h{n}.{v}',encoding='utf8').read()
        except Exception: continue
        if not t: continue
        for q in range(per):
            e=json.loads(t);b=json.loads(e['payload']);z=R.random()
            if q and z<.85 and b['undo']+b['redo']:
                row=R.choice(b['undo']+b['redo']);j=json.loads(row['snapshot']);damage(j,R.choice([1,1,2]));row['snapshot']=D(j)
            elif q and z<.93: damage(b)
            if isinstance(b.get('undo'),list) and len(b['undo'])>3: b['undo']=b['undo'][-3:]
            e['payload']=D(b);e['sha256']=hashlib.sha256(e['payload'].encode()).hexdigest()
            if q and z>.97: damage(e)
            out.append(D({'root':root,'file':c['file'],'text':D(e)}))
open(f'r{s}.txt','w').write('\n'.join(out)+'\n')
