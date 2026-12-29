import json,random,sys,hashlib
seed,n,out=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3];R=random.Random(seed);ch=R.choice
def graph():
    outs=ch([['color'],['height'],['color','height'],['color','normal']])
    nodes=[{"id":"a","op":"constant","inputs":[],"properties":{"value":.5}},{"id":"b","op":"color","inputs":[],"properties":{}},{"id":"c","op":"noise","inputs":[]}]
    g={"version":1,"size":16,"nodes":nodes,"outputs":{o:ch(['a','b','c']) if R.random()<.3 else ('b' if o=='color' else 'a') for o in outs}}
    if R.random()<.05:g['version']=2
    return g,outs
O=['color','height','roughness','bad','']
C=lambda:ch(['','abc','picture','z'*500])
H=lambda b:hashlib.sha256(b.encode()).hexdigest()
with open(out,'w') as f:
  for i in range(n):
    files={};dirs=set();links=[];ids=[]
    pub='.aiverse-cache/texture-publications';qu=pub+'-quarantine'
    if R.random()<.8:dirs.add('content/textures')
    def jr(base,name,output,version=2):
        st={}
        if output=='':
            g,outs=graph();m={"version":1,"graph":g}
            if R.random()<.5:m['overrides']={}
            if R.random()<.05:m['overrides']={"x":1}
            if R.random()<.04:m['version']=3
            st['texture-set.json']=json.dumps(m)
            for o in outs:st[o+'.png']=C()
        else:st['payload']=C()
        ev=[{"file":k,"sha256":H(v)} for k,v in st.items()];R.shuffle(ev)
        dest='content/textures/'+(name if output=='' else name+'_'+output+'.png')
        it={"version":version,"name":name,"output":output}
        q=R.random()
        if q<.06:it[ch(list(it))]=ch([1,None,'x','a/b',2.0,"2"])
        if R.random()<.95:files[base+'/intent.json']=json.dumps(it) if R.random()<.95 else ch(['{','[]','x'*5000])
        where=ch(['stage','stage','dest','dest','both','none'])
        def drop(p):
            for k,v in st.items():
                if R.random()<.97:
                    files[p if output=='' and False else (p+'/'+k if output=='' or p.endswith('stage') else p)]=v if R.random()<.95 else v+'!'
            if R.random()<.05 and p.endswith('stage'):files[p+'/extra']='1'
        if where in('stage','both'):drop(base+'/stage')
        if where in('dest','both'):drop(dest)
        if where=='none' and R.random()<.3:dirs.add(base+'/stage')
        if R.random()<.85:
            if R.random()<.07 and ev:ev.append(ch(ev))
            if R.random()<.05:ev=ch([[],{}, [1],[{"file":"payload"}]])
            files[base+'/files.json']=json.dumps(ev)
        if R.random()<.05:
            links.append([ch([base+'/stage',base+'/intent.json',base+'/files.json',dest,base]),ch(['nowhere','game.json'])])
        if R.random()<.05:files[(('content/textures/.'+name+'.stage/x') if output=='' else dest+'.stage')]='old'
    for _ in range(R.randint(0,3)):
        nm=ch(['wood','stone','n-1','b_2']);o=ch(O[:4]+['','','']);id='set-'+nm if o=='' else 'image-'+nm+'.'+o
        if R.random()<.04:id=ch(['odd','image-x'])
        if any(k.startswith(pub+'/'+id+'/') for k in files):continue
        jr(pub+'/'+id,nm,o,1 if R.random()<.15 else 2);ids.append(id)
    slots=[]
    for _ in range(R.randint(0,2)):
        nm=ch(['wood','stone','iron']);o=ch(['','color','height']);id='set-'+nm if o=='' else 'image-'+nm+'.'+o
        s=id+'-'+str(R.randint(0,2))
        if s in slots:continue
        jr(qu+'/'+s+'/journal',nm,o);slots.append(s)
    if R.random()<.04:links.append([ch([pub,qu,'content','content/textures','.aiverse-cache']),'maps'])
    if R.random()<.1:dirs.add(pub+'/empty')
    if R.random()<.1:dirs.add(qu+'/we ird/journal')
    files['game.json']='{}'
    ops=[['inspect'],['quarantined']]
    for _ in range(R.randint(1,6)):
        k=ch(['inspect','quarantined','quarantine','restore','finalize','finalize','resume','resume','begin','evidence','finish'])
        if k in('quarantine','finalize','resume'):ops.append([k,ch(ids*8+['none','../x','','.'] )])
        elif k=='restore':ops.append([k,ch(slots*8+[x+'-0' for x in ids]*3+['none','..','a/b',''])])
        elif k=='begin':ops.append([k,ch(['wood','new','bad name','']),ch(['color','','height','nope'])])
        elif k=='evidence':ops.append([k,[{"file":"payload","sha256":H('abc')}]])
        else:ops.append([k])
    ops+= [['inspect'],['quarantined']]
    # nothing under a file
    for p in sorted(files):
        for q in list(files):
            if q!=p and q.startswith(p+'/') and q in files and p in files:files.pop(q)
    dirs=[d for d in dirs if not any(d==p or d.startswith(p+'/') for p in files)]
    f.write(json.dumps({'files':{k:[v,0o644] for k,v in files.items()},'dirs':sorted(dirs),'links':links,'ops':ops})+'\n')
