import sys,json,random,tempfile,collections,re
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
import duo
_P=duo.subprocess.Popen
duo.subprocess.Popen=lambda *a,**k:_P(*a,**{**k,"errors":"replace"})
def clean(x):
    if isinstance(x,dict): return {k:clean(v) for k,v in x.items() if k not in("cornersBlob","blob","splatBlob")}
    return [clean(v) for v in x] if isinstance(x,list) else x

import mk99
MODE={'Q':'sc sc sc pa pa ma de de pi fg fset fpl fpl fpl fmv fmv fmv frm undo redo save open resize2','G':'gp gd gm gm gm gm undo info gb','A':'area area area area area rl rn rp undo redo get premove','P':'info info player player player get get set place list delete update check rl area ascii undo resize2 save open'}.get((sys.argv+['']*5)[5] if len(sys.argv)>5 else '','')
HALF=[]; MP=["",""]
BL=re.compile(r',?\s*"(cornersBlob|blob|splatBlob)": ?"(?:[^"\\]|\\.)*"',re.S)
def bare(x):
    if isinstance(x,str): x=json.loads(BL.sub("",x),strict=False)
    return json.dumps(clean(x),ensure_ascii=False)
RV=re.compile(r'"revision": "\d+"')
rev=lambda s:(lambda x:x.get("revision","") if isinstance(x,dict) else "")(s.call("planet_forest_get",{})[1])
seed,N=int(sys.argv[1]),int(sys.argv[2]); B="@WORK@/new101"; fixed=0; oth=collections.Counter(); n=bad=errs=0; kinds=collections.Counter(); okk=collections.Counter(); EE=collections.Counter()
def make(p,R):
    w,h=mk99.make(p,R); r=json.loads((p/"rules.json").read_text()); m=json.loads((p/"maps/m.json").read_text())
    if R.random()<.3: r.setdefault("terrain",{})["model"]="heightfield"
    if R.random()<.3: r["hazards"]=[]; r["triggers"]=[{"id":"t","event":{"type":"time","at":5},"actions":[]}]
    m["rows"]=["".join(R.choice("....#~.") if R.random()<.3 else "." for _ in range(w)) for _ in range(h)]
    if R.random()<.5: m["levels"]=["".join(str((x//6+y//5)%3) for x in range(w)) for y in range(h)]
    if 'resize2' in MODE:
        if R.random()<.95: r["nativeModules"]=[{"id":"world_processes","config":{"planetForest":{"species":[{"id":1}],"plants":[{"species":1,"key":7,"at":{"body":"x","face":0,"x":2,"y":3}},{"species":1,"key":8,"entity":"m1"}]}} if R.random()<.85 else {}}]
        m["world"]={"bodies":[{"id":"x","kind":"planet","radius":40,"faceSize":8,"seaLevel":1.5,"terrain":{"faces":[{"rows":["........"]*8,"corners":[R.randint(-20,20) for _ in range(81)]} for _ in range(6)]}},{"id":"sun","kind":"star","radius":90}],"start":"x"}; m["entities"]=[{"type":"runner","owner":1,"at":{"body":"x","face":2,"x":3.5,"y":1}},{"id":"m1","type":"runner","owner":1,"at":{"body":"x","face":4,"x":3.5,"y":1}}]
    if R.random()<.5 or 'area area' in MODE: m["areas"]={"a":[1,2,3,4],"b":[5,5.5,2,2]}; m["waves"]=[{"at":30,"units":{"runner":1},"route":["a",[3,3],"b"]}] if R.random()<.5 else []
    if R.random()<.5: m["triggers"]=[{"id":"q","event":{"type":"areaEnter","area":"a"},"conditions":[{"type":"x","area":"b"}],"actions":[{"type":"message","text":"hi","area":"a"}]}]
    if MODE.startswith('gp'): m["triggers"]=[]; r["triggers"]=[]; r.pop("gridFields",0); r.pop("fields",0); m.pop("gridFields",0); m.pop("fields",0)
    for f,d in (("rules.json",r),("maps/m.json",m)): (p/f).write_text(json.dumps(d))
    return w,h
def gen(R,w,h):
    C=R.choice; o=lambda d,k,f,q=.35: d.__setitem__(k,f()) if R.random()<q else None
    X=lambda: C([R.randint(-2,w+2),round(R.uniform(0,w),3)]); Z=lambda: C([R.randint(-2,h+2),round(R.uniform(0,h),2)]); L=lambda: C(["A","B","Z","a","AB","",".","#"])
    T=lambda: C(["runner","box","fort","camp","fort","zz",""]); I=lambda: C(["point_1","point_2","a0","a1","b1","zz","new","n2"])
    def S(d):
        k=R.random()
        if k<.5: d["rect"]=[X(),Z(),X(),Z()]
        elif k<.95: d["circle"]=[X(),Z(),C([0,1,3,7.9])][:C([3,3,3,2])]
        return d
    def fr(d):
        d["mapPath"]=MP[0] if R.random()<.95 else "zz"; d["expectedRevision"]=MP[1] if R.random()<.95 else C(["1",3]); return d
    def spot(d):
        if R.random()<.2: d["dir"]=C([[0,1,0],[.3,.4,-.8],[1,2],[1,1,1.0]])
        else:
            for kk,f in (("face",lambda:C([0,1,2,3,4,5,5.0,6,-1])),("x",lambda:C([0,8,round(R.uniform(0,8),2)])),("y",lambda:C([0,8,R.randint(0,8),round(R.uniform(0,8),2)]))): o(d,kk,f,.96)
        return d
    body=lambda: C(["x"]*9+["sun","0","1","zz"]); at=lambda: C([{"body":"x","face":R.randint(0,5),"x":R.randint(0,8),"y":round(R.uniform(0,8),2)},{"body":"x","face":R.randint(0,5),"x":2,"y":3},{"body":"sun","face":1,"x":1,"y":1},{"body":"x","face":2,"x":99,"y":1},5])
    FO=lambda: C([None,{"species":[{"id":1},{"id":2}],"plants":[{"species":1,"key":C([1,2,7]),"at":{"body":"x","face":0,"x":2,"y":3}},{"species":2,"key":8,"entity":"m1"},{"species":1,"key":9,"habit":"shrub","at":{"body":"x","face":3,"x":2.5,"y":3}}]},{"species":[{"id":1}],"plants":[]},{"species":[{"id":1}]},{"bad":1}])
    k=C(MODE.split()) if MODE else C("paint paint level height field area area rl rn rp place place place list update update delete road road player player premove check undo undo redo info info ascii get get set set resize height2 mirror new open save list2".split()); d={}
    if k=="sc":
        d={"body":body(),"op":C(["raise","lower","smooth","flatten","noise","set","erode","stamp","q"][:C([6,6,6,9])])}; o(d,"radius",lambda:C([1,2.5,4,0])); o(d,"strength",lambda:C([1,.3,-2,5.5])); o(d,"seed",lambda:C([1,77,-3,2.7])); o(d,"detail",lambda:C([True,False])); o(d,"hardness",lambda:C([0,1,.5]))
        if R.random()<.25: d["points"]=[[R.randint(0,8),round(R.uniform(0,8),2)] for _ in range(R.randint(0,3))]; o(d,"face",lambda:C([0,3,7]))
        else: spot(d)
        return "terrain_sculpt",d
    if k=="pa": d=spot({"body":body(),"kind":C(["ground","water","blocked","nobuild","shallow","ramp","rock","g","7","cliff",""])}); o(d,"radius",lambda:C([1,2.5,6])); return "terrain_paint",d
    if k=="ma": d=spot({"body":body(),"layer":C([0,1,2,3,-1,9])}); o(d,"radius",lambda:C([1,2.5,6])); return "terrain_material",d
    if k=="de": d={"body":body()}; o(d,"action",lambda:C(["info","create","create","remove","q"]),.9); o(d,"scale",lambda:C([1,2,4,8,99,0,-3])); return "terrain_detail",d
    if k=="pi": return "planet_info",{}
    if k=="fg": return "planet_forest_get",{}
    if k=="fset": d=fr({"forest":FO(),"catalog":C([None,None,None,{"species":[{"id":1}]},{"species":[]},{"species":[{"id":1,"preset":"oak"}]}])}); 
    if k=="fset":
        if R.random()<.05: d.pop("catalog")
        return "planet_forest_set",d
    if k=="fpl":
        d=fr({"species":C([1,1,1,2,0,1.5,3,"a"])}); o(d,"habit",lambda:C(["tree","shrub","grass","q"])); o(d,"ageTicks",lambda:C([5,-1,1.5])); 
        if R.random()<.7: d["at"]=at()
        if not "at" in d or R.random()<.1: d["entity"]=C(["m1","m2","zz"])
        return "planet_forest_plant",d
    if k=="fmv": d=fr({"species":C([1,1,2]),"key":C([1,2,7,8,9,3,0,1.5])}); o(d,"at",at,.95); return "planet_forest_move",d
    if k=="frm": return "planet_forest_remove",fr({"species":C([1,1,2]),"key":C([1,2,7,8,9,3])})
    if k=="gp": return "gen_presets",{}
    if k=="gd": return "map_generation_disable",{}
    if k in("gm","gb"):
        d={"preset":C(["classic","islands","continents","city","canyons","highlands","rocky","ocean","moon","zz"])}; 
        o(d,"seed",lambda:C([1,5,77.9,9007199254740993,-4])); o(d,"seedText",lambda:C(["9223372036854775807","0012","9223372036854775808","-1","","x","7"]),.2); o(d,"players",lambda:C([1,2,3,4,9,0])); o(d,"symmetry",lambda:C(["none","point","mirror","q"])); o(d,"params",lambda:C([{},{"size":[24,24],"water":.3},'{"trees":0.5}',"bad",{"relief":2.50}])); o(d,"useTemplate",lambda:C([True,False])); o(d,"keepSize",lambda:True)
        d["mode"]=C(["match","fixed","bake","bake","q"]) if R.random()<.8 else "bake"; return "map_generate",d
    if k=="paint": return "terrain_paint",S({"kind":C(["water","ground","blocked","cliff","#","g","7","xx","","road","R","ramp"])})
    if k=="level": return "terrain_level",S({"level":C([0,1,3,12,-2])})
    if k=="height": o(d,"delta",lambda:C([5,-3,0]),.8); return "terrain_height",S(d)
    if k=="field": d={"resource":C(["ore","ore","fuel","zz","gold"])}; o(d,"amount",lambda:C([0,5,12,-1])); return "terrain_level",S({"level":1})
    if k=="area":
        d={"action":C(["create","edit","edit","remove","q"]),"name":C(["a","b","c",""])}; o(d,"newName",lambda:C(["c","d","a",""])); o(d,"rect",lambda:C([[1,2,3,4],[1.5,2,3,4.25],[1,2,0,4],[1,2,3],["a",1,2,3]]),.85); return "map_area",d
    if k=="rl": return "region_list",{"letter":L()}
    if k=="rn": return "region_name",{"letter":L(),"name":C(["Север","","x"*257,"y",3])}
    if k=="rp": d={"letter":L()}; o(d,"name",lambda:C(["Юг","q"])); return "region_paint",S(d)
    if k=="place":
        d={"type":T(),"x":X(),"z":Z()}; o(d,"owner",lambda:C([1,2,-1,0,3])); o(d,"id",I); o(d,"garrison",lambda:C([4,0,-1])); o(d,"amount",lambda:C([2.5,300,.1234567])); o(d,"count",lambda:C([1,5,13,300])); o(d,"spread",lambda:C([.5,3.3])); return "entity_place",d
    if k=="list": o(d,"type",T); o(d,"owner",lambda:C([0,1,2])); o(d,"rect",lambda:[X(),Z(),X(),Z()]); return "entity_list",d
    if k in("update","delete"):
        if k=="delete" and R.random()<.4: d["all"]=True; o(d,"type",T); o(d,"owner",lambda:C([0,1,2])); o(d,"rect",lambda:[X(),Z(),X(),Z()]); return "entity_delete",d
        if R.random()<.5: d["id"]=I()
        else: o(d,"index",lambda:C([0,1,2,5,99,-1]),.95)
        if k=="delete": return "entity_delete",d
        s={}; o(s,"type",T,.3); o(s,"owner",lambda:C([0,1,2])); o(s,"x",X); o(s,"z",Z); o(s,"id",I,.2); o(s,"garrison",lambda:C([3,-1])); o(s,"amount",lambda:C([1.26,-1,50])); o(s,"level",lambda:C([None,3,{"a":[1]}])); o(s,"inventory",lambda:C([None,{"wood":20}])); d["set"]=s; return "entity_update",d
    if k=="road": f=lambda:C([0,1,2,3,I(),I(),99,-1,None]); return "road_toggle",{"a":f(),"b":f()}
    if k=="player":
        d={"player":C([1,2,2,3,5,16,17,0])}; o(d,"name",lambda:C(["Ann","Вася",""])); o(d,"team",lambda:C([1,2,9])); o(d,"faction",lambda:C(["f1",""])); o(d,"start",lambda:C([[X(),Z()],[1,2,3],None,{"body":"x"},{"body":"x","face":C([1,5,6,1.5]),"x":C([1,8,9]),"y":2.5},{"body":"sun","face":1}])); o(d,"waves",lambda:C([True,False])); o(d,"resources",lambda:C([{"fuel":5},{"ore":1.256,"fuel":3},{}])); o(d,"ai",lambda:C([{},{"preset":"hard"},{"thinkTicks":5},{"aggression":2}])); return "player_set",d
    if k=="premove": return "player_remove",{"player":C([1,2,3,0,9])}
    if k=="check": return "map_validate",{}
    if k in("undo","redo"): return k,{}
    if k=="info": return "map_info",{}
    if k=="ascii": o(d,"maxWidth",lambda:C([10,64,300])); return "map_ascii",d
    P=lambda: C(["players","players[0]","players[1].name","entities[1]","entities[1].pos[0]","areas","areas.a","areas/b[2]","waves","waves[0].route","triggers[0].event","name","size","size[0]","roadsOnly","terrain.rows[2]","zz","zz.y","world","world.bodies[0].terrain","world.bodies[0].radius","regions.names","[0]","entities[99]","victory","terrain",""])
    if k=="get": o(d,"path",P,.8); o(d,"includeTerrain",lambda:C([True,False])); return "map_get",d
    if k=="set": return "map_set",{"path":C([P(),P(),"name","roadsOnly","victory.time","players[1].name","entities[0].pos","custom.a[2].b"]),"value":C(["txt",5,1.5,True,None,[1,2],[3.123,4.5],{"a":1},[]])}
    if k=="resize": return "map_resize",{"width":C([w,w+3,2,20]),"height":C([h,h-2,12])}
    if k=="height2": return "map_heightfield",{"enabled":C([True,True,False])}
    if k=="resize2": return "map_info",{}
    if k=="mirror": return "map_mirror",{"mode":C(["horizontal","point","q"])}
    if R.random()<.5: return "map_info",{}
    if k=="new": d={"width":C([w,4,30]),"height":C([h,9])}; o(d,"name",lambda:"Новая"); return "map_new",d
    if k=="open": return "map_open",{"file":C(["maps/m.json","maps/x.json","maps/none.json","game.json"])}
    if k=="save": o(d,"file",lambda:C(["maps/x.json","maps/y.json"])); o(d,"addToGame",lambda:True,.6); o(d,"title",lambda:"T"); return "map_save",d
    return "map_list",{}
READ=re.compile("planet_info|planet_forest_get|gen_presets|map_(info|ascii|get|list|valid|open|save|new)|entity_list|region_list")
for g in range(N):
    with tempfile.TemporaryDirectory() as t:
        S=[]; R=random.Random(seed*1000+g)
        for i,b in enumerate(("@WORK@/old",B)):
            p=Path(t)/str(i)/"p"; p.parent.mkdir(); w,h=make(p,random.Random(seed*1000+g)); S.append((p,Srv(b,p)))
        for c in range(40):
            if g in HALF: break
            st=S[0][1].call('planet_forest_get',{})[1] if 'fset' in MODE else {}; MP[:]=[st.get('mapPath',''),st.get('revision','')] if isinstance(st,dict) else ['','']
            q=gen(R,w,h); r=[]
            for p,s in S:
                qq=(q[0],json.loads(json.dumps(q[1]).replace(str(S[0][0]),str(p)))); rv=rev(s)
                if 'expectedRevision' in qq[1] and qq[1]['expectedRevision']==MP[1]: qq[1]['expectedRevision']=rv
                e,x=s.call(*qq)
                if e and s is S[0][1] and rev(s)!=rv: s.call('undo',{}); fixed+=1; HALF.append(g)
                if q[0]=='map_generation_disable' and x is True: x={'ok':True}
                r.append((e,json.dumps(x,ensure_ascii=False).replace(str(p)+"/","")))
                if not READ.match(q[0]) and not e: r[-1]+=(bare(s.call("map_get",{"includeTerrain":True})[1]),)
            r=[tuple(RV.sub('',z) if isinstance(z,str) else z for z in y) for y in r]
            n+=1; err='"error"' in r[0][1][:40]; errs+=err; EE[q[0]+': '+r[0][1][:110]]+=err; kinds[q[0]]+=1; okk[q[0]]+=not err
            F=[{str(z.relative_to(p)):z.read_bytes() for z in p.rglob("*") if z.is_file() and ".nemi" not in str(z) and "-cache" not in str(z)} for p,_ in S]
            if r[0][0] and r[1][0] and r[0]!=r[1] and F[0]==F[1]: oth[q[0]+r[0][1][:70]+' -> '+r[1][1][:70]]+=1; continue
            if r[0]!=r[1] or F[0]!=F[1]:
                bad+=1
                if bad<int((sys.argv+["15"])[3]):
                    print(g,c,q[0],json.dumps(q[1],ensure_ascii=False)[:300]); a,b="|".join(map(str,r[0])),"|".join(map(str,r[1])); j=next((i for i,(x,y) in enumerate(zip(a,b)) if x!=y),0); j=max(0,j-60)
                    print("  OLD",a[j:j+260],"\n  NEW",b[j:j+260],"\n  FILES",[(k,len(F[0].get(k)or b""),len(F[1].get(k)or b"")) for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)])
                if F[0]!=F[1] or r[0][2:]!=r[1][2:]: break
        for p,s in S: s.call('map_save',{'file':'maps/end.json'})
        F=[{str(z.relative_to(p)):z.read_bytes() for z in p.rglob('*') if z.is_file() and '.nemi' not in str(z) and '-cache' not in str(z)} for p,_ in S]
        if F[0]!=F[1] and g not in HALF: bad+=1; print('END FILES',g,[k for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)])
        for _,s in S:
            if s.end(): print("EXIT",g); bad+=1
print(n,"calls",errs,"errors",bad,"differ",fixed,"half-made"); print({k:(okk[k],v) for k,v in kinds.items()})

if len(sys.argv)>4: print('\n'.join(f'{v} {k}' for k,v in EE.most_common(45) if v))

print('OTHER ERROR',*oth.items(),sep='\n')
