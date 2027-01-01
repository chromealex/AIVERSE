# mk108.py GAME: checks and time travel of one example game, old against new
import sys,json,tempfile,shutil,re,random,glob
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
g=Path(sys.argv[1]); R=random.Random(5); n=bad=0
t=Path(tempfile.mkdtemp()); S=[]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; shutil.copytree(g,p); S.append((p,Srv(b,p)))
def files(p): return {str(z.relative_to(p)):z.read_bytes() for z in p.rglob("*") if z.is_file() and ".nemi" not in str(z.relative_to(p)) and "-cache" not in str(z)}
last=None; E={}
def go(name,a,quiet=False):
    global n,bad,last
    r=[s.call(name,a) for p,s in S]; n+=1
    x,y=[json.dumps(q,ensure_ascii=False).replace(str(p),"") for q,(p,_) in zip(r,S)]
    F=[files(p) for p,_ in S]; d=[k for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)]
    if r[0][0]: E[name+json.dumps(r[0][1],ensure_ascii=False)[:110]]=1
    if x!=y or d:
        bad+=1
        if bad<8:
            j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print(name,json.dumps(a)[:200],"\n OLD",x[max(0,j-80):j+300],"\n NEW",y[max(0,j-80):j+300],"\n FILES",d[:5])
    last=r[0][1]; return r[0][1]
maps=sorted(x.name for x in (S[0][0]/"maps").glob("*.json"))
go("playtest_report_get",{}); go("map_open",{"file":"maps/"+maps[0]})
for a in ({},{"frames":False,"budget":5},{"player":1,"destroyWalls":False,"out":"rep/s"},{"unit":"zz"},{"out":"../x"},{"out":"."},{"out":"/a"},{"player":77}): go("map_softlock_check",a)
go("playtest_run",{"runs":2,"seconds":40,"seed":3}); go("playtest_report_get",{})
go("playtest_run",{"runs":1,"seconds":25,"seed":-4,"softlock":False,"frames":False,"checkDeterminism":False,"out":"rep/p","stuckSeconds":2,"idleSeconds":.1,"deadEndSeconds":5,"frozenSeconds":3,"difficulty":2})
go("playtest_report_get",{"out":"rep/p"}); go("playtest_report_get",{"out":"zz"}); go("playtest_run",{"out":"../q"})
rp=sorted(str(x.relative_to(S[0][0])) for x in S[0][0].rglob("*.rpl")); print(g.name,"replays",rp)
go("timetravel_seek",{"tick":3}); go("timetravel_status",{"timeline":True})
go("timetravel_open",{"replay":"none.rpl"})
if rp:
    go("timetravel_open",{"replay":rp[0]}); go("timetravel_find_divergence",{})
    for _ in range(45):
        k=R.choice(("seek seek state state cmd cmd status find trace comp open"+(" restore" if len(sys.argv)<4 else "")).split()); a={}
        o=lambda key,vals,q=.5: a.__setitem__(key,R.choice(vals)) if R.random()<q else None
        if k=="seek": R.random()<.6 and o("tick",[0,5,100,399,10**6,-3],1); o("delta",[1,-1,-20,33]); go("timetravel_seek",a)
        if k=="state": o("detail",[1,2,0]); o("filter",["ecs","sim","1","zz","game"]); o("offset",[0,3,-1]); o("limit",[1,7,5000]); o("maxValues",[0,2,-1]); o("replay",["a","b"],.4); go("timetravel_state",a)
        if k=="cmd": o("from",[0,3,50]); o("to",[0,60,10**6]); o("limit",[1,5,10**6]); go("timetravel_commands",a)
        if k=="status": o("timeline",[True,False]); go("timetravel_status",a)
        if k=="find": o("from",[0,10]); o("to",[50,10**6]); o("stride",[1,7,0]); o("detail",[1,2]); o("limit",[1,3,0]); go("timetravel_find_divergence",a)
        if k=="trace": a["out"]=R.choice(["tr/a.trace","tr/b.trace","../x"]); o("from",[0,10]); o("to",[20,90]); o("label",["L",""]); go("timetravel_trace_write",a)
        if k=="comp": a["trace"]=R.choice(["tr/a.trace","tr/b.trace","tr/none"]); o("reportOut",["tr/r.json","../z"]); go("timetravel_trace_compare",a)
        if k=="restore": a["replay"]=R.choice(rp); o("kind",["save","snapshot"],.8); a["every"]=R.choice([100,150]); o("window",[5,20]); a["to"]=200; go("timetravel_restore_check",a)
        if k=="open": a["replay"]=R.choice(rp); o("compare",rp,.8); o("keyframeInterval",[10,0]); go("timetravel_open",a)
    go("timetravel_close",{}); go("timetravel_close",{})
go("rules_prune",{}); go("rules_prune",{"limit":2}); go("rules_prune",{"limit":0}); go("rules_prune",{"apply":True,"limit":3}); go("rules_prune",{"apply":True}); go("rules_get",{"path":""}); go("project_history_status",{}) if 0 else None
for _,s in S: s.end()
shutil.rmtree(t); print(g.name,n,"calls",bad,"differ"); print(*E,sep="\n") if len(sys.argv)>2 else 0
