import re,sys,json,tempfile,random,time,os,base64,io,shutil
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed=int(sys.argv[1]); R=random.Random(seed); N=int(sys.argv[2]); n=bad=0; E={}; T0=time.time(); c=R.choice
import zlib,struct
def png(w,h,f):
    raw=b"".join(b"\0"+b"".join(bytes(f(x,y)) for x in range(w)) for y in range(h))
    ch=lambda t,d: struct.pack(">I",len(d))+t+d+struct.pack(">I",zlib.crc32(t+d))
    return b"\x89PNG\r\n\x1a\n"+ch(b"IHDR",struct.pack(">IIBBBBB",w,h,8,6,0,0,0))+ch(b"IDAT",zlib.compress(raw))+ch(b"IEND",b"")
W0="@NEW@/"; L=lambda f: json.loads(open(W0+f).read())
import glob
noise=lambda w,h:(lambda r:png(w,h,lambda x,y:tuple(r.randrange(256) for _ in range(4))))(random.Random(7))
pg=[noise(300,130),noise(64,64),noise(37,512)]
FN=L("examples/spectrafx/common_math.vfxfn.json"); GR=[L("examples/spectrafx/"+f) for f in ("static_sdf_volume_v2.vfx.json","runtime_math_connected_v2.vfx.json")]
GR.append({**GR[1],"functions":FN["functions"]})
GPU=open(W0+"examples/spectrafx/crystals/snowflake.gpu.json").read()
SG=[L(f[len(W0):]) for f in sorted(glob.glob(W0+"examples/shader_graph/material_library/shaders/*.json"))[:4]]
index={"version":1,"hash":"00000000000000ab","mode":"shadowmask","rgbmRange":6.5,"settings":{"mode":"shadowmask"},"stats":{"pages":3},"pages":[{"width":300,"height":130,"lightmap":"a.png","mask":"b.png"},{"width":64,"height":64,"lightmap":"b.png"},{"width":37,"height":512,"lightmap":"c.png","mask":"../x.png"},{"width":10,"height":10,"lightmap":"c.png","mask":"zz.png"}]}
t=Path(tempfile.mkdtemp()); S=[]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; p.mkdir(parents=True)
    (p/"game.json").write_text(json.dumps({"name":"W","module":"actor","rules":"rules.json","maps":[{"name":"Map","file":"map.json"}]})); (p/"rules.json").write_text(json.dumps({"actor":{"tickRate":60,"maxPlayers":2,"mode":"deathmatch"}}))
    (p/"map.json").write_text(json.dumps({"players":[{"team":1},{"team":2}],"spawns":[[4,2,4],[8,2,4]],"colliders":[]}))
    if seed%4:
        d=p/"map.bake"; d.mkdir()
        (d/"lightmap.json").write_text(json.dumps(index) if seed%4<3 else "{"); (d/"a.png").write_bytes(pg[0]); (d/"b.png").write_bytes(pg[1]); (d/"c.png").write_bytes(pg[2])
    d=p/"fx/functions"; d.mkdir(parents=True); (d/"common.vfxfn.json").write_text(json.dumps(FN)); (d/"Bad.vfxfn.json").write_text("{}"); (d/"bad.vfxfn.json").write_text("{"); (d/"fx.vfxfn.json").write_text("{}"); (d/"no.json").write_text("{}")
    d=p/"fx/graphs"; d.mkdir(); (d/"g0.vfx.json").write_text(json.dumps(GR[2])); (d/"g1.vfx.json").write_text(json.dumps(GR[1]))
    d=p/"fx/gpu"; d.mkdir(); (d/"snow.gpu.json").write_text(GPU); (d/".gpu.json").write_text("{}")
    d=p/"shaders"; d.mkdir(); (d/"s0.json").write_text(json.dumps(SG[0])); (d/"bad.json").write_text("{"); (d/"x.txt").write_text("{")
    (p/"fx/e.json").write_text(json.dumps({"emitters":[{"texture":"soft","rate":3},{"texture":"soft","rate":3}]}))
    if seed%5==4: shutil.rmtree(p/"fx/gpu"); os.symlink("functions",p/"fx/gpu"); os.symlink("s0.json",p/"shaders/ln.json")
    S.append((p,Srv(b,p)))
W=set()
def files(p): return {str(f.relative_to(p)):f.read_bytes() for f in p.rglob("*") if f.is_file()}
def go(name,a):
    global n,bad
    r=[s.call(name,a) for p,s in S]; n+=1
    x,y=[json.dumps(v,ensure_ascii=False).replace(str(p),"") for v,(p,_) in zip(r,S)]
    k=name+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1
    if x!=y:
        words=r[0][0] and r[1][0]; bad+=not words
        if not words or (x,y) not in W:
            W.add((x,y)); j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if words else "DIFF",name,json.dumps(a)[:200],"\n OLD",x[max(0,j-80):j+200],"\n NEW",y[max(0,j-80):j+200])
    return r[0][1]

def opt(a,p,**k):
    for q,v in k.items():
        if R.random()<p: a[q]=c(v)
    return a
def lib(): return c(["common"]*5+["bad","mine","mine","none","fx","Bad","",5])
def fdef(): return c([FN]*3+[{},{"version":1,"functions":{}},{"version":2,"functions":FN["functions"]},5,{"version":1,"functions":{"q":{"inputs":[],"nodes":5}}}])
def fsrc(r): return c([r.get("source") if isinstance(r,dict) else None]*6+[None,"x",5])
def gsrc(a):
    return opt(a,1,**c([{"graph":GR+[{},5]},{"text":[json.dumps(g) for g in GR]+["{",5]},{"source":["g0","g1","none","fx",5]},{}]))
def gname(): return c(["snow"]*3+["new","new2","@routes","@routes","a b","",5])
def gtext(): return c([GPU]*4+[GPU+" ","{","{}",5,json.dumps({"version":1,"routes":[]}),json.dumps({"version":1,"routes":[]})])
def sname(): return c(["s0"]*4+["n1","n2","n3","bad","ln","a b","",5,"none"])
def sg(): return c(SG*3+[{},5,{"version":1},{**SG[0],"domain":"postfx"},{**SG[0],"domain":"particle"},{**SG[1],"nodes":[]}])
for i in range(N):
    k=R.random()
    if k<.03: go("fx_function_list",{}); go("fx_gpu_list",{}); go("shader_graph_list",{}); go("shader_graph_catalog",{})
    elif k<.08: go("fx_function_get",opt({},.95,library=[lib()]))
    elif k<.16:
        n0=lib(); r=go("fx_function_get",{"library":n0}); go("fx_function_set",opt(opt({"library":n0},.95,definition=[fdef()]),.5,expectedSource=[fsrc(r)]))
    elif k<.24: go("fx_function_import",opt(gsrc({"library":lib()}),.3,overwrite=[True,False,1]))
    elif k<.32: n0=lib(); r=go("fx_function_get",{"library":n0}); go("fx_function_export",opt(gsrc({"library":n0}),.4,expectedSource=[fsrc(r)]))
    elif k<.38: go("fx_gpu_read",opt({},.95,name=[gname()])); go("fx_gpu_validate",opt({"name":gname()},.95,text=[gtext()]))
    elif k<.48: n0=gname(); r=go("fx_gpu_read",{"name":n0}); go("fx_gpu_save",opt({"name":n0,"text":gtext()},.95,expectedSource=[fsrc(r)]))
    elif k<.54: go("shader_graph_get",{"name":sname()}); go("shader_graph_validate",{"graph":sg()})
    elif k<.6: go("shader_graph_create",opt({"name":sname()},.95,domain=["material","postfx","particle","zz",5]))
    elif k<.7:
        n0=sname(); r=go("shader_graph_get",{"name":n0}); e=r.get("graph") if isinstance(r,dict) else None
        if isinstance(e,dict) and R.random()<.5: e=dict(reversed(list(e.items())))
        go("shader_graph_set",opt({"name":n0,"graph":sg()},.9,expected=[e]*5+[None,{},5]))
    elif k<.8:
        n0=sname(); r=go("shader_graph_get",{"name":n0}); go("shader_graph_apply",opt({"name":n0},.6,target=["e","e","m1","no",5],emitter=[0,1,2,-1,"x"],scope=["game","map","zz"],expectedSource=[json.dumps(r.get("graph") if isinstance(r,dict) else 0,indent=2)]*2+["x"][:R.randint(0,1)]))
    elif k<.85: go("lightbake_get",{})
    elif k<.91: go("lightbake_set",opt({},.3,quality=["preview","high","zz"],mode=["indirect","subtractive","q"],texelsPerUnit=[2,1.5,0,-1,"x"],pageSize=[256,5,512],samples=[1,64,10**9],bounces=[0,3],aoDistance=[1.25],aoStrength=[.5,9],denoise=[True,False,1],directional=[True,5],padding=[2,99],maskSamples=[8],probeSpacing=[2.5,0],zz=[1])); go("lightbake_get",{})
    elif k<.915: go("undo",{})
    elif k<.99: go("lightbake_atlas_preview",opt({"page":c([0,1,2,3,0,1,2,4,-1,1.5,"x",None]),"hash":c(["00000000000000ab"]*9+["x"])},.97,channel=["lightmap","mask","lightmap","zz",5]))
    elif R.random()<.2: go("lightbake_clear",{})
go("save_map",{})
F=[files(p) for p,s in S]
if F[0]!=F[1]:
    d=[k for k in set(F[0])|set(F[1]) if F[0].get(k)!=F[1].get(k)]; print("FILES",len(d),d[:6]); 
print(seed,n,"calls",bad,"differ",round(time.time()-T0),"s",len(F[0]),"files",E if seed==1 else "")
