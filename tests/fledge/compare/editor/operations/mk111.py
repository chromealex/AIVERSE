# mk111.py SEED CALLS: animations, old against new
import sys,json,tempfile,shutil,random,time,copy
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
R=random.Random(int(sys.argv[1])); N=int(sys.argv[2]); n=bad=0; E={}; T0=time.time(); c=R.choice
t=Path(tempfile.mkdtemp()); S=[]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; shutil.copytree("@OLD@/demos/liqua-pools",p); shutil.copy("@WORK@/man.glb",p/"man.glb")
    (p/"animations").mkdir(); (p/"animations/bad.json").write_text("["*70+"]"*70); (p/"animations/list.json").write_text("[1]"); (p/"animations/deep.json").write_text('{"a":'+"["*65+"]"*65+"}")
    (p/"animations/note.json").write_text('// hi\n{"nodes":[{"id":"bind","kind":"bind"}],"output":"bind","x":1.50}'); q=json.load(open(p/"rules.json")); q.setdefault("types",{})["man"]={**next(iter(q["types"].values()),{}),"view":{"model":"man.glb"}}; json.dump(q,open(p/"rules.json","w")); S.append((p,Srv(b,p)))
W=set()
def files(p): return {str(z.relative_to(p)):z.read_bytes() for z in p.rglob("*") if z.is_file() and ".nemi" not in str(z.relative_to(p))}
def go(name,a):
    global n,bad
    r=[s.call(name,a) for p,s in S]; n+=1
    x,y=[json.dumps(q,ensure_ascii=False).replace(str(p),"") for q,(p,_) in zip(r,S)]
    k=name+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1; d=[]
    if name.endswith(("set","save","apply")): F=[files(p) for p,_ in S]; d=[k for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)]
    if x!=y or d:
        both=r[0][0] and r[1][0] and not d
        if both and (x,y) in W: return r[0][1]
        W.add((x,y)); bad+=not both
        j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if both else "DIFF",name,json.dumps(a)[:400],"\n OLD",x[max(0,j-60):j+200],"\n NEW",y[max(0,j-60):j+200],d[:3])
    return r[0][1]
G=json.loads(json.dumps(go("animation_graph_edit",{"action":"new"})))["graph"]; G["model"]="man.glb"; draft=G; revs={}; docs={}
P=[c for c in []]; tok={"graph":1,"rig":1}
ids=["bind","a","b","c","d","e","run","s","t","zz",""]
names=["one","two","note","bad","list","deep","x y","","none"]
info=go("animation_model_info",{"model":"man.glb"}); nodes=info["nodes"]; types=list(json.load(open(S[0][0]/"rules.json")).get("types",{"zz":0}))
av=go("animation_avatar_suggest",{"model":"man.glb","includeNodes":True})["document"]
track=go("animation_root_motion_generate",{"model":"man.glb","clip":"Walk","root":nodes[0]})["document"]
rag=go("animation_ragdoll_generate",{"profile":av}); rag=rag.get("document",{"bodies":[],"joints":[]})
mont={"model":"man.glb","slot":"U","sections":[{"name":"s","clip":"Walk","begin":0,"end":.5,"notifies":[{"time":.2,"name":"n"}]}]}
A={"avatar":av,"root_motion":track,"ragdoll":rag,"montage":mont}
def edit():
    a=c(["add"]*6+["connect"]*3+["remove","rename","addUnit","addUnit","addContacts","addSubgraph","setSubgraph","setSubgraph","renameState","removeState","zz","new"])
    p={"action":a,"graph":draft,"id":c(ids)}
    if draft.get("graphs") and R.random()<.4 or R.random()<.04: p["scope"]=c(list(draft.get("graphs",{}))+["no"])
    if a in("add","addUnit"): p["kind"]=c(["clip","blend","additive","rig","rig","stack","twoBoneIK","subgraph","motionMatching","native","zz"] if a=="add" else ["transform","copy","aim","twoBoneIK","limit","fullBodyIK","fullBodyIK","surfaceLocomotion","q"])
    if a=="connect": p.update(source=c(ids),port=c(["a","b","input","q"]))
    if a in("rename","addSubgraph","setSubgraph","renameState"): p["name"]=c(ids+["g1","g2","g1","g2"])
    if a=="addContacts": p["index"]=c([0,0,1,2,-1])
    if a in("addUnit","addContacts"):
        r=[x["id"] for x in draft.get("nodes",[]) if x.get("kind")=="rig"]; p["id"]=c(r) if r else "a"
    if a=="setSubgraph":
        r=[x["id"] for x in draft.get("nodes",[]) if x.get("kind")=="subgraph"]; p["id"]=c(r) if r else "a"
    return p
for i in range(N):
    k=R.random()
    if k<.45:
        p=edit(); o=go("animation_graph_edit",p)
        if isinstance(o,dict) and "graph" in o and p["action"]!="new": draft=o["graph"]
        if len(json.dumps(draft))>9000: draft=copy.deepcopy(G)
        if R.random()<.05: draft.setdefault("states",[{"id":"s","output":"bind","transitions":[{"to":"t"}]},{"id":"t","output":"bind"}])
    elif k<.50: go("animation_graph_list",{})
    elif k<.58:
        m=c(names); o=go("animation_graph_get",{"name":m})
        if "revision" in o: revs[m]=o
    elif k<.62: go("animation_graph_validate",{"graph":c([draft,G,{},{"model":"no.glb"}])})
    elif k<.72:
        m=c(names); p={"name":m,"graph":c([draft,draft,G,{"nodes":[]}])}
        if m in revs and R.random()<.8: p.update(c([{"expected":revs[m]["graph"]},{"expectedRevision":revs[m]["revision"]}]))
        elif R.random()<.2: p.update(c([{"expected":{}},{"expectedRevision":"x"}]))
        o=go("animation_graph_set",p)
        if "revision" in o: revs[m]=o
    elif k<.75: go("animation_graph_apply",{"name":c(names),"target":c(["man","man","man"]+types+["zz"]),**c([{},{},{"expectedModel":"man.glb"},{"expectedRevision":"q"}])})
    elif k<.78: go("animation_asset_list",{"kind":c(list(A)+["zz"])})
    elif k<.84:
        q=(c(list(A)+["zz"]),c(["one","two","x y","no"])); o=go("animation_asset_get",{"kind":q[0],"name":q[1]})
        if "revision" in o: docs[q]=o
    elif k<.91:
        q=(c(list(A)),c(["one","two","x y"])); d=copy.deepcopy(A[c([q[0],q[0],q[0],c(list(A))])]); d["note"]=R.randint(0,3)
        p={"kind":q[0],"name":q[1],"document":d}
        if q in docs and R.random()<.8: p.update(c([{"expected":docs[q]["document"]},{"expectedRevision":docs[q]["revision"]}]))
        o=go("animation_asset_save",p)
        if "revision" in o: docs[q]=o
    elif k<.93: go("animation_avatar_validate",{"document":c([av,{},{**av,"model":"x.glb"}])}); go("animation_montage_validate",{"document":c([mont,{**mont,"maskRoot":c(nodes)},{**mont,"sections":3},{**mont,"maskRoot":"q"}])})
    elif k<.95: go("animation_root_motion_generate",{"model":"man.glb","clip":c(["Walk","Idle","No"]),"root":c(nodes[:3]),"rate":c([10,60,240,5,30]),"id":c([0,1,9]),"loop":c([True,False])}); go("animation_ragdoll_generate",{"profile":av,"options":{"density":c([500,750.5]),"substeps":c([2,4])}})
    else:
        w=c(["graph","rig"]); a=c(["open","open","frame","frame","frame","frame","close","zz"])
        o=go("animation_graph_preview",{"panel":w,"action":a,**({"graph":c([draft,G]),"bindPose":c([True,False])} if a=="open" else {"token":tok[w],"dt":c([.1,.016,.5]),"inputs":c([{},{},{"q":1}]),"yaw":1})})
        if isinstance(o,dict) and "token" in o: tok[w]=o["token"]
F=[files(p) for p,_ in S]; print("files differ",[k for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)][:5])
print(n,"calls",bad,"differ",dict(sorted(E.items())),round(time.time()-T0),"s")
