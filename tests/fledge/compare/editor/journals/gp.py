import json,random,sys,hashlib
seed,n,out=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3];R=random.Random(seed);ch=R.choice
H=lambda b:hashlib.sha256(b.encode()).hexdigest()
G=lambda:''.join(ch('0123456789abcdef') for _ in range(32))
T=["base-color.png","metallic-roughness.png","normal.png","occlusion.png"];K=["texture","metallicRoughnessMap","normalMap","occlusionMap"]
P='content/GeneratedBuildingMaterials/'
def bad(v):
    q=R.random()
    if q<.5:return ch([None,1,'x',[],{},True,'',2.5])
    return v
with open(out,'w') as f:
  for i in range(n):
    files={};dirs=set();links=[];names=[];lib={};guids=[]
    pub='.aiverse-cache/material-publications';qu=pub+'-quarantine';e=R.random()<.45 # clean cases
    E=lambda p:R.random()<(0 if e else p)
    def jr(base,nm,iso):
        it={"version":2 if iso else 1,"kind":"building-material"}
        if E(.08):k=ch(list(it));it[k]=bad(it[k])
        if not E(.04):files[base+'/intent.json']=json.dumps(it) if not E(.04) else ch(['{','[]','x'*5000,'null'])
        if R.random()<.7:
            r={"name":nm,"style":"old","slot":"wall","resolution":ch([128,256,512])}
            if E(.2):k=ch(list(r));r[k]=ch([bad(r[k]),'a b',300,256.0,256.5])
            files[base+'/recipe.json']=json.dumps(r) if not E(.04) else ch(['{','[]',' '*5000])
        if R.random()<.35 and iso:return
        if R.random()<.4 and not e or not iso:files[base+'/exposure.json']='{"started":true}'
        mat={"roughness":.5,"tiling":[1,2]};rows=[]
        for t,k in zip(T,K):
            if R.random()<.25:continue
            c=ch(['','abc','picture','z'*300]);g=G();guids.append(g)
            meta={"schemaVersion":1,"guid":g,"importer":"texture","settings":{}}
            if R.random()<.3:meta['settings']={"srgb":True}
            rel=P[8:]+nm+'/'+t
            row={"path":rel,"guid":g,"channel":k,"sha256":H(c),"metadata":meta}
            mat[k]='content/'+rel
            if R.random()<.8:
                files['content/'+rel]=c if not E(.1) else c+'!'
                if R.random()<.7:
                    m2=json.loads(json.dumps(meta))
                    if E(.12):kk=ch(list(m2));m2[kk]=bad(m2[kk])
                    if E(.05):m2=dict(reversed(list(m2.items())))
                    files['content/'+rel+'.meta']=json.dumps(m2,indent=ch([None,2])) if not E(.04) else ch(['{','[]','y'*70000])
            if E(.15):kk=ch(list(row));row[kk]=ch([bad(row[kk]),'emissiveMap','other.png','GeneratedBuildingMaterials/x/'+t,G().upper()])
            rows.append(row)
            if E(.03):rows.append(row)
        if E(.04):rows.append(ch([1,None,{},{"path":"normal.png"}]))
        if E(.03):rows=ch([{},[],None,rows*3])
        if E(.05):mat[ch(K)]=ch([1,'content/other.png',P+nm+'/x.png'])
        if R.random()<.9:files[base+'/candidate.json']=json.dumps(mat,indent=ch([None,2])) if not E(.03) else ch(['{','[]','7','x'*70000])
        if R.random()<.9:files[base+'/assets.json']=json.dumps(rows) if not E(.03) else ch(['{',' '*70000])
        q=R.random()
        if q<.6:lib[nm]=mat
        elif q<.75:lib[nm]={**mat,"roughness":.6}
        elif q<.8 and not e:lib[nm]=ch([1,None,[]])
    for nm in R.sample(['wood','brick','n-1','b_2','Stone'],R.randint(0,3)):
        jr(pub+'/'+nm,nm,R.random()<.75);names.append(nm)
    slots=[]
    for _ in range(R.randint(0,2)):
        nm=ch(['wood','roof','iron','n-1']);s=nm+'-'+ch(['0','1','12','9999'])
        if E(.15):s=ch([nm,nm+'-12345','-1',nm+'-',nm+'-a','a b-1',nm+'-0'])
        if s in slots:continue
        jr(qu+'/'+s+'/journal',nm,True);slots.append(s)
    if R.random()<.1:lib['stone2']={"texture":ch([P+'wood/base-color.png',P[8:]+'brick/normal.png','content/a.png']),"neural":{"features":[P+'wood/x.png',3]},"aiverseMacro":{"heightTexture":P+'n-1/h.png'}}
    for nm in list(lib):
        if R.random()<.3 and isinstance(lib[nm],dict):
            p='content/materials/'+nm+'.material.json';files[p]=json.dumps(lib[nm]) if not E(.05) else '{';lib[nm]=p if not E(.05) else ch(['content/none.material.json','x','content/../a.material.json'])
    if R.random()<.9:files['materials.json']=json.dumps({"materials":lib} if not E(.05) else ch([{},[],{"materials":[]},{"materials":7}]),indent=2) if not E(.02) else '{'
    files['game.json']='{}'
    wd=[P[8:]+x+'/' for x in names+['wood']]+['"'+x+'"' for x in names+['wood']]+guids[:6]+['nothing']
    for _ in range(R.randint(0,5)):
        files[ch(['maps/a.json','logic/x.lua','src/m.cpp','a.TXT','ui/b.RML','Logs/a.json','deep/er/c.h','node_modules/z.js','.hid.json','noext','x.','maps/b.json','content/m.gltf'])]=' '.join(R.choices(wd,k=R.randint(0,5)))
    if R.random()<.03:files['maps/big.json']='B'*(8*1024*1024+R.randint(0,1))
    if E(.12):links.append([ch([pub,qu,'content',P[:-1],'.aiverse-cache','materials.json','maps/l.json','.aiverse-cache/asset-writer.lock']+[pub+'/'+x for x in names]+[P+x for x in names]+[P+x+'/normal.png' for x in names]+[pub+'/'+x+'/'+y for x in names for y in('intent.json','assets.json','candidate.json','recipe.json','exposure.json')]),ch(['maps','nowhere','game.json'])])
    if R.random()<.05:dirs.add(pub+'/empty')
    if R.random()<.05:dirs.add(pub+'/we ird')
    if E(.05) and names:dirs.add(P+ch(names)+'/normal.png.meta.aiverse-tmp')
    dirs.add('maps')
    def rules():
        r={"types":{"house":{"view":{"model":ch(["content/m.gltf",P+'wood/a.glb',[P+'brick/a.glb',{"file":P+'wood/b.glb'},3],None,5])}},"x":ch([1,{},{"view":2}])}}
        if R.random()<.3:r['m']=ch(names+['wood'])
        return ch([r,r,r,{},[],{"types":[]}])
    mp=lambda:ch([{},{"a":ch(names+['wood'])},{"b":P+ch(names+['wood'])+'/x.png'}])
    N=lambda:ch(names*8+['none','a b','','wood'])
    ops=[['inspect'],['quarantined']]
    for _ in range(R.randint(2,7)):
        k=ch(['quarantine','restore','restore','finalize','finalize','preview','preview','rollback','recipe_of','meta','meta','begin','recipe','candidate','assets','exposure','finish','touch'])
        if k in('quarantine','finalize','recipe_of'):ops.append([k,N()])
        elif k=='restore':ops.append([k,ch(slots*8+[x+'-0' for x in names]*3+['none','..','a/b','','wood-0'])])
        elif k in('preview','rollback'):ops.append([k,N(),rules(),mp()])
        elif k=='meta':ops.append([k,N(),ch(T*5+['x.png',''])])
        elif k=='begin':ops.append([k,ch(['wood','new','new','bad name','']),R.random()<.6])
        elif k=='recipe':ops.append([k,{"name":"new","style":"a","slot":"b","resolution":256}])
        elif k=='candidate':ops.append([k,{"roughness":.25,"x":"й"}])
        elif k=='assets':ops.append([k,[]])
        elif k=='touch':
            ex=[x for x in files if 'publications' in x or P in x or x=='materials.json']
            if ex:ops.append([k,ch(ex)])
        else:ops.append([k])
        if R.random()<.4:ops.append(['inspect'])
    ops+= [['inspect'],['quarantined']]
    for p in sorted(files):
        for q in list(files):
            if q!=p and q.startswith(p+'/') and p in files:files.pop(q)
    dirs=[d for d in dirs if not any(d==p or d.startswith(p+'/') for p in files)]
    f.write(json.dumps({'files':{k:[v,0o644] for k,v in files.items()},'dirs':sorted(dirs),'links':links,'ops':ops})+'\n')
