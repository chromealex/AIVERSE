import re,sys,json,tempfile,random,time,os,base64,io,shutil
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed=int(sys.argv[1]); R=random.Random(seed); N=int(sys.argv[2]); n=bad=0; E={}; T0=time.time(); c=R.choice
import zlib,struct
def png(w,h,f):
    raw=b"".join(b"\0"+b"".join(bytes(f(x,y)) for x in range(w)) for y in range(h))
    ch=lambda t,d: struct.pack(">I",len(d))+t+d+struct.pack(">I",zlib.crc32(t+d))
    return b"\x89PNG\r\n\x1a\n"+ch(b"IHDR",struct.pack(">IIBBBBB",w,h,8,6,0,0,0))+ch(b"IDAT",zlib.compress(raw))+ch(b"IEND",b"")
pics=[png(40,60,lambda x,y:(200,30,30,255) if 8<x<8+y//2 and 5<y<55 else (0,0,0,0)),png(30,30,lambda x,y:(255,255,255,255) if (x-15)**2+(y-15)**2>90 else (20,40,60,255)),png(8,8,lambda x,y:(0,0,0,0))]
b64=[base64.b64encode(p).decode() for p in pics]
t=Path(tempfile.mkdtemp()); S=[]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    p=t/str(i)/"p"; p.mkdir(parents=True)
    (p/"game.json").write_text(json.dumps({"name":"W","module":"actor","rules":"rules.json","maps":[{"name":"Map","file":"map.json"}]})); (p/"rules.json").write_text(json.dumps({"actor":{"tickRate":60,"maxPlayers":2,"mode":"deathmatch"}}))
    (p/"map.json").write_text(json.dumps({"players":[{"team":1},{"team":2}],"spawns":[[4,2,4],[8,2,4]],"colliders":[]}))
    for k,q in enumerate(pics): (p/f"p{k}.png").write_bytes(q)
    (p/"bad.png").write_bytes(b"no")
    if seed%3==1:
        d=p/"models/packs"; d.mkdir(parents=True); (d/"zz.pack.json").write_text("{"); (d/"yy.pack.json").write_text('{"id":"Y Y","title":"T","models":[1,2]}'); (d/"xx.pack.json").write_text('[1]'); (d/"ww.pack.json").write_text('{"id":"ww","version":5}'); (d/"v.txt").write_text('{}')
    S.append((p,Srv(b,p)))
W=set()
def files(p): return {str(f.relative_to(p)):f.read_bytes() for f in p.rglob("*") if f.is_file()}
def go(name,a):
    global n,bad
    r=[s.call(name,a) for p,s in S]; n+=1
    x,y=[json.dumps(v,ensure_ascii=False).replace(str(p),"") for v,(p,_) in zip(r,S)]
    k=name+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1
    if x!=y:
        words=r[0][0] and r[1][0]; bad+=not words
        if not words or (x,y) not in W:
            W.add((x,y)); j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("words" if words else "DIFF",name,json.dumps(a)[:200],"\n OLD",x[max(0,j-80):j+200],"\n NEW",y[max(0,j-80):j+200])
    return r[0][1]
kinds=["building","room","stairs","fence","tree","bush","rock"]
def seedv(): return c([1,2,3,99,0,2147483647]*4+[-1,2147483648,1.5,"x",None,1e30])
def gen():
    a={"kind":c(kinds*4+["zz",5]),"seed":seedv()}
    if R.random()<.2: del a["seed"]
    if R.random()<.5: a["parameters"]=c([{},{"width":4},{"height":3},{"style":"zz"},{"steps":5},5,{"floors":2},{"length":6}])
    if R.random()<.3: a["vary"]=c([True,False,1])
    if R.random()<.4: a["expanded"]=c([True,False,1,None])
    if R.random()<.15: a["path"]=c([[[0,0,0],[4,0,0],[4,0,4]],{"points":[[0,0,0],[3,0,1]]},5,"x"])
    if R.random()<.2: a["options"]=c([{"vary":False},{"expanded":False},{"zz":1},5])
    return a
names=["a","b","c"]; REV={}
def pack():
    p={"id":c(["pk","pk2","P K","","p-1"][:R.choice([2,5])]),"title":"Pack","version":c(["1.0.0","2.1.0","x"]),"summary":"s","description":"d","license":c(["MIT"]*6+["zz"]),"authors":["me"],"models":[{"name":c(names+["q"][:R.randint(0,1)]),"title":"M"} for _ in range(R.choice([1,1,1,2,0]))]}
    if R.random()<.3: p["thumbnails"]=False
    if R.random()<.3: p["lod"]=c([False,{"levels":[{"ratio":.5,"maxPixels":100}]},5])
    if R.random()<.1: del p[c(list(p))]
    return p
go("modeling_generators",{})
for nm in names[:2]: go("modeling_generate",{"kind":c(["stairs","fence","rock"]),"name":nm,"expanded":c([True,False])})
def pic(a,p):
    if R.random()<p:
        a.update(c([{"picture":c(b64)},{"picture":"data:image/png;base64,"+c(b64)},{"picturePath":c(["p0.png","p1.png","p2.png"])},{"picture":c(b64)},{"picturePath":c(["bad.png","no.png","../x","","/p0.png","."])},{"picture":c(["!!","data:x","",5])},{"picturePath":5}]))
        for k,v in {"fit":["height","width","stretch","zz",5],"bands":[4,8,0,"x"],"mode":["auto","alpha","color","q"],"threshold":[10,60,"x"],"minArea":[0,.1],"keepLargest":[True,False,1],"fillHoles":[True,False],"background":[[255,255,255],[1],5],"height":[],"tolerance":[1,3,0,"x"],"samples":[8,32,1,"x",2.5]}.items():
            if v and R.random()<.2: a[k]=c(v)
    return a
for i in range(N):
    k=R.random()
    if k<.3: go("modeling_generate",{**gen(),**({"name":c(names+["bad name",""]),**({"expectedRevision":c([1,1,2,3,"x"])} if R.random()<.7 else {})} if R.random()<.5 else {})})
    elif k<.42: go("modeling_variants",{**gen(),**({"count":c([1,2,3,0,65,"x",2.7])} if R.random()<.95 else {}),**({"summary":c([True,False,5])} if R.random()<.5 else {})})
    elif k<.6:
        a={"name":c(names+["zz"])} if R.random()<.7 else {"document":c([{},{"nodes":[]},{"version":1,"parameters":{"w":2},"nodes":[{"id":"a","geometry":{"kind":"box","size":["$w",1,1]}}]},{"version":1,"nodes":[{"id":"a","geometry":{"kind":"sphere","radius":1}}]},5])}
        for q,v in {"view":["front","left","iso","custom","zz",5],"yaw":[.5,1,"x"],"pitch":[.2],"projection":["ortho","perspective","z"],"fov":[30,500],"width":[64,100,7,"x"],"height":[64,3000],"margin":[.1,.9],"outline":[True,False,2],"parameters":[{},{"w":3},{"zz":1},5]}.items():
            if R.random()<(.8 if q=="width" else .2): a[q]=c(v)
        go("modeling_view",pic(a,.6))
    elif k<.72:
        a=pic({},.95)
        if R.random()<.5: a["height"]=c([1,2.5,.3,0,-1,"x"])
        go("modeling_reference",a)
    elif k<.78: go("modeling_outline",c([{},{"geometry":5},{"geometry":{"kind":"text","text":c(["Ab","",".","日"]),"height":1,"depth":.2}},{"geometry":{"kind":"outline","depth":.1,"contours":[[[0,0],[1,0],[1,1]]]}},{"geometry":{"kind":"zz"}},{"geometry":{"kind":"svg","path":"no.svg"}}]))
    elif k<.82: go("modeling_pack_list",{})
    elif k<.88: go("modeling_pack_get",c([{"id":c(["pk","pk2","no","A",5,""])},{"pack":pack()},{}]))
    elif k<.94: go("modeling_pack_save",{"pack":pack() if R.random()<.95 else 5})
    elif k<.98: go("modeling_pack_export",{**c([{"id":c(["pk","pk2","no",""])},{"pack":pack()}]),**({"previews":c([{"a":b64[0],"b":"data:image/png;base64,"+b64[1]},{"a":"!!"},{"a":5},5])} if R.random()<.6 else {})})
    else: go("modeling_pack_publish",{"id":c(["pk","pk2","no",""]),**({"repo":"me/x"} if R.random()<.3 else {}),**({"confirm":"bad"} if R.random()<.3 else {})})
F=[files(p) for p,s in S]
if F[0]!=F[1]:
    d=[k for k in set(F[0])|set(F[1]) if F[0].get(k)!=F[1].get(k)]; print("FILES",len(d),d[:6]); 
print(seed,n,"calls",bad,"differ",round(time.time()-T0),"s",len(F[0]),"files",E if seed==1 else "")
