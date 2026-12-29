import re,sys,json,tempfile,random,time,os
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed=int(sys.argv[1]); R=random.Random(seed); N=int(sys.argv[2]); n=bad=0; E={}; T0=time.time(); c=R.choice
t=Path(tempfile.mkdtemp()); S=[]
rules={"actor":{"tickRate":60,"maxPlayers":2,"mode":"deathmatch"}}
if seed%4: rules["regionOwnership"]={} if seed%2 else {"residency":{"radius":3}}
if seed%3==0: rules["simulationLod"]={"enabled":True,"hotCells":2}
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; p.mkdir(parents=True)
    (p/"game.json").write_text(json.dumps({"name":"W","module":"actor","rules":"rules.json","maps":[{"name":"Map","file":"map.json"}]})); (p/"rules.json").write_text(json.dumps(rules))
    (p/"map.json").write_text(json.dumps({"players":[{"team":1},{"team":2}],"spawns":[[4,2,4],[8,2,4]],"colliders":[]}))
    if seed%5==1: (p/"world-saves").mkdir(); (p/"world-saves/zz").mkdir(); (p/"world-saves"/("0"*31+"a")).mkdir(); (p/"world-saves"/("0"*32)).mkdir()
    S.append((p,Srv(b,p)))
W=set()
def go(name,a):
    global n,bad
    r=[s.call(name,a) for p,s in S]; n+=1
    if name=="world_job_status":
        for _ in range(500):
            if all(x[1].get("state")!="running" for x in r): break
            time.sleep(.01); r=[s.call(name,a) for p,s in S]
    x,y=[json.dumps(v,ensure_ascii=False).replace(str(p),"") for v,(p,_) in zip(r,S)]
    k=name+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1
    if x!=y:
        words=r[0][0] and r[1][0]; bad+=not words
        if not words or (x,y) not in W:
            W.add((x,y)); j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if words else "DIFF",name,json.dumps(a)[:200],"\n OLD",x[max(0,j-80):j+200],"\n NEW",y[max(0,j-80):j+200])
    return r[0][1]
ids=["%032x"%i for i in (1,2,3)]
def d(*x): return c(["1","2","0","5"]) if R.random()<.85 else c(["1","2","0","007","5"]*2+["","x","-1","18446744073709551615","18446744073709551616","99999999999999999999999",4,None,*x])
def sv():
    k=c(["list","create","status","page","checkpoint","backups","retention_preview","retention_apply","fork"]); a={}
    if k!="list": a["world"]=c(ids*20+["0"*32,"A"*32,"1",5])
    if R.random()<.3: a["seed"]=c(["1"]*5+[d()])
    o=lambda key,v,p=.5: a.update({key:v}) if R.random()<p else 0
    if k=="page": o("after",d()); o("limit",d()); o("bootstrap",c([True,False,1])); o("expectedRevision",d())
    if k=="checkpoint": o("retainRevisions",d())
    if k=="backups": o("verify",c([True,False]))
    if k.startswith("ret"): o("keepPrevious",d("10001")); o("maxBytes",d())
    if k=="retention_apply": o("expectedGenerations",c([["1"],["2","1"],[],[1],["x"],5]),.9)
    if k=="fork": o("newWorld",c(ids+["q"]),.95); o("generation",d(),.9)
    return "world_save_"+k,a
cfgl=lambda:c([{},{"enabled":True,"hotCells":1,"warmCells":3,"warmTicks":4,"coldTicks":16},{"coldTicks":0},{"hotCells":20,"warmCells":1},{"zz":1},5,None])
cfgr=lambda:c([{},{"enabled":True,"radius":3,"maxTransitionsPerTick":2},{"radius":0},{"speed":1},{"enabled":True},{"enabled":1},None,"x"])
for i in range(N):
    k=R.random()
    if k<.45: go(*sv())
    elif k<.65:
        o,a=sv(); j=go("world_job_start",{"operation":c([o]*8+["world_save_zz","x",3]),"params":a if R.random()<.95 else 5})
        if R.random()<.2: go(*sv()); go("world_simulation_lod_set",{"config":{},"expected":{}})
        go("world_job_status",{} if R.random()<.5 else {"id":j.get("id","1")})
        if R.random()<.1: go(c(["world_job_cancel","world_job_release"]),{"id":d()})
        if j.get("id"): go("world_job_cancel",{"id":j["id"]}); go("world_job_release",{"id":j["id"]})
        go("world_job_status",{})
    elif k<.72: go("world_simulation_lod_validate",{"config":cfgl()}); go("world_region_residency_validate",{"config":cfgr()}); go("world_simulation_lod_get",{}); go("world_region_residency_get",{})
    elif k<.725:
        l,m=(("world_simulation_lod",cfgl) if R.random()<.5 else ("world_region_residency",cfgr)); g=go(l+"_get",{}); e={x:y for x,y in g.items() if x not in("authored","ownership","requiresRestart")}
        go(l+"_set",{"config":m(),"expected":e if R.random()<.8 else m()})
    elif k<.88: go("world_save_pool_status",{}); go("world_save_pool_stop",{"id":c(["1","x",5])}); go("world_save_pool_restart",{"id":"1","port":c([5,2000,70000])}); go("world_save_pool_start",{"world":c(ids+["x"]),"seed":d(),"minimumTick":c([0,-1,5,2**33]),"primary":c([2000,1]),"standby":2002})
    elif k<.93: go(c(["undo","redo"]),{})
    else: go("open_game",{"game":"no"}) if R.random()<.1 else go("rules_get",{})
f=[{str(q.relative_to(p)):(q.stat().st_size if "world-saves" in str(q) else q.read_text()) for q in p.rglob("*") if q.is_file() and "log" not in q.name} for p,_ in S]
if f[0]!=f[1]: bad+=1; print("DIFF files",[k for k in set(f[0])|set(f[1]) if f[0].get(k)!=f[1].get(k)][:9])
print(n,"calls",bad,"differ",len(f[0]),"files",dict(sorted(E.items())),round(time.time()-T0),"s")
