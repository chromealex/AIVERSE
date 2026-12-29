# mk112.py SEED CALLS: AI, mechanics, pulse; old against new
import sys,json,tempfile,shutil,random,time,copy,os
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
R=random.Random(int(sys.argv[1])); N=int(sys.argv[2]); n=bad=0; E={}; T0=time.time(); c=R.choice
t=Path(tempfile.mkdtemp()); S=[]; X=Path("@OLD@/examples/native/universal_ai")
rep={"schema":1,"order":"ABBA","setting":"shadows","a":"high","b":"off","confidence":"descriptive","sameObservedRoute":True,"runs":[{"file":"i","variant":v,"summary":{"frames":32,"p95Ms":ms,"gpuSamples":0}} for v,ms in zip("ABBA",[24,21,20,23])]}
(t/"r.json").write_text(json.dumps(rep))
if R.random()<.7: os.environ.update(NEMI_PULSE_EXPERIMENT=str(t/"r.json"))
if R.random()<.5: os.environ.update(NEMI_PULSE_CAPTURE=str(t/"r.json"))
base=json.loads(open(X/"ai/waypoints.json").read()); mod=json.loads(open(X/"ai-models/waypoints.json").read()); tr=json.loads(open(X/"training/waypoints.json").read())
RULES={"types":{"archer":{"name":"Лучник","health":{"max":100},"move":{"speed":3},"weapons":[{"id":"bow","range":5,"damage":5,"cooldown":1}]},"wolf":{"name":"Волк","health":{"max":40},"move":{"speed":4}},"wall":{"collider":True}}}
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; (p/"maps").mkdir(parents=True); (p/"ai").mkdir()
    (p/"game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/map.json"}]}'); (p/"rules.json").write_text(json.dumps(RULES,ensure_ascii=False))
    ents=[{"type":"archer","x":3,"z":4,"id":"a1"},{"type":"wolf","x":5,"z":4},{"type":"wall","x":7,"z":4,"id":"w"},{"type":"wolf","x":8,"z":4,"id":"q","components":{"Chronos":{},"other":{"z":1}}},{"type":"wolf","x":9,"z":4,"id":"n","components":{"Fold":None,"Nexus":{"zz":1}}},{"type":"wolf","x":9,"z":6,"id":"l","components":[1]}]
    (p/"maps/map.json").write_text(json.dumps({"size":[24,16],"entities":ents,"lights":[{"x":1,"z":1,"type":"point","entityId":"L"}]}))
    shutil.copy(X/"ai/waypoints.json",p/"ai/way.json"); (p/"ai/bad.json").write_text('{"schema":1'); (p/"ai/x y.json").write_text("{}"); (p/"ai/big.json").write_text(" "*300000); (p/"ai/dir.json").mkdir(); (p/"ai/link.json").symlink_to(p/"ai/way.json")
    S.append((p,Srv(b,p)))
W=set()
def files(p): return {str(z.relative_to(p)):z.read_bytes() for z in p.rglob("*") if z.is_file() and "cache" not in str(z.relative_to(p)) and ".nemi" not in str(z.relative_to(p))}
def go(name,a):
    global n,bad
    r=[s.call(name,a) for p,s in S]; n+=1
    x,y=[json.dumps(q,ensure_ascii=False).replace(str(p),"") for q,(p,_) in zip(r,S)]
    k=name+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1; d=[]
    if name.endswith(("set","apply","step")): F=[files(p) for p,_ in S]; d=[k for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)]
    if x!=y or d:
        both=r[0][0] and r[1][0] and not d
        if both and (x,y) in W: return r[0][1]
        W.add((x,y)); bad+=not both
        j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if both else "DIFF",name,json.dumps(a)[:300],"\n OLD",x[max(0,j-60):j+200],"\n NEW",y[max(0,j-60):j+200],d[:3])
    return r[0][1]
(print(go("map_open",{"map":"maps/map.json"})) if R.random()<.0 else 0)
cat=go("mechanic_list",{})["mechanics"]; ids=[m["componentId"] for m in cat]; go("mechanic_blocks",{}); go("ai_graph_catalog",{}); go("mechanic_list",{"a":1})
lt=go("ai_graph_list",{})["projectLifetime"]; seen={}; ver=[None]; ent=["entity:0","entity:3","entity:1","entity:3","entity:2","entity:0","entity:4","entity:5","light:L","entity:99","",5]
und=[None]; T=["Лучник замедляет врагов на 30% на 4 секунды при попадании","раз в 20 секунд призывает двух волков","варит суп","The archer slows enemies by 30 % for 4 seconds on a hit","Лучник отравляет врага на 5 урона","wolf heals allies by 10 every 3 seconds","при смерти взрывается","оглушает на 2 секунды"]
def graph():
    g=copy.deepcopy(base); d=c(g["definitions"]); 
    if d.get("actions"): c(d["actions"])["cost"]=R.randint(0,5)
    if R.random()<.2: g["schema"]=c([1,2]); 
    if R.random()<.1: g["zz"]=1
    return g
def model():
    m=copy.deepcopy(mod)
    if R.random()<.3: m[c(list(m))]=c([1,"q",[]])
    return m
for i in range(N):
    k=R.random()
    if k<.06: go("ai_graph_list",{}); go("ai_model_list",{})
    elif k<.14:
        m=c(["way","bad","x y","big","dir","link","n1","n2","","no","a"*65]); o=go("ai_graph_get",{"name":m})
        if isinstance(o,dict) and "original" in o: seen[m]=o["original"]
        m=c(["m1","m2","no"]); o=go("ai_model_get",{"name":m})
        if isinstance(o,dict) and "original" in o: seen["/"+m]=o["original"]
    elif k<.2: go("ai_graph_validate",c([{"graph":graph()},{"text":json.dumps(graph(),indent=2)},{},{"text":"{"},{"text":5},{"graph":base,"text":"{}"},{"graph":[]},{"text":" "*262145},{"text":'{"schema":1,"schema":1}'}]))
    elif k<.24: go("ai_model_validate",{"model":c([model(),model(),[],None])})
    elif k<.36:
        m=c(["way","n1","n1","n2","bad","dir","link","x y"]); p={"name":m,"expected":seen.get(m) if R.random()<.85 else c([None,{},base,5]),"expectedProjectLifetime":lt if R.random()<.95 else c(["0",1])}
        g=graph(); p.update(c([{"graph":g},{"graph":g},{"text":json.dumps(g)},{}]) if R.random()<.95 else {"graph":g,"text":""})
        if R.random()<.03: del p["expected"]
        o=go("ai_graph_set",p)
        if isinstance(o,dict) and "original" in o: seen[m]=o["original"]
    elif k<.44:
        m=c(["m1","m2","x y"]); p={"name":m,"model":model(),"expected":seen.get("/"+m) if R.random()<.85 else c([None,{},5]),"expectedProjectLifetime":lt,"confirmed":R.random()<.9}
        if R.random()<.05: p["zz"]=1
        if R.random()<.05: p["name"]=4
        o=go("ai_model_set",p)
        if isinstance(o,dict) and "original" in o: seen["/"+m]=o["original"]
    elif k<.48: go("ai_policy_train",c([{**{k:tr[k] for k in tr if k in("model","dataset")},"epochs":c([1,8,17]),"rate":c([1,10,0])},{"model":model(),"dataset":tr.get("dataset",tr),"epochs":8,"rate":10}]))
    elif k<.55:
        r=[s.call("ai_graph_history_status",{})[1] for _,s in S]; n+=1
        q=[{k:v for k,v in z.items() if k not in("version",)} for z in r]
        if q[0]!=q[1]: bad+=1; print("DIFF status",q)
        d=c(["undo","redo","undo","zz"]); z={"direction":d,"expectedProjectLifetime":lt,"confirmed":R.random()<.9}
        w=R.random()<.9; r=[s.call("ai_graph_history_step",{**z,"expectedVersion":(v.get("version") or "x") if w else "old"}) for (_,s),v in zip(S,r)]; n+=1
        q=[(a,{k:v for k,v in b.items() if k!="version"} if isinstance(b,dict) else b) for a,b in r]; E["step "+str(r[0][0])]=E.get("step "+str(r[0][0]),0)+1
        if q[0]!=q[1]: bad+=1; print("DIFF step",z,q)
    elif k<.63: go("mechanic_get",{"entityId":c(ent),"componentId":c(ids+["zz"])} if R.random()<.95 else {"entityId":"entity:0"})
    elif k<.8:
        e=c(ent[:8]+["entity:0","entity:1","entity:3"]); m=c(ids[:4]+["Chronos"]); o=go("mechanic_get",{"entityId":e,"componentId":m}); f=next(x for x in cat if x["componentId"]==m)["fields"]
        p={"entityId":e,"componentId":m,"map":o.get("map","m") if isinstance(o,dict) else "", "revision":o.get("revision","0") if isinstance(o,dict) else ""}
        if R.random()<.25: p["remove"]=c([True,True,True,False,1])
        if R.random()<(.05 if p.get("remove") else .97):
            q={}
            for _ in range(R.randint(0,3)): h=c(list(f)); q[h]=c([f[h]["maximum"]+1,1.5,"a"] if R.random()<.05 else [f[h]["minimum"],f[h]["maximum"],R.randint(f[h]["minimum"],f[h]["maximum"])])
            if R.random()<.04: q["zz"]=1
            p["patch"]=q
        if R.random()<.05: p["revision"]="1"
        if R.random()<.03: p["zz"]="1"
        go("mechanic_set",p); go("map_get",{}) if i%5==0 else 0
        if R.random()<.2: go(c(["undo","redo","map_undo"]),{})
    elif k<.88:
        p={"text":". ".join(R.sample(T,R.randint(1,3)))} if R.random()<.7 else {"parts":[{"effect":c(["stun","slow","heal","poison","summon","zz"]),"trigger":c(["hit","pulse","always","death"]),"type":c(["archer","wolf","dragon"]),**c([{},{"seconds":3},{"percent":20},{"other":"wolf"}])} for _ in range(R.randint(0,2))]}
        if R.random()<.4: p["type"]=c(["archer","wolf","zz"])
        if R.random()<.05: p["parts"]=[]
        if R.random()<.3: p["seed"]=c([0,7])
        go("mechanic_compose",p)
        if R.random()<.6:
            if R.random()<.5: p["force"]=True
            o=go("mechanic_apply",p)
            if isinstance(o,dict) and o.get("saved"): und[0]=o["changes"]
    elif k<.93:
        go("mechanic_apply",{"undo":und[0] if und[0] and R.random()<.8 else c([[],[{}],5])}); go("rules_get",{"path":""})
    else: go(c(["pulse_summary","pulse_frame","pulse_experiment_report","pulse_compare","pulse_survey_report","pulse_hotspots"]),c([{},{},{"fps":c([1,1000,1001,0,1.5])},{"frame":c([0,18446744073709551615,-1])},{"zz":1}]))
F=[files(p) for p,_ in S]; print("files differ",[k for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)][:5])
print(n,"calls",bad,"differ",dict(sorted(E.items())),round(time.time()-T0),"s")
