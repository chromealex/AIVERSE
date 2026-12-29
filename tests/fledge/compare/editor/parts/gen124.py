import json,random,os,sys,glob,struct,copy
seed,n=int(sys.argv[1]),int(sys.argv[2]);out=sys.argv[3]
R=random.Random(seed);base=os.path.expanduser('~/.nemi/packages/templates')
maps=[p for p in glob.glob(base+'/**/maps/*.json',recursive=True)]+['@OLD@/examples/native/world_processes/planet-demo/maps/planet.json','@OLD@/examples/projectiles/maps/planet.json']
docs=[]
for p in sorted(maps):
    try: docs.append(json.load(open(p)))
    except Exception as e: pass
root=f'@WORK@/c124/{seed}';os.makedirs(root+'/maps',exist_ok=True)
def i16(n): return struct.pack('<%dh'%n,*[R.randint(-900,900) for _ in range(n)])
junk=lambda:R.choice([None,True,"x",5,-3,1.25,[],{},[1,2],{"x":3,"y":4.5},"",[["a"]],-0.5,3000])
def walk(x,acc):
    if isinstance(x,dict):
        for k in x: acc.append((x,k)); walk(x[k],acc)
    elif isinstance(x,list):
        for i in range(min(len(x),40)): acc.append((x,i)); walk(x[i],acc)
    return acc
cases=[]
for i in range(n):
    d=copy.deepcopy(docs[i%len(docs)] if i<len(docs) else R.choice(docs))
    scene=isinstance(d.get("colliders"),list) and isinstance(d.get("spawns"),list)
    if i>=len(docs):
        sz=d.get('size') if isinstance(d.get('size'),list) else None
        if R.random()<.3 and sz and 'world' not in d:
            w,h=R.randint(4,30),R.randint(4,30);d['size']=[w,h]
        else: w,h=(sz+[0,0])[:2] if sz else (64,48)
        t=d.setdefault('terrain',{}) if 'world' not in d else {}
        if R.random()<.15: t['corners']=[R.randint(-99,99) for _ in range((w+1)*(h+1))]
        elif not scene and R.random()<.15:
            t.pop('corners',None);f=f'maps/m{i}.r16';t['cornersFile']=f;m=(w+1)*(h+1)+R.choice([0,0,0,0,1])
            if R.random()<.9: open(root+'/'+f,'wb').write(i16(m))
        if R.random()<.15 and w<70 and h<70:
            k=R.choice([1,2,3]);q=(w*k+1)*(h*k+1);f=f'maps/m{i}.d.r16';t['detail']={'file':f,'scale':k}
            if R.random()<.9: open(root+'/'+f,'wb').write(i16(q+R.choice([0,0,0,0,1])))
            if R.random()<.5:
                s=f'maps/m{i}.splat';t['detail']['splat']=s;open(root+'/'+s,'wb').write(R.randbytes(4*q+R.choice([0,0,0,4])))
        if R.random()<.15: t['heights']=[R.choice([0,0,5,-7,70000]) for _ in range(w*h)]
        if R.random()<.15: t['rects']=[{'type':R.choice(['water','cliff','.','blocked','ramp','#','zz']),'rect':[R.randint(-3,w),R.randint(-3,h),R.randint(-3,w),R.randint(-3,h)]} for _ in range(3)]
        if R.random()<.2: d['fields']=[R.choice([{'resource':R.choice(['a','b','ore']),'center':[R.randint(0,w),R.randint(0,h)]+R.choice([[],[3]]),'radius':R.randint(0,6)},{'resource':'b','rows':['.123456789'[:R.randint(0,10)] for _ in range(R.randint(0,h))]}]) for _ in range(3)]
        if R.random()<.2: d['regions']={'rows':['..AB.CA'*3 for _ in range(R.randint(0,h))],'names':{'A':'one','B':'','Cx':'three','A2':'again'}}
        es=d.get('entities')
        if isinstance(es,list) and len(es)>2 and R.random()<.3:
            ids=[e.setdefault('id',f'e{j}') for j,e in enumerate(es) if isinstance(e,dict)]
            d['roads']=[[R.choice(ids+['no']),R.choice(ids)] for _ in range(5)]
        if 'world' in d and R.random()<.7:
            for bn,b in enumerate(d['world'].get('bodies',[])):
                fs=b.get('faceSize',b.get('face',b.get('size',0)))
                t=b.setdefault('terrain',{})
                if isinstance(fs,int) and 0<fs<65:
                    if R.random()<.4:
                        t.pop('corners',None);f=f'maps/m{i}.b{bn}.r16';t['cornersFile']=f
                        if R.random()<.9: open(root+'/'+f,'wb').write(i16(6*(fs+1)**2+R.choice([0,0,0,1])))
                    if R.random()<.4:
                        k=R.choice([1,2]);f=f'maps/m{i}.b{bn}.d.r16';t['detail']={'file':f,'scale':k}
                        if R.random()<.9: open(root+'/'+f,'wb').write(i16(6*(fs*k+1)**2))
        if R.random()<.45:
            for _ in range(R.randint(1,3)):
                a=walk(d,[]);o,k=R.choice(a)
                if R.random()<.3: 
                    if isinstance(o,dict): o.pop(k,None)
                    elif k<len(o): o.pop(k)
                elif not isinstance(o,list) or k<len(o): o[k]=junk()
    if isinstance(d,dict) and isinstance(d.get('world'),dict) and 'bodies' in d['world'] and not isinstance(d['world']['bodies'],list): d['world']['bodies']=[]
    f=f'maps/m{i}.json';json.dump(d,open(root+'/'+f,'w'))
    sz=d.get('size');w,h=(sz if isinstance(sz,list) and len(sz)>1 and all(type(x) is int for x in sz[:2]) else (64,48))[:2]
    X=lambda:R.randint(-3,max(4,min(w,400))+3);Y=lambda:R.randint(-3,max(4,min(h,400))+3);N=lambda:R.randint(-1,12);L=lambda:R.choice(".~#,=/RAB")
    st=[]
    ent=lambda:{'type':R.choice(['tank','base','']),'pos':[X()+.5,Y()+.25]+R.choice([[],[7]]),**R.choice([{},{'id':'n%d'%N()},{'owner':R.choice([1,2,-1,255,0])},{'amount':3.5,'garrison':2,'z':{'a':1}},{'at':{'x':3,'y':4,'body':'q'}}])}
    ops=[lambda:['begin'],lambda:['begin_compound'],lambda:['commit'],lambda:['cancel'],lambda:['undo'],lambda:['undo'],lambda:['redo'],lambda:['merge',R.randint(0,6)],lambda:['abandon',R.randint(0,9)],
     lambda:['add',ent()],lambda:['add',ent()],lambda:['remove',N()],lambda:['road',N(),N()],lambda:['road',N(),N()],lambda:['noroad',R.randint(0,4)],lambda:['resize',R.randint(0,90),R.randint(0,90)],lambda:['corners',R.randint(0,1)],
     lambda:['paint',X(),Y(),R.randint(-1,6),L()],lambda:['paintrect',X(),Y(),X(),Y(),L()],lambda:['level',X(),Y(),R.randint(0,6),R.randint(-2,12)],lambda:['levelrect',X(),Y(),X(),Y(),R.randint(-2,12)],
     lambda:['field',X(),Y(),R.randint(0,5),R.choice(['a','ore','zz']),R.randint(-1,12)],lambda:['fieldrect',X(),Y(),X(),Y(),R.choice(['a','ore','zz']),R.randint(-1,12)],lambda:['region',X(),Y(),R.randint(0,5),L()],lambda:['regionrect',X(),Y(),X(),Y(),L()],
     lambda:['raise',X(),Y(),R.randint(0,6),R.choice([1,-3,40000,9])],lambda:['ramps'],lambda:['mirror',R.randint(0,1)],lambda:['label',R.choice(['one','два'*3,'x'*300])],lambda:['labels']]
    for _ in range(0 if i%4==0 or (isinstance(d.get('colliders'),list) and isinstance(d.get('spawns'),list)) else R.randint(1,40)): st.append(R.choice(ops)())
    # finish an open compound edit
    if st: st.append(['cancel'])
    cases.append(json.dumps({'root':root,'file':f,'steps':st,'rules':R.choice([{}, {},{}, {'raid':None},{'scripts':[1]},{'encounters':{}}])}))
open(out,'w').write('\n'.join(cases)+'\n')
