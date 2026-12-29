import json,random,sys,hashlib,struct
seed,n,out=int(sys.argv[1]),int(sys.argv[2]),sys.argv[3];R=random.Random(seed);ch=R.choice
def fdig(b):
    s=str(len(b)).encode();return hashlib.sha256(b"7:file-v1"+str(len(s)).encode()+b":"+s+b).hexdigest()
def glb(j,tail):
    t=json.dumps(j).encode();t+=b' '*(-len(t)%4);return struct.pack('<4sII',b'glTF',2,20+len(t)+len(tail))+struct.pack('<II',len(t),0x4E4F534A)+t,tail
def model(ext):
    a={"asset":{"version":"2.0"},"images":[{"uri":"a.png"}],"n":"x"*R.randint(0,40)};b=dict(a,images=[{"uri":ch(["../B/a.png","new.png"])}])
    if ext=='.gltf': return json.dumps(a).encode(),json.dumps(b).encode(),'',0,b''
    if ext=='.glb':
        bin_=bytes(R.randrange(256) for _ in range(4*R.randint(1,30)));tail=struct.pack('<II',len(bin_),0x004E4942)+bin_ if R.random()<.9 else b''
        x,_=glb(a,tail);y,_=glb(b,tail)
        if R.random()<.7 and tail: return x,y,hashlib.sha256(tail).hexdigest(),len(tail),tail
        return x+tail,y+tail,'',0,b''
    if ext=='.obj': return b'mtllib a.mtl\n',b'mtllib b.mtl\n','',0,b''
    return b'newmtl a\nmap_Kd a.png\n',b'newmtl a\nmap_Kd ../b.png\n','',0,b''
H=lambda:''.join(ch('0123456789abcdef') for _ in range(24))
T='.aiverse-cache/studio-asset-trash/'
with open(out,'w') as f:
  for i in range(n):
    files={};dirs={'content/B','content/C','.aiverse-cache'} if R.random()<.97 else {'content/B'}
    links=[]
    for p in ['A/s.png','A/t.png','A/sub/u.png','D/v.wav','a.txt','E/w.png']:
        if R.random()<.8:
            files['content/'+p]=('data '+p+str(R.random())).encode()
            if R.random()<.8:files['content/'+p+'.meta']=b'{"guid":"1"}'
    mods=[]
    for p in ['A/m.gltf','B/n.glb','A/sub/o.obj','M/p.mtl','M/q.glb']:
        if R.random()<.55:
            b,a,d,t,tail=model('.'+p.split('.')[-1]);files['content/'+p]=b+tail;mods.append(['content/'+p,b,a,d,t])
    if R.random()<.7:files['materials.json']=b'{"materials":{}}'
    ops=[]
    live=[p[8:] for p in files if p.startswith('content/') and not p.endswith('.meta')]
    for _ in range(R.randint(1,2)):
        kind=ch(['m','m','m','t','r']);mv=[];ed=[]
        for p in R.sample(live,min(len(live),R.randint(1,3))):
            meta='content/'+p+'.meta' in files
            if kind=='m':
                q=ch(['B/','C/','A/','New/'])+ch([p.split('/')[-1],'z'+str(R.randint(0,9))+'.'+p.split('.')[-1]])
                if q!=p or R.random()<.1:
                    mv.append([p,q,'']); 
                    if meta:mv.append([p+'.meta',q+'.meta',''])
            elif kind=='t':
                s=T+H();dirs.add(s)
                if R.random()<.8:mv.append(['content/'+p,s+'/asset',''])
                else:
                    files[s+'/asset']=b'trash';mv.append([s+'/asset','content/new'+str(R.randint(0,99))+'.png',''])
                if meta:mv.append(['content/'+p+'.meta',s+'/asset.meta',''])
            else:
                s,u=T+H(),T+H();dirs.add(s);nb=('new'+str(R.random())).encode();files[u+'/asset']=nb
                mv.append(['content/'+p,s+'/asset',fdig(files['content/'+p])]);mv.append([u+'/asset','content/'+p,fdig(nb)])
        if kind=='m' and R.random()<.1:
            mv.append(['M','N','']) if 'content/M/p.mtl' in files else 0
        if R.random()<.05 and mv:
            x=ch(mv);k=R.randint(0,2);x[k]=ch(['','../x','/a','a\\b','content/x',x[0],'a//b','c:d','0'*64,'.aiverse-cache/x'])
        if (kind=='m' or R.random()<.05) and mods and R.random()<.7:
            for m in R.sample(mods,R.randint(1,len(mods))):
                m=list(m)
                if R.random()<.05:m[ch([1,2])]=ch([b'{}',b'glTF',b'',b'[]'])
                if R.random()<.03:m[0]=ch(['content/none.gltf','x.gltf','content/A/s.png','content/.git/a.obj',m[0]])
                if R.random()<.03:m[3]=ch(['','0'*64,'zz'])
                ed.append(m)
        E=[[m[0],m[1].hex(),m[2].hex(),m[3],m[4]] for m in ed]
        ops.append(['begin',mv,{'m':0,'t':1,'r':2}[kind],E])
        k=R.randint(0,len(mv)) if R.random()<.5 else len(mv)
        if R.random()<.5 and E:ops.append(['links',E])
        for a,b,_ in mv[:k]:
            if a[:1]=='/' or b[:1]=='/':continue
            pre='content/' if kind=='m' else '';ops.append(['mv',pre+a,pre+b])
        if R.random()<.4:ops.append(['write','materials.json',b'{"materials":{"n":1}}'.hex()])
        if R.random()<.15:
            J='.aiverse-cache/studio-move-journal/'
            ops.append(ch([['rm',J+ch(['materials.backup','pending.json'])],['write',J+ch(['pending.json','committed.json','materials.backup','resource-stream.tmp']),ch([b'',b'{}',b'{"version":4,"operations":[],"resources":[]}',b'{"version":7,"operations":[]}',b'{"version":2,"operations":[{"from":"a","to":"b"}],"materialExisted":true}',b'{"version":1,"operations":[{"from":"a.txt","to":"B/a.txt"}],"materialExisted":false}']).hex()],['write','content/'+ch(live or ['x']),b'other'.hex()],['rm','content/'+ch(live or ['x'])],['link','content/B','content'],['link',J+'pending.json','x']]))
        q=R.random()
        if q<.35:ops.append(['commit'])
        if q>.2:ops.append(['recover'])
        if R.random()<.2:ops.append(['recover'])
    if R.random()<.03:links.append([ch(['content/B','content/A','.aiverse-cache','materials.json']),'content'])
    f.write(json.dumps({'files':{k:v.hex() for k,v in files.items()},'dirs':sorted(dirs),'links':links,'ops':ops})+'\n')
