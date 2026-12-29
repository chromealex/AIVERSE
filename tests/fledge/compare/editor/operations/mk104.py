import sys,json,random,tempfile,shutil,collections,struct,zlib,math
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
import mk99
seed,N=int(sys.argv[1]),int(sys.argv[2]); B="@WORK@/new101"; n=bad=errs=0; kinds=collections.Counter(); okk=collections.Counter()
def png(path,side,px,deep=8,ch=3):
    raw=b"".join(b"\0"+b"".join(px(x,y) for x in range(side)) for y in range(side)); c=lambda k,d: struct.pack(">I",len(d))+k+d+struct.pack(">I",zlib.crc32(k+d))
    path.write_bytes(b"\x89PNG\r\n\x1a\n"+c(b"IHDR",struct.pack(">IIBBBBB",side,side,deep,2 if ch==3 else 0,0,0,0))+c(b"IDAT",zlib.compress(raw))+c(b"IEND",b""))
def pics(d):
    S=96; st=[(random.Random(i).random()*S,random.Random(i+99).random()*S,5+3*random.Random(i+7).random()) for i in range(6)]
    def h(x,y): return max([0]+[math.sqrt(max(0,1-((x-a)**2+(y-b)**2)/(r*r))) for a,b,r in st])
    png(d/"c.png",S,lambda x,y: bytes([200,180,150] if h(x,y)>0 else [60,70,50])); png(d/"h.png",S,lambda x,y: bytes([int(h(x,y)*255)]*3)); png(d/"g16.png",40,lambda x,y: struct.pack(">H",(x*1500+y*31)&65535),16,1)
    png(d/"n.png",S,lambda x,y: bytes([128+int(max(-120,min(120,(h(x-1,y)-h(x+1,y))*90))),128+int(max(-120,min(120,(h(x,y-1)-h(x,y+1))*90))),220])); (d/"bad.png").write_text("no")
PD=Path(tempfile.mkdtemp()); pics(PD)
def make(p,R):
    w,h=mk99.make(p,R); g=json.loads((p/"game.json").read_text()); r=json.loads((p/"rules.json").read_text()); m=json.loads((p/"maps/m.json").read_text())
    T={"style":R.choice(["classic","smooth"]),"layers":[{"id":"grass","texture":"c.png","normal":"n.png","scale":4},{"id":"rock","texture":"c.png","scale":R.choice([2,3.3]),"stochastic":True},{"id":"sand","texture":"zz.png"}],"cells":{"rock":"rock","blocked":{"layer":"sand"},"grass":"grass","shallows":"zz"},"cover":R.choice(["amount",{"field":"fuel","lift":1},{"ice":{"field":"fuel","a":1}}]),"groundCover":R.choice([None,{"radius":9,"kinds":[{"id":"a","model":"f.glb","perCell":{"grass":.123456}},{"id":"b","stones":"q.json","layer":"rock"}]}])}
    if T["groundCover"] is None: T.pop("groundCover")
    if R.random()<.6: r["terrain"]=T
    if R.random()<.6: g["terrain"]={**(T if R.random()<.5 else {}),**R.choice([{},{"cover":{"ice":{"b":2},"lift":.5}},{"water":"nereid"},{"water":{"floodMax":2}}])}
    r["fields"]["snow"]={"type":"fixed","max":5}
    if R.random()<.3: r.setdefault("terrain",{})["model"]="heightfield"
    m["rows"]=["".join(R.choice("....#~.") if R.random()<.3 else "." for _ in range(w)) for _ in range(h)]
    if R.random()<.5: m["levels"]=["".join(str((x//6+y//5)%3) for x in range(w)) for y in range(h)]
    if R.random()<.3: m["terrainMaterial"]=["01x3"]*(h-2)
    if R.random()<.4: m["erosionZones"]=[{"id":"z","shape":"circle","x":1,"z":2,"radius":3,"coefficient":2}]
    for f in PD.iterdir(): shutil.copy(f,p/f.name)
    for f,d in (("game.json",g),("rules.json",r),("maps/m.json",m)): (p/f).write_text(json.dumps(d))
    return w,h
def gen(R,w,h):
    C=R.choice; o=lambda d,k,f,q=.35: d.__setitem__(k,f()) if R.random()<q else None
    X=lambda: C([R.randint(-2,w+2),round(R.uniform(0,w),3)]); Z=lambda: C([R.randint(-2,h+2),round(R.uniform(0,h),2)]); P=lambda: [[X(),Z()] for _ in range(R.randint(1,4))]
    k=R.randint(0,27); d={}
    if k<7:
        d={"op":C(["raise","lower","smooth","flatten","noise","set","erode","stamp"])}; 
        if R.random()<.4: d["points"]=P()
        else: d["x"]=X(); o(d,"y",Z,.95)
        o(d,"radius",lambda:C([1,2.5,7,.1])); o(d,"strength",lambda:C([.3,2,-1,5.5])); o(d,"detail",lambda:C([True,False])); o(d,"hardness",lambda:.7); o(d,"seed",lambda:C([5,-4])); o(d,"stamp",lambda:C(["crater","mesa","h.png","g16.png","bad.png","none.png"])); o(d,"angle",lambda:C([30,-77.5])); return "terrain_sculpt",d
    if k<9: o(d,"points",P,.6); o(d,"grid",lambda:C([0,3,-1,50])); return "terrain_heights",d
    if k<12: d={"layer":C([0,1,2,3,-1,7]),"x":R.randint(-2,w),"y":R.randint(-2,h)}; o(d,"radius",lambda:C([0,1,4,-1])); return "terrain_material",d
    if k<13: d={"file":C(["e.png","sub/no/e.png","../e.png"])}; o(d,"scale",lambda:C([20,3.3])); o(d,"detail",lambda:True); return "heightmap_export",d
    if k<14: d={"file":C(["g16.png","h.png","bad.png","no.png","e.png","../q"])}; o(d,"scale",lambda:C([20,3.3])); o(d,"offset",lambda:-1.5); o(d,"detail",lambda:True); o(d,"detailScale",lambda:C([2,99,-1])); return "heightmap_import",d
    if k<16: d={"action":C(["info","info","create","remove","x"])}; o(d,"scale",lambda:C([1,2,8,99])); return "terrain_detail",d
    if k<17: return "terrain_season_get",{}
    if k<19:
        for a,v in (("snowField",["snow","fuel","","creep","zz"]),("snowMode",["amount","physis","q"]),("snowLift",[1,.5,3]),("iceField",["snow",""]),("iceMode",["physis"]),("floodMax",[2.5,11]),("modelSnow",[50,-1])): o(d,a,lambda:C(v),.25)
        return "terrain_season_set",d
    if k<20: o(d,"layer",lambda:C([0,1,2,5,-1]),.7); o(d,"stochastic",lambda:C([True,False]),.8); return "terrain_layer_tiling",d
    if k<21: o(d,"cover",lambda:C([None,{"radius":5,"kinds":[{"id":"q","model":["a.glb","b.glb"],"perCell":{"grass":1,"rock":.33333},"bend":.4},{"id":"w"}],"tread":{"recover":7.12345}},{}]),.6); return "terrain_ground_cover",d
    if k<22:
        d={"layer":C([0,"grass","rock",1,"sand",9,"zz"])}; o(d,"height",lambda:C(["h.png","no.png"]),.5); o(d,"depth",lambda:C([.4,-1,9])); o(d,"minSize",lambda:C([.1,.02])); o(d,"maxSize",lambda:C([1,.1,9])); o(d,"castShadow",lambda:C([True,False])); o(d,"apply",lambda:C([True,False])); return "terrain_picture_stones",d
    if k<24:
        d={"layer":C([0,1,3,9,-1])}
        if R.random()<.4: d["points"]=P()
        else: d["x"]=X(); o(d,"y",Z,.95)
        o(d,"radius",lambda:C([1,3.5])); o(d,"strength",lambda:C([.5,2])); o(d,"hardness",lambda:.9); return "terrain_paint_material",d
    if k<26:
        d={"x":X(),"z":Z(),"radius":C([2,5,12.5])}; o(d,"types",lambda:C([["runner","box"],["fort"],["zz"],[]]),.9); o(d,"type",lambda:"camp",.2); o(d,"mode",lambda:C(["add","erase","q"]),.4); o(d,"owner",lambda:2)
        for a,v in (("density",[20,100,0]),("spacing",[0,.5,3]),("maxSlope",[5,90]),("minHeight",[0,1]),("maxHeight",[2]),("scaleMin",[.5,1]),("scaleMax",[2,1]),("randomYaw",[False,True]),("seed",[7,4000000000,-3])): o(d,a,lambda:C(v),.3)
        return "terrain_scatter",d
    if k<27: return C([("erosion_zones",{}),("erosion_zone_delete",{"id":C(["z","q"])}),("erosion_zone_set",{"id":C(["z","q",""]),"x":3,"z":4.5,**C([{},{"radius":5},{"points":[[1,1],[5,1],[4,6]]},{"points":[[1,1]]},{"soil":"clay","coefficient":3.25},{"coefficient":10},{"shape":"polygon"}])})])
    return C([("undo",{}),("redo",{})])
import re
EDIT=re.compile("terrain_|erosion|heightmap_import|undo|redo")
for g in range(N):
    with tempfile.TemporaryDirectory() as t:
        S=[]; R=random.Random(seed*1000+g)
        for i,b in enumerate(("@WORK@/old",B)):
            p=Path(t)/str(i)/"p"; p.parent.mkdir(); w,h=make(p,random.Random(seed*1000+g)); S.append((p,Srv(b,p)))
        for c in range(40):
            q=gen(R,w,h); r=[]
            for p,s in S:
                e,x=s.call(*q); r.append((e,json.dumps(x,ensure_ascii=False).replace(str(p)+"/","")))
                if EDIT.match(q[0]) and not e: s.call("map_save",{})
            n+=1; err='"error"' in r[0][1][:40]; errs+=err; kinds[q[0]]+=1; okk[q[0]]+=not err
            F=[{str(z.relative_to(p)):z.read_bytes() for z in p.rglob("*") if z.is_file() and ".nemi" not in str(z) and "-cache" not in str(z)} for p,_ in S]
            if r[0]!=r[1] or F[0]!=F[1]:
                bad+=1
                if bad<int((sys.argv+["15"])[3]):
                    print(g,c,q[0],json.dumps(q[1],ensure_ascii=False)[:300]); a,b=r[0][1],r[1][1]; j=next((i for i,(x,y) in enumerate(zip(a,b)) if x!=y),0); j=max(0,j-60)
                    print("  OLD",a[j:j+260],"\n  NEW",b[j:j+260],"\n  FILES",[(k,len(F[0].get(k)or b""),len(F[1].get(k)or b"")) for k in {*F[0],*F[1]} if F[0].get(k)!=F[1].get(k)])
                if F[0]!=F[1]: break
        for _,s in S:
            if s.end(): print("EXIT",g); bad+=1
print(n,"calls",errs,"errors",bad,"differ"); print({k:(okk[k],v) for k,v in kinds.items()})
