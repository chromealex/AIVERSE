import sys,json,tempfile,random,time,os,shutil,re
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed=int(sys.argv[1]); R=random.Random(seed); N=int(sys.argv[2]); c=R.choice; n=bad=0; E={}; T0=time.time()
def cp(x): return json.loads(json.dumps(x))
def strip(s): return re.sub(r'("(?:[^"\\]|\\.)*")|//[^\n]*',lambda m:m.group(1) or "",s)
src=Path("@HOME@/.nemi/packages/templates/skirmish"); t=Path(tempfile.mkdtemp())
rules=json.loads(re.sub(r",(\s*[}\]])",r"\1",strip((src/"rules.json").read_text())))
gl=json.loads(Path("@NEW@/examples/native/mechanics520/models/relay.gltf").read_text())
def model(names,nodes):
    g=cp(gl); m=g.get("materials") or [{} for _ in range(4)]
    while len(m)<4: m.append({})
    for i,x in enumerate(m): x["name"]=names[i%len(names)]
    g["materials"]=m; g["nodes"]=[{"name":nodes[0],"children":list(range(1,len(nodes)))}]+[{"mesh":0,"name":q} for q in nodes[1:]]; return json.dumps(g)
M={"models/tank.gltf":model(["steel","glass","Меди"],["Root","Turret","Wheel1","Wheel2"]),"models/man.gltf":model(["skin"],["Body","Head"]),"models/bad.gltf":"{nope"}
TY=list(rules["types"])[:5]
views=[{"model":"models/tank.gltf"},{"model":"models/man.gltf","materials":{"skin":"steel","*":{"metallic":.5}}},{"model":"models/none.gltf","assign":{"Tur*":"wood"}},{"model":"models/bad.gltf"},None]
for k,v in zip(TY,views):
    if v is None: rules["types"][k].pop("view",None)
    else: rules["types"][k]["view"]=v
mats={"steel":{"color":[.5,.5,.5],"metallic":1},"wood":{"base":"steel","roughness":.8},"glass":{"alpha":"blend","description":"стекло"}}
S=[]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; shutil.copytree(src,p); (p/"rules.json").write_text(json.dumps(rules,ensure_ascii=False,indent=2)); (p/"models").mkdir()
    for k,v in M.items(): (p/k).write_text(v)
    if seed%2: (p/"models/man.gltf.batching.json").write_text(json.dumps({"x":1.50,"materialTechniques":[{"material":"skin","technique":"opaque"}]} if seed%4==1 else []))
    if seed%3==0: (p/"materials.json").write_text(json.dumps({"keep":[1],"materials":mats}))          # old, inline
    if seed%3==1:
        (p/"content/materials").mkdir(parents=True); e={}
        for k,v in mats.items(): e[k]=f"content/materials/{k}.material.json"; (p/e[k]).write_text(json.dumps(v))
        e["lost"]="content/materials/lost.material.json" if seed%5==0 else e["wood"]; 
        if seed%7==0: e["out"]="../x.material.json"
        (p/"materials.json").write_text(json.dumps({"materials":e}))
    if seed%6==3: (p/"content/materials").mkdir(parents=True); (p/"content/materials/steel.material.json").write_text("{}"); (p/"content/materials/wood.material.json.meta").write_text("{}")
    if seed%11==5: (p/"materials.json").write_text(c(["[]","{}",'{"materials":5}',"{"])if i==0 else (t/"0/p/materials.json").read_text())
    S.append((p,Srv(b,p)))
W=set()
def files(p): return {str(f.relative_to(p)):f for f in p.rglob("*") if f.is_file()}
def rd(f): return f.read_bytes() if f else None
def pix(b):
    import zlib,struct
    w,h=struct.unpack(">II",b[16:24]); q=8; z=b""
    while q<len(b):
        l=struct.unpack(">I",b[q:q+4])[0]
        if b[q+4:q+8]==b"IDAT": z+=b[q+8:q+8+l]
        q+=12+l
    raw=zlib.decompress(z); bpp={6:4,2:3}[b[25]]; out=[]; pr=bytearray(w*bpp); q=0
    for _ in range(h):
        f=raw[q]; l=bytearray(raw[q+1:q+1+w*bpp]); q+=1+w*bpp
        for i in range(w*bpp):
            a=l[i-bpp] if i>=bpp else 0; u=pr[i]; d=pr[i-bpp] if i>=bpp else 0
            if f==1:l[i]=(l[i]+a)&255
            elif f==2:l[i]=(l[i]+u)&255
            elif f==3:l[i]=(l[i]+(a+u)//2)&255
            elif f==4:
                v=a+u-d; pa,pb,pc=abs(v-a),abs(v-u),abs(v-d); l[i]=(l[i]+(a if pa<=pb and pa<=pc else u if pb<=pc else d))&255
        pr=l
        for i in range(0,w*bpp,bpp): out.append(bytes(l[i:i+3])+(bytes([l[i+3]]) if bpp==4 else b"\xff"))
    return w,h,b"".join(out)
SEEN={}
def same(name,a):
    global bad
    f,g=files(S[0][0]),files(S[1][0])
    for k in sorted(set(f)|set(g)):
        x,y=rd(f.get(k)),rd(g.get(k))
        if k.endswith(".lock") or x==y or SEEN.get(k)==(x,y): continue
        SEEN[k]=(x,y)
        if x and y and k.endswith(".png") and pix(x)==pix(y): E["png bytes"]=E.get("png bytes",0)+1; continue
        bad+=1; print("DIFF file",k,name,json.dumps(a,ensure_ascii=False)[:300],"\n OLD",str(x)[:200],"\n NEW",str(y)[:200])
def go(name,a):
    global n,bad
    r=[s.call(name,cp(a)) for p,s in S]; n+=1
    if name=="texture_generate":
        for x in r:
            if isinstance(x[1],dict): x[1].pop("bytes",None)
    x,y=[json.dumps(v,ensure_ascii=False).replace(str(p),"@") for v,(p,_) in zip(r,S)]
    k=name+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1
    if x!=y:
        words=r[0][0] and r[1][0]; bad+=not words
        if (x,y) not in W: W.add((x,y)); j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if words else "DIFF",name,json.dumps(a,ensure_ascii=False)[:300],"\n OLD",x[max(0,j-80):j+200],"\n NEW",y[max(0,j-80):j+200])
    return r[0]
NM=["steel","wood","glass","rust","ткань","a/b","","A.b~1","lost","Steel","x y","con"]
V={"color":[[1,0,0],[.2,.3,.4,1],[1],"red"],"metallic":[0,1,.5,2,"x",1e-3],"roughness":[.8,-1],"alpha":["mask","glass",3],"team":["tint","zz"],"texture":["textures/a.png","../x.png","","/etc/x.png","textures/checker_1.png",5],
 "normalMap":["textures/n.png"],"uvScale":[[2,2],[1],5],"base":["steel","nope","wood","rust",5],"use":["steel"],"description":["я"],"zz":[1],"subsurface":["skin","none?",{"preset":"wax","strength":5,"thicknessMap":"t.png"},{"mode":"q","thicknessMap":3}],
 "neural":[{},{"file":"x"}],"shaderGraph":[{},{"version":1,"nodes":[]}],"aiverseMacro":[{"version":1,"mode":"off"},{"mode":"x"},{"version":1,"mode":"normal","tileMetres":[1,1],"maxDetail":2}],"unlit":[True,1],"doubleSided":[None]}
def mat():
    if R.random()<.03: return c([5,"x",[],None])
    return {k:cp(c(V[k])) if R.random()<.35 else cp(V[k][0]) for k in R.sample(list(V),R.randint(0,4))}
def o(a,k,v,p=.4):
    if R.random()<p: a[k]=cp(c(v))
rows=lambda:c([[],[{"material":"skin","technique":"opaque"}],[{"material":"steel"}],[{"zz":1}],[{"material":"*","technique":"mask"}]])
for i in range(N):
    k=R.random()
    if k<.3:
        a={"name":c(NM),"material":mat()}; o(a,"merge",[True,False]); o(a,"createOnly",[True],.15); o(a,"requireExisting",[True],.15); nm="material_set"
    elif k<.38: a={"name":c(NM)}; o(a,"force",[True]); nm="material_delete"
    elif k<.48: a={"name":c(NM)}; nm="material_get"
    elif k<.58: a={}; o(a,"type",TY+["zz"]); nm="material_list"
    elif k<.78:
        a={"type":c(TY+["zz"])}; o(a,"material",NM+[mat(),mat(),mat()],.85); o(a,"target",["steel","*","skin","zz"]); o(a,"node",["Turret","Wheel*","zz",""]); o(a,"remove",[True],.2); nm="material_apply"
    elif k<.84: a={"model":c(["models/tank.gltf","models/man.gltf","models/none.gltf","../x","models/bad.gltf","","fx/fx.json"])}; nm="material_techniques_get"
    elif k<.91: a={"model":c(["models/tank.gltf","models/man.gltf","models/bad.gltf"]),"rules":rows()}; o(a,"expected",[rows()for _ in range(3)]); nm="material_techniques_set"
    elif k<.94: a={"colorMap":c(["textures/a.png","","../a"])}; o(a,"normalMap",["n.png",5]); o(a,"repeatMetres",[2,.5,0,"x",1e9]); nm="material_triplanar"
    elif k<.95: a={}; nm=c(["material_subsurface_catalog","texture_patterns"])
    else:
        a={"pattern":c(["checker","bricks","brick","noise","wood","zz"])}; o(a,"size",[8,16,64,7,5000]); o(a,"output",["normal","mask","zz"]); o(a,"seed",[3,2.5]); o(a,"path",["textures/a.png","b.jpg","../q.png","textures/n.png"]); o(a,"overwrite",[False,True]); nm="texture_generate"
    go(nm,a); same(nm,a)
    if R.random()<.03: go("undo",{}); same("undo",{})
print("calls",n,"bad",bad,"seed",seed,round(time.time()-T0,1),dict(sorted(E.items())))
for p,s in S:
    try: s.p.kill()
    except Exception: pass
