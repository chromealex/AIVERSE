# mk106.py SEED GAMES MAXSHOW: random calls of stage 106 to the old and the new server
import sys,json,random,tempfile,collections,shutil,os
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
import mk99
seed,N,SHOW=map(int,sys.argv[1:4]); n=bad=0; kinds=collections.Counter(); okk=collections.Counter(); EE=collections.Counter()
VER=["zz"]; ORIG=["{}"]
def V(R,k=2):
    c=R.random()
    if c<.5 or k==0: return R.choice([1,0,-3,2.5,.12345,1e9,"x","","Привет",True,False,None])
    if c<.7: return [V(R,k-1) for _ in range(R.randint(0,3))]
    return {R.choice(["hp","name","a","b","speed","0"]):V(R,k-1) for _ in range(R.randint(0,3))}
def P(R,tree):
    if R.random()<.1: return R.choice(["","zz","a.b.c","types[99]","[0]","[1].a","..","types.","types[x]","x[2]","types[0","a..b"])
    out="";cur=tree
    for _ in range(R.randint(1,5)):
        if isinstance(cur,dict) and cur: k=R.choice(list(cur)); out+=("." if out else "")+k; cur=cur[k]
        elif isinstance(cur,list): i=R.randint(0,len(cur)); out+=f"[{i}]"; cur=cur[i] if i<len(cur) else None
        else: break
    return out+R.choice([""]*7+[".new","[0]"])
def gen(R,rules,man):
    C=R.choice
    k=C("get get set set set merge merge del del list info man man man web web gpu gpu hist step step step assets import migrate open games projects create log cancel build link view undo".split())
    if k=="get": d={"path":P(R,rules)}; 
    if k=="get":
        if R.random()<.3: d["resolved"]=C([True,False])
        if R.random()<.1: d={}
        return "rules_get",d
    if k=="set": return "rules_set",{"path":P(R,rules),"value":V(R)}
    if k=="merge": return "rules_merge",{"path":P(R,rules),"value":V(R)}
    if k=="del": return "rules_delete",{"path":P(R,rules)}
    if k=="list": return "rules_list",{}
    if k=="info": return "game_info",{}
    if k=="man":
        d={"path":P(R,man)}
        if R.random()<.8: d["value"]=V(R)
        if R.random()<.3: d["valueJson"]=C(['1.50','{"b":1,"a":2.10}','bad','"x"','{"a":1',3,None])
        if R.random()<.3: d["expectedManifest"]=C([ORIG[0],ORIG[0],"{}",5])
        if R.random()<.05: d.pop("path")
        return "set_manifest",d
    if k=="web":
        d={}
        if R.random()<.8: d["mode"]=C(["auto","webgpu","webgl2","q",""])
        if R.random()<.3: d["expectedManifest"]=C([ORIG[0],"{}"])
        return "web_graphics",d
    if k=="gpu":
        d={}
        if R.random()<.8: d["mode"]=C(["high-performance","low-power","system","q"])
        if R.random()<.5: d["platform"]=C(["windows","linux","macos","web","ios",""])
        if R.random()<.3: d["expectedManifest"]=C([ORIG[0],"{}"])
        return "gpu_preference",d
    if k=="hist": return "project_history_status",{}
    if k=="step": return "project_history_step",{"direction":C(["undo","undo","redo","q"]),"expectedVersion":C([VER[0]]*6+["zz",4])}
    if k=="assets": return "asset_list",C([{}, {"dir":"maps"},{"dir":"no"},{"dir":""}])
    if k=="import": return "asset_import",{"source":C(["$SRC/a.txt","$SRC/none"]),"dest":C(["x/a.txt","../q/a.txt","b.txt",""])}
    if k=="migrate": return "project_migrate",C([{}, {"dryRun":True},{"dryRun":False},{"dryRun":3}])
    if k=="open": return "open_game",{"game":C(["$DIR","/no/such","$DIR"])}
    if k=="games": return "list_games",{}
    if k=="projects": return "list_projects",{}
    if k=="create": return C(["create_game","create_project"]),{"name":C(["Моя игра","A b","x/y",""]),"template":C(["empty","empty","nope"]),C(["folder","id"]):C(["f1","f 2",""]),"location":"$DIR/new"}
    if k=="log": return "build_status",C([{}, {"tail":300}])
    if k=="cancel": return "build_cancel",{}
    if k=="build": return "build_start",C([{"target":"web","markup":True,"config":"Release"},{"target":"web","protect":True,"markup":True},{"target":"web","protect":True,"config":"Debug"},{"target":"web","protect":True,"markupRelease":True},{"target":"web","install":True},{"target":"web","shaderWarmup":"q"},{"target":"linux","install":True,"markupRelease":True}])
    if k=="undo": return "undo",{}
    if k=="link": return C(["collab_status","rig_editor_open","material_open","animation_runtime_status"]),{}
    return C(["view_gizmos","view_pick","view_focus","view_screenshot","view_ground"]),{}
def files(p): return {str(f.relative_to(p)):(f.read_bytes() if f.stat().st_size<1e6 else f.stat().st_size) for f in sorted(p.rglob("*")) if f.is_file()}
def norm(x,p):
    s=json.dumps(x,ensure_ascii=False) if not isinstance(x,str) else x
    return s.replace(str(p),"$DIR")
import re
T=re.compile(r"\"(at|time|version|undoVersion|savedAt)\": ?\"?[^\",}]*\"?|\"bytes\": \d+, \"maxSteps\"")
for g in range(N):
    VER[0]="zz"
    R=random.Random(seed*1000+g); top=Path(tempfile.mkdtemp()); src=top/"src"; src.mkdir(); (src/"a.txt").write_text("hello")
    ps=[top/"o"/"g",top/"n"/"g"]; S=[]
    for p in ps: p.parent.mkdir(parents=True)
    mk99.make(ps[0],R); r=json.loads((ps[0]/"rules.json").read_text())
    if R.random()<.4: (ps[0]/"base.json").write_text(json.dumps({"types":{"zed":{"name":"Z","kind":"unit"}}} if isinstance(r.get("types"),dict) else {"x":1})); r["extends"]="base.json"; (ps[0]/"rules.json").write_text(json.dumps(r))
    shutil.copytree(ps[0],ps[1])
    for b,p,h in (("@WORK@/old",ps[0],"o"),("@WORK@/new101",ps[1],"n")):
        os.environ["HOME"]=str(top/h); S.append(Srv(b,p))
    try:
        for i in range(50):
            rules=json.loads((ps[0]/"rules.json").read_text()); man=json.loads((ps[0]/"game.json").read_text())
            t,a=gen(R,rules,man); n+=1; kinds[t]+=1; res=[]
            for s,p in zip(S,ps):
                aa=json.loads(json.dumps(a).replace("$DIR",str(p)).replace("$SRC",str(src))); 
                if VER[0] and aa.get("expectedVersion")=="VER": pass
                if a.get("expectedVersion")==VER[0] and VER[0]!="zz": aa["expectedVersion"]=s.ver
                res.append(s.call(t,aa))
            for s in S:
                st=s.call("project_history_status",{})[1]; s.ver=st.get("version","zz") if isinstance(st,dict) else "zz"
            VER[0]=S[0].ver; o=S[0].call("web_graphics",{})[1]; ORIG[0]=o.get("originalManifest","{}") if isinstance(o,dict) else "{}"
            A,B=[T.sub("",norm(x[1],p.parent)) for x,p in zip(res,ps)]
            if not res[0][0]: okk[t]+=1
            else: EE[t+': '+A[:90]]+=1
            fa,fb=[{k:v for k,v in files(p).items() if not k.startswith((".nemi/history","Logs"))} for p in ps]
            fb={k:(v.replace(str(ps[1]).encode(),str(ps[0]).encode()) if isinstance(v,bytes) else v) for k,v in fb.items()}
            la,lb=[T.sub("",norm(s.call("rules_get",{"path":""})[1],p.parent)) for s,p in zip(S,ps)]
            why="" if res[0][0]==res[1][0] else "error "
            if A!=B: why+="answer "
            if fa!=fb: why+="files "+str([k for k in set(fa)|set(fb) if fa.get(k)!=fb.get(k)][:4])
            if la!=lb: why+=" memory"
            if why:
                bad+=1
                if bad<=SHOW: print(g,i,why,t,json.dumps(a,ensure_ascii=False)[:300],"\n  OLD",res[0][0],A[:500],"\n  NEW",res[1][0],B[:500])
                if "files" in why or "memory" in why: break
    except Exception as e: bad+=1; print("DIED",g,t,a,repr(e)[:200])
    for s in S:
        try: s.end()
        except Exception: s.p.kill()
    shutil.rmtree(top,ignore_errors=True)
print("calls",n,"differ",bad); print({k:f"{okk[k]}/{v}" for k,v in kinds.items()})

if len(sys.argv)>4: print(*EE.most_common(60),sep='\n')
