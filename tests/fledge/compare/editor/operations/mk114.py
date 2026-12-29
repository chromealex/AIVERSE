# mk114.py SEED CALLS: caves; old against new. seed%3: 0 flat, 1 planet, 2 planet with an old or broken document
import re,sys,json,tempfile,random,time
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed=int(sys.argv[1]); R=random.Random(seed); N=int(sys.argv[2]); n=bad=0; E={}; T0=time.time(); c=R.choice
t=Path(tempfile.mkdtemp()); S=[]; kind=seed%3
m={"size":[24,16],"entities":[]}
def q(v): return int(v*65536)
if kind:
    m={"world":{"bodies":[{"id":"x","kind":"planet","radius":200,"faceSize":32,"terrain":{"faces":[{"rows":["."*32]*32,"corners":[R.randint(-3,3) for _ in range(33*33)]} for _ in range(6)]}},{"id":"y","kind":"moon","radius":60,"faceSize":16},{"id":"sun","kind":"star","radius":90}],"start":"x"},"entities":[{"type":"a","pos":{"body":"x","face":0,"x":3,"y":3}}]}
st={"seed":1,"cellCm":1200,"tunnelRadiusCm":120,"chamberRadiusCm":300,"tunnelChance":550,"chamberChance":180,"minYcm":-1600,"maxYcm":-240}
vol=lambda **k:{"version":1,"generatorVersion":1,"sourceRevision":3,"settings":st,"stamps":[{"id":9,"xCm":1,"yCm":-100,"zCm":2,"radiusCm":50,"mode":"carve"},{"id":4,"xCm":1,"yCm":-100,"zCm":2,"radiusCm":50,"mode":"fill"}],"entrances":[],**k}
anc={"version":1,"body":"x","face":0,"aQ16":q(16),"bQ16":q(16),"halfExtentCm":2400}
if kind==2: m["terraweavePlanetCaverns"]=c([{"version":1,"anchor":anc,"volume":vol()},{"version":1,"anchor":anc,"volume":vol()},{"version":2,"activeRegionId":"02","nextRegionId":"5","regions":[{"id":"2","version":1,"anchor":anc,"volume":vol()}]},{"version":2,"activeRegionId":"2","nextRegionId":"2","regions":[{"id":"2","anchor":anc,"volume":vol()}]},{"version":3},5])
if kind==0 and R.random()<.5: m["terraweaveCaverns"]=c([vol(),vol(sourceRevision=9223372036854775806),vol(entrances=[{"id":1,"xCm":0,"zCm":0,"surfaceYcm":5,"caveYcm":-50,"radiusCm":20}]),vol(version=2),{"a":1}])
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; (p/"maps").mkdir(parents=True); (p/"game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/map.json"}]}')
    (p/"rules.json").write_text(json.dumps({"types":{"a":{"health":{"max":5}}}})); (p/"maps/map.json").write_text(json.dumps(m)); S.append((p,Srv(b,p)))
def go(name,a,quiet=False):
    global n,bad
    r=[s.call(name,a) for p,s in S]; n+=1
    x,y=[json.dumps(v,ensure_ascii=False).replace(str(p),"") for v,(p,_) in zip(r,S)]
    k=name[-9:]+" "+(str(a.get("mode","")) if name.endswith("paint") else ("sky" if a.get("planetSurface") else "")+(" hit" if '"hit": true' in x else ""))+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1
    if x!=y:
        words=r[0][0] and r[1][0]; bad+=not words
        if not words or (x,y) not in W:
            W.add((x,y)); j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if words else "DIFF",json.dumps(a)[:300],"\n OLD",x[max(0,j-80):j+200],"\n NEW",y[max(0,j-80):j+200])
    return r[0][1]
W=set()
cap=lambda:c([2400,1500,100,800]); near=lambda k=2000:R.randint(-k,k)
num=lambda:c([near(),near(),near(),near(500),0,1.5,"a",10**9,10**9+1,-400,-1000])
def edit():
    g=go("terraweave_caverns_paint",{"mode":"get"}); g=g if isinstance(g,dict) else {}
    k=c(["carve"]*4+["fill"]*2+["erase"]*2+["settings"]*2+["entrance_add"]*2+["entrance_update","entrance_erase"]+["planet_region"]*3+["planet_select_region"]*2+["planet_delete_region"]+["planet_entrance"]*3+["zz"]); a={"mode":k}
    if k in("carve","fill"): a.update(xCm=num(),yCm=num(),zCm=num(),radiusCm=c([50,100,400,200.7,0,10**6,10**6+1]))
    elif k=="erase": a.update(c([{"stampId":c([1,2,3,4,9,-1,2.5])},{"stampIdText":c((g.get("stampIds") or ["4"])+["99","0","x","007"])},{"stampIdText":c(g.get("stampIds") or ["4"])}]))
    elif k=="settings":
        s={**st,"cellCm":c([1200,100,3000,600]),"minYcm":c([-1600,-300,-1000]),"maxYcm":c([-240,-300,-100,100])}; s.pop("seed"); s["seedText"]=c(["1","0","9223372036854775807","9223372036854775808","","-1","0012",4])
        s["tunnelRadiusCm"]=c([10,120,33,600]); 
        if R.random()<.1: s[c(list(s))]=c([1.5,None,-1])
        if R.random()<.3 and g.get("snapshot"): s={x:y for x,y in g["snapshot"]["settings"].items() if x!="seed"}; s["seedText"]=g["seedText"]
        a["settings"]=s if R.random()<.95 else c([None,4])
    elif k.startswith("entrance"):
        if k!="entrance_add": a["entranceIdText"]=c((g.get("entranceIds") or ["1"])*3+["99","0",5])
        a.update(xCm=near(),zCm=near(),surfaceYcm=c([near(),100,1.5]),caveYcm=c([-300,near(),-1000]),radiusCm=c([20,100,300,0]))
        if R.random()<.25 and g.get("snapshot",{}).get("entrances"): e=c(g["snapshot"]["entrances"]); a.update({**e,"entranceIdText":str(e["id"])}); a.pop("id")
    elif k=="planet_region": a["anchor"]={**anc,"face":c([0,1,2,3,4,5,6]),"aQ16":q(R.uniform(0,32)),"bQ16":q(R.uniform(0,32)),"halfExtentCm":cap(),"body":c(["x","x","x","y","sun","no"])} if R.random()<.95 else c([None,5,{}])
    elif k.endswith("_region"): a["regionId"]=c([x["id"] for x in g.get("planetRegions",[])]*3+["1","2","77","0","x",3])
    elif k=="planet_entrance": a.update(xCm=near(900),zCm=near(900),depthCm=c([100,300,800,0]),radiusCm=c([50,100,1,2000]))
    if R.random()<.9: a["expectedRegionId"]=g.get("activeRegionId","")
    elif R.random()<.5: a["expectedRegionId"]=c(["","1","2",4])
    if R.random()<.5: a["expectedRevision"]=c([g.get("revisionText","1")]*5+["1","x",3])
    if R.random()<.2: a["withinStroke"]=c([True,True,False,1])
    go("terraweave_caverns_paint",a)
def pick():
    from math import sqrt
    d=[R.gauss(0,1),R.gauss(-1,1),R.gauss(0,1)]; l=sqrt(sum(x*x for x in d)); d=[round(x/l*(1<<20)) for x in d]
    if R.random()<.2: d=[0,-(1<<20),0]
    p=[near(3000),near(3000),near(3000)] if R.random()<.7 else [-int(x/(1<<20)*4000)+near(300) for x in d]
    a=dict(zip(("xCm","yCm","zCm","dxQ20","dyQ20","dzQ20"),p+d))
    if R.random()<.04: a[c(list(a))]=c(["a",1.5,1<<21,10**10])
    if R.random()<.4: a["planetSurface"]=True
    go("terraweave_caverns_pick",a)
for i in range(N):
    k=R.random()
    if k<.55: edit()
    elif k<.93: pick()
    else: go(c(["undo","redo"]),{})
    if i%5==0:
        r=[json.dumps(s.call("map_get",{})[1]) for _,s in S]
        if r[0]!=r[1]: bad+=1; j=next(i for i,(u,v) in enumerate(zip(*r)) if u!=v); print("DIFF map",i,r[0][j-80:j+100],"\n",r[1][j-80:j+100]); break
print(n,"calls",bad,"differ",dict(sorted(E.items())),round(time.time()-T0),"s")
