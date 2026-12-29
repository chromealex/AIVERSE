# mk113.py SEED CALLS: objects of a scene, transmute; old against new
import re,sys,json,tempfile,shutil,random,time,copy
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed=int(sys.argv[1]); R=random.Random(seed); N=int(sys.argv[2]); n=bad=0; E={}; T0=time.time(); c=R.choice
t=Path(tempfile.mkdtemp()); S=[]; world=seed%2==0
ents=[{"type":"a","pos":[3,4],"id":"e1","facing":90},{"type":"a","pos":[5.25,4.125]},{"type":"wall","pos":[7,4],"id":"w","displayName":"Стена"},{"type":"a","pos":[8,4],"id":"q","components":{"Transform":{"y":1.2345678,"yaw":30},"StaticModel":{"asset":"m.glb"}}},
 {"type":"zz","pos":[9,4],"id":"n","components":{"Transform":{"y":1,"rotation":[10,20,30.5],"scale":[1,2,3]},"NereidWater":{}}},{"type":"a","pos":[9,6],"id":"l","components":{"Transform":{"y":"bad"}}},{"type":"a","pos":[2,6],"id":"t","components":{"Transform":{},"TransmuteBody":{"massKg":2},"NereidWater":{}}},{"type":"a","pos":[2,7],"facing":"x","components":{"TransmuteBody":{"zz":2}}},{"type":"a","pos":[2,8],"components":[3]}]
lights=[{"x":1,"z":1,"type":"point","entityId":"L"},{"pos":[4,5],"x":9,"height":2,"color":[1,1,1],"name":"Лампа"},{"x":2.5,"z":"q","radius":3},7]
m={"size":[24,16],"entities":ents,"lights":lights}
if world: m={"type":"world","worldSpace":True,"space":"world","lights":lights[:3],"colliders":[{"min":[0,0,0],"max":[1,2,3]},{"min":[0,0,0],"max":[1,-2,3]},{"center":[1,2,3],"half":[.5,1,2],"yaw":.25},{"min":[-5,0,-5],"max":[5,1.5,5],"ledge":True}],"spawns":[[1,2,3],[4.5,0,2],["x",0,1]]}
if seed%4==0: m["colliders"].pop(1); m["spawns"].pop(); m["lights"].pop(); m["colliders"][0]["max"]=[9,1,9]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"
    if world:
        shutil.copytree(next(q for q in [Path("@OLD@/games/templates/fps"),Path("@OLD@/games/fps"),Path("@OLD@/games/arena")] if q.exists()),p) if False else (p/"maps").mkdir(parents=True)
        (p/"game.json").write_text('{"module":"fps","rules":"rules.json","maps":[{"file":"maps/map.json"}]}')
    else:
        (p/"maps").mkdir(parents=True); (p/"game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/map.json"}]}')
    (p/"rules.json").write_text(json.dumps({"types":{"a":{"health":{"max":5}},"wall":{"collider":True}}})); (p/"maps/map.json").write_text(json.dumps(m)); S.append((p,Srv(b,p)))
W=set()
def go(name,a):
    global n,bad
    r=[s.call(name,a) for p,s in S]; n+=1
    x,y=[json.dumps(q,ensure_ascii=False).replace(str(p),"") for q,(p,_) in zip(r,S)]
    import re
    x,y=[re.sub(r"light-\d+-\d+","ID",v) for v in (x,y)]
    k=name+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1
    if x!=y:
        both=r[0][0] and r[1][0]
        if both and (x,y) in W: return r[0][1],r[1][1]
        W.add((x,y)); bad+=not both
        j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if both else "DIFF",name,json.dumps(a)[:300],"\n OLD",x[max(0,j-80):j+200],"\n NEW",y[max(0,j-80):j+200])
    return r[0][1],r[1][1]
def both(name,a0,a1):
    global n,bad
    r=[s.call(name,a) for (p,s),a in zip(S,(a0,a1))]; n+=1; k=name+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1
    if re.sub(r"light-\d+-\d+","ID",json.dumps(r[0]))!=re.sub(r"light-\d+-\d+","ID",json.dumps(r[1])): bad+=1; print("DIFF",name,json.dumps(a0)[:300],"\n OLD",json.dumps(r[0])[:400],"\n NEW",json.dumps(r[1])[:400])
num=lambda: c([0,1,-2,3.5,10,1.23456789,R.uniform(-20,20),1e7,2000000,-1500])
v3=lambda: [num() if R.random()<.9 else c(["a",None]) for _ in range(3 if R.random()<.93 else c([2,4]))]
print(json.dumps(go("scene_entity_list",{})[0])[:300] if seed<3 else "")
for i in range(N):
    o=go("scene_entity_list",{}); L=[x["entities"] if "entities" in x else [] for x in o]
    if len(L[0])!=len(L[1]) or not L[0]: print("list",len(L[0]),len(L[1])); break
    j=R.randrange(len(L[0])); e=[l[j] for l in L]; k=R.random(); id=[x["entityId"] for x in e]
    if k<.08: both("scene_entity_get",{"entityId":id[0]},{"entityId":id[1]}); go("scene_entity_get",c([{"entityId":"no"},{"entityId":4},{}]))
    elif k<.6:
        comp=c([x["id"] for x in e[0]["components"]] or ["Transform"]) if R.random()<.95 else c(["zz","Gameplay"])
        q={"Transform":lambda:c([{"position":v3()},{"position":v3()},{"rotationY":num()},{"scale":v3()},{"position":v3(),"rotationY":num()},{"position":v3(),"scale":[1,2,1]},{"uniformScale":2},{"position":e[0]["components"][0]["data"].get("position") if e[0]["components"] else 1}]),
           "Light":lambda:c([{"radius":num()},{"intensity":num(),"color":[1,.5,c([0,2])]},{"type":c(["spot","point","sun"])},{"bake":c(["mixed","baked","q"]),"electric":c([True,1])},{"nightOnly":False},{"zz":1}]),
           "SpawnPoint":lambda:{"position":v3()},"Renderable":lambda:{"type":"q"}}.get(comp,lambda:c([{"min":v3(),"max":v3()},{"min":[0,0,0],"max":[num(),4,5]},{"center":v3()},{"min":v3()}]))()
        if R.random()<.04: q=c([{},[],None,5])
        if R.random()<.04: q={**q,"zz":1} if isinstance(q,dict) else q
        both("scene_component_set",{"entityId":id[0],"componentId":comp,"patch":q},{"entityId":id[1],"componentId":comp,"patch":q})
    elif k<.68 and len(L[0])<14: go("scene_light_create",c([{},{"name":"n"},{"name":5},{"position":v3()},{"position":[1,2,3],"light":{"radius":5}},{"light":{"color":[1,0,0],"type":"spot"}},{"light":{"zz":1}},{"light":{}},{"name":"q"*129}]))
    elif k<.72: both("scene_light_delete",{"entityId":id[0]},{"entityId":id[1]})
    elif k<.8: go("scene_render_lighting_get",{}); go("scene_render_lighting_set",{"patch":c([{},{"zz":1},{"enabled":True},{"hybridAo":{"mode":"auto"}},{"hybridAo":{"radius":R.choice([1,3])}},{"mode":"q"},5])})
    elif k<.95:
        o=[s.call("transmute_get",{"entityId":x})[1] for (_,s),x in zip(S,id)]; n+=1
        if json.dumps(o[0])!=json.dumps(o[1]): bad+=1; print("DIFF tget",o)
        p={"map":o[0].get("map","m"),"revision":o[0].get("revision","1")}
        p.update(c([{"remove":True},{"patch":{"massKg":c([1,2,3.5,0,20000,"a"])}},{"patch":{"massKg":5,"minMassKg":4,"send":True}},{"patch":{"credits":c([4,-1,1.5]),"allowCopy":c([True,1])}},{"patch":{}},{"patch":{"zz":1}},{},{"remove":1},{"remove":False,"patch":{"cost":3}},{"zz":2}]))
        if R.random()<.05: p["revision"]="1"
        both("transmute_set",{**p,"entityId":id[0]},{**p,"entityId":id[1]})
    else: go(c(["undo","redo"]),{})
    if i%4==0:
        r=[json.loads(json.dumps(s.call("map_get",{})[1])) for _,s in S]
        f=lambda z:re.sub(r"light-\d+-\d+","ID",json.dumps([{k:v for k,v in l.items() if k!="entityId"} if isinstance(l,dict) else l for l in (z.get("lights") or [])] if isinstance(z,dict) else 0)+json.dumps({k:v for k,v in z.items() if k!="lights"} if isinstance(z,dict) else z))
        if f(r[0])!=f(r[1]): bad+=1; print("DIFF map",i); j=next(i for i,(u,v) in enumerate(zip(f(r[0]),f(r[1]))) if u!=v); print(f(r[0])[j-80:j+100],"\n",f(r[1])[j-80:j+100]); break
print(n,"calls",bad,"differ",dict(sorted(E.items())),round(time.time()-T0),"s")
