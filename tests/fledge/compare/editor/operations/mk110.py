# mk110.py SEED CALLS: landscapes, old against new
import sys,json,tempfile,shutil,random,time
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
R=random.Random(int(sys.argv[1])); N=int(sys.argv[2]); NOF=len(sys.argv)>3; n=bad=0; E={}; T0=time.time(); c=R.choice
t=Path(tempfile.mkdtemp()); S=[]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; shutil.copytree("@OLD@/demos/liqua-pools",p); S.append((p,Srv(b,p)))
W={} # errors whose words differ, seen once
def go(name,a):
    global n,bad
    r=[s.call(name,a) for p,s in S]; n+=1
    x,y=[json.dumps(q,ensure_ascii=False).replace(str(p),"") for q,(p,_) in zip(r,S)]
    k=name+(" ok" if r[0][0] else " no"); E[k]=E.get(k,0)+1
    if not NOF: import re; x,y=[re.sub(r'"(revision|earthRevision)": \d+','',u) if name!='terraweave_sparse_paint' else u for u in (x,y)]
    if x!=y:
        both=not r[0][0] and not r[1][0]
        if both and (x,y) in W: return r[0][1]
        W[(x,y)]=1; bad+=not both
        j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if both else "DIFF",name,json.dumps(a)[:300],"\n OLD",x[max(0,j-60):j+200],"\n NEW",y[max(0,j-60):j+200])
    return r[0][1]
def odd(v,p=.06): return c([None,"x",-1,0,1.5,1e12,True,[],{},9e18]) if R.random()<p else v
def some(d,p=.5): return {k:odd(v) for k,v in d.items() if R.random()<p}
def whole(): return go("map_document_get",{}) if 0 else go("map_get",{})
def hills(): return some({"seed":R.randint(0,99),"baseHeightCm":R.randint(-3000,3000),"reliefCm":R.randint(0,9000),"basePeriodCm":R.randint(100,9000),"octaves":R.randint(1,12),"originXcm":c([0,100,-6400,12345]),"originZcm":c([0,200,-100]),"cellSizeCm":c([50,100,200,1000])},.6)
go("map_new",{"file":"maps/n.json","name":"n","path":"maps/n.json","width":24,"height":16,"players":2})
for i in range(N):
    k=R.random()
    if k<.06: go("terraweave_preview",hills())
    elif k<.24: go("terraweave_generate",{**hills(),**c([{"overwrite":True},{"preserveEdits":True},{"preserveEdits":True},{},{"overwrite":True,"preserveEdits":True}])})
    elif k<.36: go("terraweave_excavate",{"xCm":odd(R.randint(-500,9000)),"zCm":odd(R.randint(-500,9000)),"radiusCm":odd(R.randint(1,1500)),"depthCm":odd(R.randint(1,900)),**some({"mode":c(["dig","fill","dig","x"]),"cellSizeCm":c([100,100,50,200]),"originXcm":c([0,100,33]),"originZcm":0},.3)})
    elif k<.44: go("terraweave_meadow_set",c([{"preset":c(["legacy","meadow","lawn","steppe","zz"])},{"config":{"preset":"meadow","seed":R.randint(0,9),"clumps":{"spacingCm":c([55,20,-1])}}},{"config":odd({})},{},{"preset":"meadow","config":{}}]))
    elif k<.48: go("terraweave_meadow_get",{})
    elif k<.56 and NOF: go("map_info",{})
    elif k<.56: go("terraweave_forest_set",some({"enabled":c([True,False]),"spacingCm":R.randint(200,5100),"densityPermille":R.randint(0,1000),"maxSlopePermille":R.randint(0,5000),"seedOffset":R.randint(-1,9)}))
    elif k<.60: go("terraweave_forest_get",{})
    elif k<.76: go("terraweave_sparse_paint",{"xCm":odd(R.randint(-90000,90000)),"zCm":odd(R.randint(-90000,90000)),**some({"radiusCm":R.randint(1,900),"depthCm":R.randint(1,300),"mode":c(["create","raise","lower","raise"]),"chunkMetres":c([16,64,256]),"spacingCm":c([50,100,200]),"baseHeightCm":c([0,500]),"withinStroke":c([True,False])},.7)})
    elif k<.80: go("terraweave_clipmap_get",{})
    elif k<.90: go("terraweave_clipmap_set",some({"mode":c(["disabled","auto","preferClipmap","q"]),"quarterCells":c([4,8,16,32,64,5]),"levels":R.randint(1,17),"baseSpacingCm":R.randint(1,1000),"clear":c([True,False]),"expectedMap":"maps/x"},.25) if R.random()<.7 else {"clear":True})
    elif k<.95: go(c(["undo","redo"]),{})
    elif k<.97: go("map_open",{"file":c(["maps/pools.json","maps/open.json","maps/lake.json","maps/n.json","maps/n.json","maps/n.json"])})
    if i%5==0: go("map_get",{"includeTerrain":True}); go("map_info",{})
go("map_save",{}); 
f=[{str(z.relative_to(p)):z.read_bytes() for z in p.rglob("*") if z.is_file() and ".nemi" not in str(z)} for p,_ in S]
print("files differ",[k for k in {*f[0],*f[1]} if f[0].get(k)!=f[1].get(k)][:5])
print(n,"calls",bad,"differ",{k:v for k,v in sorted(E.items())},round(time.time()-T0),"s")
