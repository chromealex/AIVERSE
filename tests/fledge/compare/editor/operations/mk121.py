import sys,json,tempfile,random,time,os,shutil,zlib,struct
from pathlib import Path
exec(open('@WORK@/mk120.py').read().split("seed=int")[0])
seed=int(sys.argv[1]); R=random.Random(seed); N=int(sys.argv[2]); c=R.choice; n=bad=0; E={}; T0=time.time()
exec("def pix"+open('@WORK@/mk120.py').read().split("def pix")[1].split("SEEN={}")[0])
def cp(x): return json.loads(json.dumps(x))
def png(w,h):
    raw=b"".join(b"\0"+bytes(R.randrange(256) for _ in range(w*4)) for y in range(h)); ch=lambda t,d: struct.pack(">I",len(d))+t+d+struct.pack(">I",zlib.crc32(t+d))
    return b"\x89PNG\r\n\x1a\n"+ch(b"IHDR",struct.pack(">IIBBBBB",w,h,8,6,0,0,0))+ch(b"IDAT",zlib.compress(raw))+ch(b"IEND",b"")
t=Path(tempfile.mkdtemp()); P1=png(16,16); S=[]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; (p/"content/textures").mkdir(parents=True)
    (p/"game.json").write_text(json.dumps({"name":"W","module":"actor","rules":"rules.json","maps":[{"name":"Map","file":"map.json"}]})); (p/"rules.json").write_text(json.dumps({"actor":{"tickRate":60,"maxPlayers":2,"mode":"deathmatch"}}))
    (p/"map.json").write_text(json.dumps({"players":[{"team":1},{"team":2}],"spawns":[[4,2,4],[8,2,4]],"colliders":[]}))
    (p/"content/a.png").write_bytes(P1); (p/"content/bad.png").write_bytes(b"zz"); (p/"content/empty.png").write_bytes(b""); os.symlink("a.png",p/"content/link.png"); (p/"content/d").mkdir(); (p/"content/big.png").write_bytes(b"\0"*(16777217 if seed%9==0 else 5))
    (p/"materials.json").write_text(json.dumps({"materials":{"steel":{"metallic":1}}}))
    if seed%3==0:
        (p/"texturegraphs").mkdir(); (p/"texturegraphs/x y.json").write_text("{}"); (p/"texturegraphs/bad.json").write_text("{"); os.symlink("bad.json",p/"texturegraphs/ln.json"); (p/"texturegraphs/huge.json").write_text(" "*300000)
        if seed%2: (p/"texturegraphs/g2.json.stage").mkdir()
    if seed%7==1: (p/"content/textures/t1_color.png.stage").mkdir(); (p/"content/textures/.t2.stage").mkdir()
    if seed%7==2: shutil.rmtree(p/"content/textures"); os.symlink("d",p/"content/textures")
    if seed%3==1:
        import hashlib
        for id,o in (("image-t1.color","color"),("image-t3.normal","normal")):
            q=p/".aiverse-cache/texture-publications"/id; (q/"stage").mkdir(parents=True); (q/"intent.json").write_text(json.dumps({"version":2,"name":id[6:8],"output":o})); (q/"stage/payload").write_bytes(P1)
            (q/"files.json").write_text(json.dumps([{"file":"payload","sha256":hashlib.sha256(P1).hexdigest() if o=="color" else "0"*64}]))
    S.append((p,Srv(b,p)))
W=set(); SEEN={}; saved={}
def files(p): return {str(f.relative_to(p)):f for f in p.rglob("*")}
def rd(f): return None if f is None else ("->"+os.readlink(f)).encode() if f.is_symlink() else b"DIR" if f.is_dir() else f.read_bytes()
def j(b):
    try: return json.loads(b)
    except Exception: return None
def clean(o):
    if isinstance(o,dict): return {k:clean(v) for k,v in o.items() if k not in("sha256","time","created","nonce")}
    return [clean(x) for x in o] if isinstance(o,list) else o
def same(name,a):
    global bad
    f,g=files(S[0][0]),files(S[1][0])
    for k in sorted(set(f)|set(g)):
        if k.endswith(".lock") or k==".aiverse-cache": continue
        x,y=rd(f.get(k)),rd(g.get(k))
        if x==y or SEEN.get(k)==(x,y): continue
        SEEN[k]=(x,y); 
        if x and y and "publications" in k and clean(j(x))==clean(j(y)): E["journal"]=E.get("journal",0)+1; continue
        bad+=1; print("DIFF file",k,name,json.dumps(a,ensure_ascii=False)[:300],"\n OLD",str(x)[:200],"\n NEW",str(y)[:200])
def go(name,a):
    global n,bad
    r=[s.call(name,cp(a)) for p,s in S]; n+=1
    x,y=[json.dumps(v,ensure_ascii=False).replace(str(p),"@") for v,(p,_) in zip(r,S)]
    k=name.replace("texture_graph","tg")+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1
    if x!=y:
        words=(r[0][0] and r[1][0]) or name=="texture_graph_cache"; bad+=not words
        if (x,y) not in W: W.add((x,y)); q=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if words else "DIFF",name,json.dumps(a,ensure_ascii=False)[-250:],"\n OLD",x[max(0,q-80):q+200],"\n NEW",y[max(0,q-80):q+200])
    return r[0][1]
T=go("texture_graph_templates",{})["templates"]; G=[x["graph"] for x in T]; M=[x["graph"] for x in go("macro_material_templates",{})["templates"]]
go("texture_graph_catalog",{})
def gr():
    k=R.random(); g=cp(c(G) if k<.6 else c(M) if k<.93 and M else c([{},5,None,{"version":1,"nodes":[]}]))
    if isinstance(g,dict) and "nodes" in g:
        g["size"]=c([8,16,32,64])
        if R.random()<.12: g["nodes"]=g["nodes"][:-1]
        if R.random()<.25: g["outputs"]={k:v for k,v in list(g.get("outputs",{}).items())[:R.randint(1,3)]}
        if R.random()<.2:
            rev=c([REV,"0"*64,""]); g["nodes"].append({"id":"img","op":"imageAsset","inputs":[],"properties":{"asset":c(["content/a.png"]*4+["content/link.png","x.png"]),"revision":rev}})
    return g
REV=__import__("hashlib").sha256(P1).hexdigest()
HDR={"version":1,"size":8,"nodes":[{"id":"h","op":"hdrConstant","inputs":[],"properties":{}}],"outputs":{"radiance":"h"}}
nm=lambda:c(["g1","g2","bad","ln","huge","x y","","g/3","ж"][:9] if R.random()<.4 else ["g1","g2","g3"])
tn=lambda:c(["t1","t2","t3","t4"]) if R.random()<.95 else c(["","a/b","x y"])
outs=["color","normal","ao","height","metallicRoughness","radiance","emissive","mask","zz"]
AS=["content/a.png"]*3+["content/bad.png","content/empty.png","content/link.png","content/d","content/no.png","x.png","../a","content/../a.png","content//a.png","content","","content/big.png",5,"/content/a.png","content/./a.png","content\\a"]
AS+=["content/textures/t%d_color_bc1.dds"%i for i in(1,2,3)]+["content/textures/t%d_radiance.exr"%i for i in(1,2,3)]
IDS=["image-t1.color","image-t3.normal","set-t1","image-t1.color","zz","../x",""]
def o(a,k,v,p=.4):
    if R.random()<p: a[k]=cp(c(v))
for i in range(N):
    k=R.random(); a={}
    if k<.14: q="texture_graph_set"; a={"name":nm(),"graph":gr()}; ex=saved.get(a["name"]); a.update({"expected":ex} if ex is not None and R.random()<.8 else {"expected":c([{},5,None])} if R.random()<.1 else {})
    elif k<.24: q="macro_surface_save"; a={"name":nm(),"graph":gr()}; ex=saved.get(a["name"]); a.update({"expected":ex} if ex is not None and R.random()<.8 else {"expected":{}} if R.random()<.1 else {})
    elif k<.30: q="macro_surface_validate"; a={"graph":gr()}
    elif k<.35: q="texture_graph_validate"; a={"graph":gr()}; o(a,"overrides",[{},{"zz":1},5])
    elif k<.44: q="texture_graph_preview"; a={"graph":gr()}; o(a,"output",outs,.8); 
    elif k<.62:
        q="texture_graph_bake"; g=cp(HDR) if R.random()<.2 else gr(); a={"graph":g,"textureName":tn(),"output":c(outs)}
        if g==HDR: a["output"]="radiance"
        elif isinstance(g,dict) and g.get("outputs") and R.random()<.8: a["output"]=c(list(g["outputs"]))
        o(a,"format",["png","bc1","bc3","bc4","bc5","bc7","exr","bc6h","astc4x4"],.5); o(a,"mipmaps",[True,False])
    elif k<.65: q="texture_graph_bake_environment"; a={"graph":cp(HDR) if R.random()<.8 else gr(),"textureName":tn()}
    elif k<.72: q="texture_graph_bake_set"; a={"graph":gr(),"textureName":tn()}; o(a,"overrides",[{}])
    elif k<.79: q="texture_graph_material_variant"; a={"textureName":tn(),"materialName":c(["m%d"%R.randrange(9),"steel","x y"]),"base":c(["steel","steel","nope"])}; o(a,"macroSurface",[True,False,1])
    elif k<.83: q="texture_graph_hdr_material_variant"; a={"textureName":tn(),"materialName":c(["m%d"%R.randrange(9),"steel"]),"base":c(["steel","steel","nope"]),"channel":c(["color","emissive","zz"])}; o(a,"format",["exr","bc6h","zz"])
    elif k<.86: q="texture_graph_image_asset"; a={"asset":c(AS)}
    elif k<.89: q="texture_graph_dependency_revisions"; a={"assets":c([[c(AS)for _ in range(R.randint(0,4))],R.sample(["content/a.png","content/bad.png","content/no.png","content/link.png","content/big.png"],3),5,["q%d"%z for z in range(65)]])}
    elif k<.92: q="texture_graph_get"; a={"name":nm()}
    elif k<.94: q="texture_graph_list"
    elif k<.95: q="texture_graph_cache"; o(a,"clear",[True,False])
    else: q=c(["texture_graph_publications_get","texture_graph_quarantine_get","texture_graph_publication_finalize","texture_graph_publication_quarantine","texture_graph_quarantine_restore","texture_graph_publication_resume"]); a={} if q.endswith("_get") else {"id":c(IDS)}
    r=go(q,a); same(q,a)
    if q in("texture_graph_set","macro_surface_save") and isinstance(r,dict) and r.get("ok"): saved[a["name"]]=a["graph"]
print("calls",n,"bad",bad,"seed",seed,round(time.time()-T0,1),dict(sorted(E.items())))
for p,s in S:
    try: s.p.kill()
    except Exception: pass
