# mk109.py SEED CALLS [x]: liquids, soft ground, scenery, stand-ins, old against new
import sys,json,tempfile,shutil,random,time
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
R=random.Random(int(sys.argv[1])); N=int(sys.argv[2]); n=bad=0; E={}; T0=time.time()
t=Path(tempfile.mkdtemp()); S=[]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; shutil.copytree("@OLD@/demos/liqua-pools",p); shutil.copy("@OLD@/tests/modeling/stand.glb",p/"stand.glb")
    (p/"tri.obj").write_text("v 0 0 0\nv 1 0 0\nv 0 1 0\nv 0 0 1\nf 1 2 3\nf 1 2 4\nf 2 3 4\nf 1 3 4\n"); S.append((p,Srv(b,p)))
def files(p): return {str(z.relative_to(p)):z.read_bytes() for z in p.rglob("*") if z.is_file() and "strata-cooked" not in str(z) and ".nemi" not in str(z.relative_to(p))}
def go(name,a):
    global n,bad
    q=[]; 
    r=[s.call(name,a) for p,s in S]; n+=1
    x,y=[json.dumps(q,ensure_ascii=False).replace(str(p),"") for q,(p,_) in zip(r,S)]
    d=[]
    if not name.endswith(("preview","get","list","analyze")) or n%10==0:
        F=[files(p) for p,_ in S]; d=[k for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)]
    if r[0][0]: E.setdefault(name+json.dumps(r[0][1],ensure_ascii=False)[:120],0)
    else: E[name+" ok"]=E.get(name+" ok",0)+1
    if x!=y or d:
        bad+=1
        if bad<9:
            j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print(name,json.dumps(a)[:300],"\n OLD",x[max(0,j-60):j+200],"\n NEW",y[max(0,j-60):j+200],"\n FILES",d[:5])
    return r[0][1]
c=R.choice
maps=["maps/pools.json","maps/open.json","maps/lake.json","maps/slope.json"]
types=list(json.load(open(S[0][0]/"rules.json")).get("types",{"zz":0}))
def v3(lo,hi): return [round(R.uniform(lo,hi),c([0,1,2,5])) for _ in range(3)]
def vol():
    v={"id":c(["a","b","pool","oil"]),"box":{"lo":[0,0,0],"hi":c([[.8,.6,.4],[1,1,1],[.5,.5,.5],[0,1,1]])},"materials":c([[{"preset":"water"}],[{"preset":c(["oil","honey","mud","lava","x"]),"coolRate":.3}],[{"preset":"water"},{"preset":"lava"}]]),"fills":[{"lo":[0,0,0],"hi":[.3,.3,.4]}]}
    if R.random()<.3: v["emitters"]=[{"position":[.4,.4,.2],"velocity":v3(-1,1),"radius":.05}]
    if R.random()<.2: v["drains"]=[{"lo":[.2,0,0],"hi":[.3,.1,.1]}]
    if R.random()<.2: v["bounds"]="open"; 
    if R.random()<.1: v["limit"]={"lo":[-1.23456,-1,-1],"hi":[3,3,3]}
    if R.random()<.15: v["bounds"]="open"; v.pop("fills"); v["zone"]={"radius":1.5,"depth":.5,"center":[1,1],"level":.33333}
    if R.random()<.2: v["render"]={"surface":c(["mesh","splats"]),"resolution":c(["full","half"])}
    if R.random()<.1: v["solver"]=c(["flip","apic","pbf"])
    return v
def lat():
    l={"size":c([[4,4,4],[8,3,5],[32,32,33],[0,1,1],[4,4]]),"source":c([[1,1,1],[2,2,2],[9,9,9],[1.5,1,1]])}
    for k,vs in (("probe",[[0,0,0],[3,2,2]]),("steps",[0,3,300,"a"]),("omega",[.5,1,0,2]),("solid",[[[0,0,0]],[[0,0,0],[0,0,0]],[[1,1,1]],3]),("density",[1.2,3,.5]),("smoke",[.4,2,"x"])):
        if R.random()<.35: l[k]=c(vs)
    return l
def ground():
    g={"fields":[{"at":[0,0,0],"size":[4,3],"is":c(["snow","mud","sand","clay","zz"]),"depth":.4,"cell":c([.1,.2])} for _ in range(c([1,1,2]))],"loads":{}}
    if R.random()<.3: g["fields"][0]["bodies"]=[{"is":"jelly","at":[1,0,1],"size":[.5,.5,.5],"cells":[2,2,2]}]
    if R.random()<.4: g["loads"][c(types+["ghost"])]={"kind":c(["feet","wheels","tracks","belly"]),"mass":c([80,2000]),"width":.3,"length":.5}
    return g
def scene():
    s={"version":1,"instances":[{"id":f"i{k}","model":c(["stand.glb","tri.obj","tri.obj","none.glb"]) if R.random()<.3 else "tri.obj","position":[k,0,0]} for k in range(R.randrange(0,4))]}
    if R.random()<.3: s["strata"]={"enabled":c([True,False]),"select":c(["all","auto"])}
    if R.random()<.15: s["hlod"]={"enabled":True}
    if R.random()<.1: s["zz"]=1
    return s
go("map_open",{"file":c(maps)})
prox=0
for _ in range(N):
    if time.time()-T0>85: break
    o=c("lset lset lset lget llist ldel lprev lprev lat lat gmat gprev gprev gset undo redo open strata sma cat ana pol val sget sset sset inst inst smode smode bud pa pb pl raw".split()); a={}
    ex=lambda k,vs,q=.4: a.__setitem__(k,c(vs)) if R.random()<q else None
    if o=="lset": go("liqua_set",{"volume":vol()} if R.random()<.97 else {})
    elif o=="lget": go("liqua_get",{"id":c(["a","b","pool","zz","lake"])})
    elif o=="llist": go("liqua_list",{})
    elif o=="ldel": go("liqua_delete",{"id":c(["a","b","pool","zz"])})
    elif o=="lprev":
        if R.random()<.5: a["volume"]=vol()
        else: a["id"]=c(["a","b","pool","oil","zz"])
        ex("solver",["flip","apic","pbf","zz"],.4); a["seconds"]=c([0,.1,.25,.5,11,-1]) ; go("liqua_preview",a)
    elif o=="lat": a["lattice"]=lat(); ex("id",["a"],.05); go("liqua_preview",a)
    elif o=="gmat": go("ground_materials",{}); go("liqua_presets",{})
    elif o=="gprev": ex("ground",[ground()],.8); ex("field",[0,1,5],.3); ex("type",types+["ghost"],.3); ex("path",[[[0,0],[1,1.234567]],[[1,1]],[[1]],[[0,0],[2,2],[3,1]],[[0,0],[9000,1]]],.6); ex("times",[1,2,3]); ex("seconds",[0,1.5,2]); go("ground_preview",a)
    elif o=="gset": ex("ground",[ground()],.8); go("ground_set",a)
    elif o in("undo","redo"): go(o,{})
    elif o=="open": go("map_open",{"file":c(maps)})
    elif o=="strata": go("strata_capabilities",{})
    elif o=="sma": go("strata_model_analyze",{"model":c(["stand.glb","tri.obj","../x","none.glb"])})
    elif o=="cat": go("geometry_catalog",{})
    elif o=="ana": a["model"]=c(["stand.glb","tri.obj","no.obj"]); ex("platform",["desktop","mobile","web","zz"]); ex("context",["largeStatic","crowd","interior","scenery","zz"]); go("geometry_analyze",a)
    elif o=="pol": go("geometry_policy_set",{"type":c(types+["a.b"]),"policy":c([{"clusters":True},{"occlusion":True,"errorPixels":2},{"zz":1},{}])})
    elif o=="val": go("geometry_scene_validate",{"scene":scene()})
    elif o=="sget": go("geometry_scene_get",{})
    elif o=="sset": go("geometry_scene_set",{"scene":scene()})
    elif o=="inst": ex("scope",["project","document","zz"]); go("geometry_instances_list",a)
    elif o=="smode": a={"id":c(["i0","i1","i2","q"]),"mode":c(["auto","strata","lod","zz"])}; ex("scope",["project","document"]); ex("expectedFile",["geometry.json","x"],.2); go("geometry_strata_set",a)
    elif o=="bud": a={"vertexBudgetMB":c([0,1,16,.5,2000,"a"])}; ex("id",["i0"],.1); go("geometry_strata_set",a)
    elif o=="pa": a["model"]=c(["stand.glb","tri.obj","no"]); ex("mode",["plane","box"]); ex("axis",["x","y","z","auto"]); ex("resolution",[16,32,64]); ex("fit",["auto","full","trim"]); go("geometry_proxy_analyze",a)
    elif o=="pb": prox+=1; a={"model":"tri.obj","target":c([f"far/p{prox}.glb",f"p{prox}.glb","p1.glb","p.obj","../q.glb"])}; ex("expectedDigest",["00"],.2); ex("resolution",[16,32]); go("geometry_proxy_bake",a)
    elif o=="pl": go("geometry_proxy_lod",{"type":c(types),"source":c(["tri.obj","stand.glb"]),"model":c(["p1.glb","p2.glb","tri.obj"]),"distance":c([10,30,-1,"a",60])})
    elif o=="raw": go("rules_set",{"path":f"types.{c(types)}.view","value":{"model":c(["tri.obj","stand.glb"])}})
    if _%25==24: go("map_get",{})
for _,s in S: s.end()
shutil.rmtree(t); print(n,"calls",bad,"differ")
if len(sys.argv)>3: print(*sorted(f"{k} {v or ''}" for k,v in E.items()),sep="\n")
