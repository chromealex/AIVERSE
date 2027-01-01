import sys,json,random,tempfile,shutil,time
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed,N=int(sys.argv[1]),int(sys.argv[2]); B=sys.argv[3] if len(sys.argv)>3 else "@WORK@/new101"
n=bad=errs=late=0; TT=[0,0]
def rules():
    r=json.loads(Path('@WORK@/raidgame/rules.json').read_text()); r.pop("raid",0)
    r["resources"]["gold"]={"start":50}; r["statuses"]={"frost":{"duration":3,"mods":{"speed":0.5}}}
    r["types"]["brute"]={"health":{"max":200},"move":{"speed":2,"radius":.6},"weapons":[{"range":2,"damage":25,"cooldown":1.5}],"cost":{"gold":10}}
    r["types"]["hall"]={"structure":{"footprint":[3,3]},"health":{"max":500},"trains":["runner","brute"],"key":True}
    return r
CH=["alive","dead","count","hp"]
def gen(R):
    C=R.choice; ids=[]; sp=[]; f=lambda a,b:C([R.randint(a,b),round(R.uniform(a,b),3)])
    for i in range(R.randint(0,5)):
        d={"type":C(["runner","brute","hall","box","runner"] if R.random()<.97 else ["nope"]),"at":[f(2,30),f(2,14)]}
        if R.random()<.8: d["owner"]=C([1,2,1,2,0,-1])
        if R.random()<.5: d["count"]=C([1,2,3,7,0,12])
        if R.random()<.3: d["spacing"]=C([1.5,.7,2])
        if R.random()<.8: d["id"]="u%d"%i; ids+=["u%d"%i]*2+(["u%d#1"%i,"u%d#2"%i] if d.get("count",1)>1 else [])
        sp.append(d)
    ref=lambda: C(ids+["zz"]) if ids and R.random()<.7 else C([{"type":"runner"},{"owner":1},{"type":"brute","owner":2},{"near":[10,8],"radius":5},{"kind":"structure"},{"type":"nobody"},1,"zz",[*(ids[:2] or [1]),{"owner":2}],None])
    p={}
    if R.random()<.7: p["clear"]=True
    if sp: p["spawn"]=sp
    cm=[]
    for _ in range(R.randint(0,6)):
        c={"command":C(["move","attack","stop","train","patrol","hold","zz"] if R.random()<.95 else ["ability"]),"units":ref(),"t":C([0,1,.5,2.25,3,9,-1])}
        if R.random()<.2: del c["t"]
        if c["command"] in("move","patrol"): c["at"]=[f(1,30),f(1,14)]
        if c["command"]=="attack": c["target"]=C(["zz",*ids,{"owner":2},{"type":"runner"}])
        if c["command"]=="train": c["type"]=C(["runner","brute","zz"])
        if R.random()<.5: c["player"]=C([1,2])
        cm.append(c)
    if cm: p["commands"]=cm
    ck=[]
    for _ in range(R.randint(0,7)):
        k=R.randint(0,10); c={}
        if k<4: c[CH[k]]=ref()
        elif k==4: c={"resource":C(["gold","gold","coins","zz"]),**({"player":C([1,2,9])} if R.random()<.5 else {})}
        elif k==5: c={"event":C(["hit","died","spawned","zz"])}
        elif k==6: c={"trigger":"t"}
        elif k==7: c={"variable":"v"}
        elif k==8: c={"distance":ref(),"to":C([[f(1,30),4],ref()])}; c=c if "1" not in __import__("re").findall(r"(?<![\d.#u])1(?![\d.])",json.dumps(c)) else {"result":True}
        elif k==9: c={"status":C(["frost","zz"]),"on":ref()}
        else: c=C([{"result":True},{}])
        if R.random()<.7: c[C([">=","<=","==","!=","<",">"])]=C([0,1,2,3.5,50,100])
        if R.random()<.5: c["t"]=C([0,.5,1,3,4.2,60])
        if R.random()<.2: c["name"]="my check"
        ck.append(c)
    if ck: p["checks"]=ck
    o=lambda k,v,q=.3: p.__setitem__(k,v()) if R.random()<q else None
    o("watch",lambda:[ref() for _ in range(R.randint(0,3))],.5); o("every",lambda:C([.5,1,2.3,0]),.4); o("events",lambda:C([True,["hit","died"],["zz"],False,[]])); o("maxEvents",lambda:C([3,50,0]),.2)
    o("bots",lambda:C(["all",[1],[2],"x"])); o("seconds",lambda:C([1,4,8,.01]),.9); o("seed",lambda:C([0,5,-3])); o("stopOnResult",lambda:False,.8); o("victory",lambda:{"mode":"score","seconds":3},.1); o("fogOfWar",lambda:C(["full","explored","none"]),.2)
    o("resources",lambda:C([{"1":{"gold":500}},{"2":{"gold":70,"coins":3}},{"9":{"gold":1}}]),.2)
    return p
def norm(x,p):
    s=json.dumps(x).replace(str(p),"P"); return s
for g in range(N):
    R=random.Random(seed*1000+g); C=R.choice
    with tempfile.TemporaryDirectory() as t:
        S=[]
        for i,b in enumerate(("@WORK@/old",B)):
            p=Path(t)/str(i)/"p"; shutil.copytree('@WORK@/raidgame',p); (p/"rules.json").write_text(json.dumps(rules()))
            m=json.loads((p/"maps/m.json").read_text()); m["variables"]={"v":3}; (p/"maps/m.json").write_text(json.dumps(m)); S.append((p,Srv(b,p)))
        for c in range(25):
            if R.random()<.1:
                T=R.randint(0,60); q=("scenario_timeline_preview",{"plan":{"ticks":T,"branches":[{"name":C(["a","b","c"]),**({"fork":C([0,5,99])} if j or R.random()<.05 else {}),"commands":[{"tick":C([6,9,50]),"command":"move","units":{"owner":1},"at":[4,4]}],"notes":[{"tick":3,"text":"n","bookmark":True}]} for j in range(R.randint(0,3))]},**({"tick":C([0,5,70])} if R.random()<.4 else {}),**({"branch":C([0,1,1.5])} if R.random()<.4 else {})})
            else: q=("scenario_run",gen(R))
            r=[]; json.dump(q,open("@WORK@/lastq%d.json"%seed,"w"))
            for i,(p,s) in enumerate(S):
                print(i,file=open("@WORK@/lasti%d"%seed,"w")); t0=time.time(); e,x=s.call(*q); TT[i]+=time.time()-t0; r.append((e,x))
            a,b=[(e,norm(x,p)) for (e,x),(p,_) in zip(r,S)]
            n+=1; errs+=a[1].startswith('{"error"')
            x,y=r[0][1],r[1][1]
            for z in (x,y):
                if 'events' in z: z['events']={k:v for k,v in z['events'].items() if v}
                for l in z.get("checks",[]):
                    if "note" in l and "error" in l: l.pop("note")
                for l in z.get("checks",[])+z.get("commandErrors",[]):
                    v=l.get("command",l.get("check")); 
                    if not isinstance(v,str): l["command"]=l["check"]=0
                    else: l["check"]=__import__("re").sub(r'^(alive|dead|count|hp|distance|status) .*?( (all|alive|[<>!=]=?) )',r"\1\2",v)
            if json.dumps(x)==json.dumps(y): continue
            if "error" in x and "error" not in y and any("error" in l for l in y.get("checks",[])): late+=1; continue
            if "error" in x and "error" in y: late+=1; continue
            if a!=b:
                bad+=1
                if bad<9:
                    print(g,c,json.dumps(q)[:260]); x,y=r[0][1],r[1][1]
                    for k in {**x,**y}:
                        if x.get(k)!=y.get(k) and k!="summary": print("   ",k,"\n     OLD",json.dumps(x.get(k),ensure_ascii=False)[:400],"\n     NEW",json.dumps(y.get(k),ensure_ascii=False)[:400])
                    if list(x)!=list(y): print("    order",list(x),list(y))
        for _,s in S:
            if s.end(): print("EXIT",g); bad+=1
print(n,"calls",errs,"errors",bad,"differ",late,"late",TT)
