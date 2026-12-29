import sys,json,random,tempfile,shutil,time
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed,N=int(sys.argv[1]),int(sys.argv[2]); B="@WORK@/new101"; n=bad=errs=0; import collections; kinds=collections.Counter(); okk=collections.Counter()
def make(p,R):
    shutil.copytree('@WORK@/raidgame',p); g=json.loads((p/"game.json").read_text()); r=json.loads((p/"rules.json").read_text())
    if R.random()<.6: g["mods"]={"enabled":R.random()<.7,"allow":R.sample(["assets","data","ui","logic"],2)}
    if R.random()<.3: g["protection"]={"encryptAssets":True}
    if R.random()<.4: g["multiplayer"]={"mode":R.choice(["lockstep","none","authoritative","x"])}
    if R.random()<.4: g["simulation"]={"numericMode":R.choice(["float","deterministic","y"])}
    (p/"scripts/view").mkdir(parents=True); (p/"scripts/a.lua").write_text('on("start", function() log("hi") end)\nevery(1, function() log("t") end)'); (p/"scripts/b.lua").write_text("local x = 1.5"); (p/"scripts/view/v.lua").write_text("x = = 1"); (p/"scripts/n.txt").write_text("")
    if R.random()<.7: r["scripts"]=R.sample(["scripts/a.lua","scripts/b.lua","scripts/gone.lua"],R.randint(1,3))
    if R.random()<.4: r["viewScripts"]=["scripts/view/v.lua"]
    (p/"game.json").write_text(json.dumps(g)); (p/"rules.json").write_text(json.dumps(r))
    for m in ("m1","m2"):
        d=p/"mods"/m; (d/"patches").mkdir(parents=True); (d/"files").mkdir(); (d/"mod.json").write_text(json.dumps({"abi":"aiverse-game-mod-1","id":m,"version":"1.0.0","title":m,"game":{"id":g.get("id","raid")},"permissions":[],"files":{}}))
        (d/"patches/rules.json").write_text('{"items":{"%s":{}}}'%m); (d/"files/x.txt").write_text("x"+m)
        if m=="m2": (d/"mod.sig").write_text("zz")
    (p/"rec.json").write_text('{"format":"aiverse-ar-recording","version":1,"frames":[]}'); (p/"x.rpl").write_bytes(b"abc")
def gen(R,p):
    C=R.choice; o=lambda d,k,f,q=.4: d.__setitem__(k,f()) if R.random()<q else None
    k=R.randint(0,23); d={}
    path=lambda:C(["scripts/a.lua","scripts/new%d.lua"%R.randint(0,3),"scripts/view/w.lua","scripts/./b.lua","../x.lua","scripts/n.txt","/scripts/a.lua","scripts/sub/q.lua","scripts/gone.lua","","scripts/../scripts/a.lua"])
    if k==0: return "script_list",{}
    if k<3: return "script_read",{"path":path()}
    if k<7:
        d={"path":path(),"text":C(["local a = 1\n","x = = 2","local z = 1.25","-- Привет\nlocal b = fx(1, 2)"])}; o(d,"register",lambda:C([True,True,False])); o(d,"createOnly",lambda:C([True,True,False])); return "script_write",d
    if k<8: o(d,"seconds",lambda:C([1,3,0.1])); o(d,"seed",lambda:C([0,5,-3])); return "script_check",d
    if k<9: return "script_api",{}
    if k<10: return "mods_policy_get",{}
    if k<12:
        o(d,"enabled",lambda:C([True,False]),.7); o(d,"allow",lambda:R.sample(["assets","data","ui","logic","zz"],2)); o(d,"sandbox",lambda:["data"]); o(d,"allowUnsigned",lambda:C([True,False])); o(d,"maxMods",lambda:C([3,-1,500])); o(d,"authors",lambda:C([[],[{"name":"q","keys":["zz"]}]]),.1); return "mods_policy_set",d
    if k<14: o(d,"folder",lambda:C(["mods","none","../x"]),.2); o(d,"order",lambda:C([["m2","m1"],["zz"]])); o(d,"disabled",lambda:["m1"]); o(d,"ignoreEnabled",lambda:C([True,False])); return "mods_resolve",d
    if k<16: d={"path":C(["rules.json","x.txt","game.json","maps/m.json","none.json","../q","x.rpl"])}; o(d,"disabled",lambda:["m1"]); return "mods_preview_file",d
    if k<17: d={"id":C(["m1","fresh","fresh2","A B",""])}; o(d,"title",lambda:"T"); o(d,"author",lambda:"me"); o(d,"folder",lambda:"other"); return "mods_new",d
    if k<18: return "mods_manifest_update",{"mod":C(["mods/m1","mods/m2","mods/none","../m","other/fresh"])}
    if k<19: return "lockstep_project_get",{}
    if k<21: d={"mode":C(["lockstep","lockstep","authoritative","none"])}; o(d,"setDeterministic",lambda:C([True,False]),.6); return "lockstep_project_set",d
    if k<22: return C([("lockstep_replay_verify",{"path":C(["x.rpl","none.rpl","../a"])}),("lockstep_desync_report",{"replay":"x.rpl","out":"a.desync"}),("lockstep_desync_diff",{"a":"x.rpl","b":"x.rpl"}),("xr_bindings",{}),("xr_ar_recording_info",{"path":C(["rec.json","x.rpl","../q","no"])}),("xr_ar_recording_hit",{"path":"rec.json","origin":C([[0,1,0],[1,2],[0,1e39,0]]),"direction":[0,-1,0],**C([{},{"time":1},{"time":-1}])})])
    if k<23: return C([("undo",{}),("redo",{})])
    d={"seconds":3,"seed":R.randint(0,9)}; o(d,"profile",lambda:C(["lan","3g","bad","zz"])); o(d,"loss",lambda:C([0,90,5])); o(d,"rttMs",lambda:C([33,5000])); o(d,"jitterMs",lambda:7); o(d,"players",lambda:C([1,3])); o(d,"tickRate",lambda:C([10,30])); o(d,"inputDelay",lambda:C([0,2,99])); o(d,"rollbackWindow",lambda:C([1,8,30])); o(d,"lagToleranceMs",lambda:C([0,300])); o(d,"suspend",lambda:True,.2); o(d,"rebind",lambda:True,.2); return "battle_net_simulate",d
for g in range(N):
    with tempfile.TemporaryDirectory() as t:
        S=[]; R=random.Random(seed*1000+g)
        for i,b in enumerate(("@WORK@/old",B)):
            p=Path(t)/str(i)/"p"; make(p,random.Random(seed*1000+g)); S.append((p,Srv(b,p)))
        for c in range(40):
            q=gen(R,S[0][0]); r=[]
            for p,s in S:
                e,x=s.call(*q)
                if isinstance(x,dict):
                    for k in ("serverUpdateP99Ms","serverCpuShare"): x.pop(k,0)
                    if q[0].startswith("battle") and "summary" in x: x["summary"]=__import__("re").sub(r"(server|update|cpu)[^,;]*","",x["summary"])
                r.append((e,__import__("re").sub(r"\d+ ms wall","",json.dumps(x,ensure_ascii=False).replace(str(p),"P").replace("no such script:","cannot open"))))
            n+=1; err='"error"' in r[0][1][:40]; errs+=err; kinds[q[0]]+=1; okk[q[0]]+=not err
            F=[{str(z.relative_to(p)):z.read_bytes() for z in p.rglob("*") if z.is_file() and ".nemi" not in str(z)} for p,_ in S]
            if r[0]!=r[1] or F[0]!=F[1]:
                bad+=1
                if bad<25:
                    print(g,c,q[0],json.dumps(q[1],ensure_ascii=False)[:200]); a,b=r[0][1],r[1][1]; j=next((i for i,(x,y) in enumerate(zip(a,b)) if x!=y),0); j=max(0,j-60)
                    print("  OLD",a[j:j+260],"\n  NEW",b[j:j+260],"\n  FILES",[(k,(F[0].get(k)or b"-")[-150:],(F[1].get(k)or b"-")[-150:]) for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)])
                if F[0]!=F[1]: break
        for _,s in S:
            if s.end(): print("EXIT",g); bad+=1
print(n,"calls",errs,"errors",bad,"differ"); print({k:(okk[k],v) for k,v in kinds.items()})
