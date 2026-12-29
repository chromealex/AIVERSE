import random,json,sys,os
def make(seed,big=False):
    R=random.Random(seed); u=lambda a,b: round(R.uniform(a,b),3); ch=R.choice; p=lambda q:R.random()<q
    nb=R.randint(20,60) if big else R.randint(1,12); bones=[{"name":"b0"}]
    if p(.3): bones[0].update(x=u(-5,5),rotation=u(-90,90),scaleX=u(-2,2))
    for i in range(1,nb):
        b={"name":f"b{i}","parent":f"b{R.randint(max(0,i-4),i-1)}","length":u(0,20) if p(.8) else 0,"x":u(-20,20),"y":u(-20,20)}
        if p(.7): b["rotation"]=u(-400,400)
        if p(.3): b["scaleX"]=u(-2,2)
        if p(.3): b["scaleY"]=u(-2,2)
        if p(.2): b["shearX"]=u(-40,40)
        if p(.2): b["shearY"]=u(-40,40)
        if p(.3): b["transform"]=ch(["onlyTranslation","noRotationOrReflection","noScale","noScaleOrReflection","normal"])
        if p(.05): b["inheritRotation"]="false"
        if p(.1): b["skin"]=True
        bones.append(b)
    B=lambda:f"b{R.randrange(nb)}"
    ns=R.randint(12,30) if big else R.randint(1,8); slots=[]
    skins=[{"name":"default","attachments":{}},{"name":"red","attachments":{}}]
    if p(.5): skins[1]["bones"]=[B() for _ in range(3)]
    regs=["r0","r1","r2"]; col=lambda:"%08x"%R.randrange(1<<32) if p(.7) else "%06x"%R.randrange(1<<24)
    kinds={}
    def verts(n,weighted):
        if not weighted: return [u(-20,20) for _ in range(2*n)]
        o=[]
        for _ in range(n):
            k=R.randint(1,3); o.append(k); w=[R.random() for _ in range(k)]; s=sum(w)
            for q in w: o+= [R.randrange(nb),u(-20,20),u(-20,20),round(q/s,4)]
        return o
    def clipv(n):
        import math
        return sum(([round(15*math.cos(6.2832*i/n)*u(.5,1.4),3),round(15*math.sin(6.2832*i/n)*u(.5,1.4),3)] for i in range(n)),[])
    for i in range(ns):
        s={"name":f"s{i}","bone":B()}; 
        if p(.4): s["color"]=col()
        if p(.4): s["blend"]=ch(["additive","multiply","screen","normal"])
        for sk in (0,1):
            if sk and p(.6): continue
            at={}
            for nm in R.sample(["x","y","z"],R.randint(1,3)):
                k=R.random()
                if k<.4: a={"width":u(1,30),"height":u(1,30),"path":ch(regs+["gone"]) if p(.95) else "gone"}; 
                elif k<.72:
                    n=R.randint(3,9); a={"type":"mesh","path":ch(regs),"uvs":[u(0,1) for _ in range(2*n)],"triangles":[R.randrange(n) for _ in range(3*R.randint(1,n))],"vertices":verts(n,p(.5)),"hull":3}
                elif k<.85: n=R.randint(3,7); a={"type":"clipping","vertexCount":n,"vertices":clipv(n) if p(.8) else verts(n,p(.5))}; a.update({"end":f"s{R.randrange(ns)}"} if p(.8) else {})
                elif k<.97: n=3*R.randint(2,5); a={"type":"path","vertexCount":n,"vertices":verts(n,p(.4)),"lengths":sorted(u(5,200) for _ in range(n//3)),"closed":p(.4),"constantSpeed":p(.6)}
                else: a={"type":ch(["point","boundingbox"]),"vertexCount":3,"vertices":verts(3,False)}
                if k<.4:
                    for q in("x","y"): 
                        if p(.5): a[q]=u(-9,9)
                    if p(.4):a["rotation"]=u(-180,180)
                    if p(.3):a["scaleX"]=u(-2,2)
                if k<.72 and p(.3): a["color"]=col()
                at[nm]=a; kinds[(sk,i,nm)]=a
            skins[sk]["attachments"][f"s{i}"]=at
        if p(.9): s["attachment"]=ch("xyz")
        slots.append(s)
    # linked meshes
    ms=[k for k,a in kinds.items() if a.get("type")=="mesh"]
    for (sk,i,nm) in ms[:3]:
        if p(.5): skins[1]["attachments"].setdefault(f"s{i}",{})["l"]={"type":"linkedmesh","parent":nm,"path":ch(regs),"deform":p(.6),**({"skin":"default"} if sk==0 else {"skin":"red"})}
    d={"skeleton":{"spine":"4.0.64","x":u(-9,9),"y":u(-9,9),"width":u(0,30),"height":u(1,30)},"bones":bones,"slots":slots,"skins":skins}
    o=0; ik=[];tr=[];pa=[]
    for i in range(R.randint(0,2)):
        c=R.randrange(nb); par=bones[c].get("parent"); ik.append({"name":f"i{i}","order":(o:=o+1),"bones":[par,f"b{c}"] if par and p(.6) else [f"b{c}"],"target":B(),"mix":u(0,1) if p(.7) else 1,"bendPositive":p(.5),"softness":u(0,9) if p(.4) else 0,"stretch":p(.4),"compress":p(.4),"uniform":p(.4)})
    for i in range(R.randint(0,2)):
        t={"name":f"t{i}","order":(o:=o+1),"bones":[B() for _ in range(R.randint(1,2))],"target":B(),"relative":p(.3)}
        for q in("rotation","x","y","scaleX","scaleY","shearY"): 
            if p(.3): t[q]=u(-9,9) if q in("x","y","rotation") else u(-1,1)
        for q in("mixRotate","mixX","mixY","mixScaleX","mixScaleY","mixShearY"):
            if p(.6): t[q]=ch([0,u(0,1),1])
        tr.append(t)
    ps=[i for (sk,i,nm),a in kinds.items() if a.get("type")=="path"]
    for i in range(R.randint(1,2) if ps else 0):
        pa.append({"name":f"p{i}","order":(o:=o+1),"bones":[B() for _ in range(R.randint(1,4))],"target":f"s{ch(ps)}","positionMode":ch(["fixed","percent"]),"spacingMode":ch(["length","fixed","percent","proportional"]),"rotateMode":ch(["tangent","chain","chainScale"]),"rotation":ch([0,u(-90,90)]),"position":u(-.5,1.5) if p(.5) else u(-20,90),"spacing":u(-1,9),"mixRotate":ch([0,1,u(0,1)]),"mixX":ch([0,1,u(0,1)])})
    if ik:d["ik"]=ik
    if tr:d["transform"]=tr
    if pa:d["path"]=pa
    d["events"]={"e0":{"int":3,"string":"hey"},"e1":{"float":1.5}}
    def keys(mk,n=None,ch_=1):
        n=n or R.randint(1,6); t=0; o=[]
        for i in range(n):
            k=mk(); 
            if t: k["time"]=round(t,3)
            t0=t; t+=ch([.1,.3,.55,0]) if p(.95) else 0
            if i<n-1:
                if p(.2): k["curve"]="stepped"
                elif p(.35): k["curve"]=sum(([round(t0+(t-t0)*R.random(),3),u(-2,2),round(t0+(t-t0)*R.random(),3),u(-2,2)] for _ in range(ch_)),[])
            o.append(k)
        return o
    an={}
    for a in range(R.randint(1,3)):
        m={}
        def bt():
            r={}
            for q in R.sample(["rotate","translate","translatex","translatey","scale","scalex","scaley","shear","shearx","sheary"],R.randint(1,4)):
                two=q in("translate","scale","shear"); r[q]=keys((lambda:{"x":u(-3,3),"y":u(-3,3)}) if two else (lambda:{"value":u(-200,200) if q=="rotate" else u(-3,3)}),None,2 if two else 1)
            return r
        m["bones"]={f"b{i}":bt() for i in range(nb) if p(.6 if big else .4)}
        def st():
            r={}
            if p(.5): r["attachment"]=keys(lambda:{"name":ch(["x","y","z","l",None])})
            for q,n,f in(("rgba",4,8),("rgb",3,6),("alpha",1,0)):
                if p(.3): r[q]=keys(lambda:{"color":("%0"+str(f)+"x")%R.randrange(1<<(4*f))} if f else {"value":u(0,1)},None,n)
            return r
        m["slots"]={f"s{i}":st() for i in range(ns) if p(.5)}
        if ik and p(.7): m["ik"]={c["name"]:keys(lambda:{"mix":u(0,1),"softness":u(0,5),"bendPositive":p(.5),"stretch":p(.5)},None,2) for c in ik}
        if tr and p(.7): m["transform"]={c["name"]:keys(lambda:{"mixRotate":u(0,1),"mixX":u(0,1),"mixScaleX":u(0,1),"mixShearY":u(0,1)},None,6) for c in tr}
        if pa and p(.7): m["path"]={c["name"]:{"position":keys(lambda:{"value":u(0,1) if c["positionMode"]=="percent" else u(0,90)}),"spacing":keys(lambda:{"value":u(0,3)}),"mix":keys(lambda:{"mixRotate":u(0,1),"mixX":u(0,1)},None,3)} for c in pa}
        df={}
        for (sk,i,nm),x in kinds.items():
            if x.get("type") in("mesh","path","clipping") and p(.6): df.setdefault(skins[sk]["name"],{}).setdefault(f"s{i}",{})[nm]=keys(lambda:{} if p(.2) else {"offset":R.randint(0,3),"vertices":[u(-5,5) for _ in range(R.randint(1,8))]})
        if df: m["deform"]=df
        if p(.4):
            def od():
                if p(.3): return {}
                i=R.randrange(ns); return {"offsets":[{"slot":f"s{i}","offset":R.randint(-i,ns-1-i)}]}
            m["drawOrder"]=keys(od)
        if p(.6): m["events"]=[{"name":ch(["e0","e1"]),"time":t,**({"int":R.randint(0,9)} if p(.5) else {}),**({"string":"zz"} if p(.3) else {})} for t in sorted(u(0,1.5) for _ in range(R.randint(1,4)))]
        an[f"a{a}"]=m
    d["animations"]=an
    if not big and p(.03): d["bones"][-1]["parent"]="nope"
    if not big and p(.03): d["slots"][0]["bone"]="nope"
    atlas="p.png\nsize: 64, 64\npma: true\nfilter: Linear,Linear\nr0\nbounds: 0,0,16,8\nr1\nbounds: 20,4,8,16\noffsets: 1,2,10,20\nrotate: 90\nq.png\nsize: 128, 64\nr2\nbounds: 5,6,30,20\n"
    ops=[]; A=lambda:f"a{R.randint(0,2)}"
    ops.append(("set",A(),0,1,0))
    for _ in range(30):
        q=R.random()
        if q<.55: ops.append(("step","-",0,0,ch([.016,.05,.2,.5,1.3,u(0,.3)])))
        elif q<.65: ops.append(("set",A(),R.randint(-1,2),int(p(.5)),0))
        elif q<.78: ops.append(("add",A(),R.randint(0,2),int(p(.5)),ch([0,0,u(0,1),-u(0,.4)])))
        elif q<.83: ops.append(("empty","-",R.randint(0,2),0,u(0,.4)))
        elif q<.87: ops.append(("clear","-",R.randint(0,2),0,0))
        elif q<.93: ops.append(("skin",ch(["red","default","none"]),0,0,0))
        elif q<.97: ops.append(("mix",A(),0,0,u(0,.5)))
        else: ops.append(("root","-",R.randint(-3,3),int(p(.5)),ch([1,-1,.5,2])))
    b=f"d/{seed}"; open(b+".json","w").write(json.dumps(d)); open(b+".atlas","w").write(atlas); open(b+".ops","w").write(f"{ch([1,1,.5])}\n"+"\n".join(" ".join(map(str,x)) for x in ops))
os.makedirs("d",exist_ok=True)
for s in range(int(sys.argv[1]),int(sys.argv[2])): make(s,s>=100000)
