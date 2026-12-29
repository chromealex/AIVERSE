# Small random games with liquids of LIQUA and waters of NEREID: liquid_maps.py FOLDER FROM TO writes FOLDER/N/{game,rules}.json and maps/m.json.
import random,json,sys,os
def make(i):
    r=random.Random(i+5000); w,h=24,16
    rules={"victory":{"mode":"score","seconds":1000000,"keyLoses":False},"types":{"rock":{"hp":50,"speed":0}}}
    rows=["."*w for _ in range(h)]
    m={"size":[w,h],"players":[{"name":"A","team":1},{"name":"B","team":2}],"terrain":{"rows":rows},"entities":[{"type":"rock","player":1,"x":3,"y":3}]}
    if r.random()<.5: m["terrain"]["levels"]=["".join(str(r.choice([0,0,0,1])) for _ in range(w)) for _ in range(h)]
    R=lambda a,b:round(r.uniform(a,b),2)
    surfaces=[];vols=[]
    if r.random()<.8:
        m["terrainWaterSource"]="nereidWater" if r.random()<.8 else "map"
        for k in range(r.randint(1,3)):
            s={"id":k+1,"kind":r.choice(["ocean","lake","river","pool","puddle"]),"shape":r.choice(["box","disc","infinite"]),"surfaceY":R(.3,1.5),"bottomY":R(-1,.2),"center":[R(0,20),0,R(0,14)],"priority":r.randint(0,3)}
            if s["shape"]=="box": s["halfExtents"]=[R(1,9),R(1,9)]
            if s["shape"]=="disc": s["radius"]=R(1,8)
            if r.random()<.15: s["enabled"]=False
            if r.random()<.3: s["flow"]=[1,0,.5]
            surfaces.append(s)
        m["nereidWater"]={"surfaces":surfaces}
    flooded=False
    for k in range(r.randint(1,3)):
        kind=r.choice(["box","box","open","zone","flip","apic","flood"])
        if kind=="flood" and (flooded or not surfaces): kind="box"
        H=r.choice([.1,.2,.25]); lo=[r.randint(1,16),r.choice([0,.5]),r.randint(1,9)]
        size=[r.randint(4,8),r.randint(4,8),r.randint(4,8)]
        hi=[round(lo[a]+size[a]*H,4) for a in range(3)]
        v={"id":f"v{k}","box":{"lo":lo,"hi":hi},"h":H}
        inner=lambda a,b:({"lo":[round(lo[x]+size[x]*H*a,4) for x in range(3)],"hi":[round(lo[x]+size[x]*H*b,4) for x in range(3)]})
        if r.random()<.4:v["substeps"]=r.randint(1,4)
        if r.random()<.3:v["gravity"]=[R(-2,2),-9.81,R(-2,2)]
        if r.random()<.3:v["iterations"]=r.randint(1,4)
        n=1
        if kind in("box","open") and r.random()<.6:
            n=r.randint(1,3);v["materials"]=[{"preset":r.choice(["water","oil","honey","mud","lava"])} for _ in range(n)]
            if r.random()<.3:v["materials"][0]["viscosity"]=.1
            if r.random()<.3:v["ambient"]=r.choice([5,900])
        if kind!="zone":
            f=[{**inner(.1,r.choice([.5,.8])),"material":r.randrange(n)}]
            if r.random()<.3:f[0]["temperature"]=r.choice([1200,40])
            if kind=="box" and r.random()<.3:f.append({**inner(.6,.9)})
            v["fills"]=f
            if r.random()<.5:
                v["emitters"]=[{"position":[round(lo[a]+size[a]*H*.5,3) for a in range(3)],"velocity":[R(-1,1),R(.5,3),R(-1,1)],"radius":round(H*r.choice([.3,.6,1.1]),3),"material":r.randrange(n)}]
                if r.random()<.2:v["emitters"][0]["enabled"]=False
            if r.random()<.4:v["drains"]=[inner(.0,.3)]
        if kind=="open" or kind=="zone":
            v["bounds"]="open"
            if r.random()<.5:v["limit"]={"lo":[lo[a]-r.choice([1,3]) for a in range(3)],"hi":[lo[a]+8 for a in range(3)]}
            v["terrain"]=r.random()<.7
        if kind=="box":
            v["terrain"]=r.random()<.3
        if kind in("box","open") and r.random()<.35:v["nereid"]=True
        if kind=="zone":
            z={"radius":R(.8,1.6),"depth":R(.4,.9),"margin":R(0,.6)}
            if r.random()<.6:z["level"]=R(.4,1.2)
            if r.random()<.6:z["center"]=[R(2,18),R(2,12)]
            if r.random()<.15:z["follow"]="camera"
            v["zone"]=z
        if kind in("flip","apic"):v["solver"]=kind
        if kind=="flood":
            flooded=True;v.pop("gravity",None)
            cells=[[x,z,int(lo[1]*100)] for x in range(5) for z in range(4)]
            v["flood"]={"surfaceId":r.choice([1,1,1,2]),"gridCm":r.choice([20,40]),"originXcm":lo[0]*100-20,"originZcm":lo[2]*100-20,"cells":cells,"ports":[{"x":1,"z":1,"kind":"inflow","maxCmPerTick":r.randint(1,20)}]}
            if r.random()<.5:v["flood"]["ports"][0]["lipCm"]=r.randint(0,40)
            if r.random()<.5:v["flood"]["ports"][0]["maxIntake"]=r.randint(1,60)
            if r.random()<.6:
                p={"x":2,"z":1,"kind":"outflow","maxCmPerTick":r.randint(1,9)}
                if r.random()<.5:p["jetCmPerSec"]=r.randint(0,300)
                v["flood"]["ports"].append(p)
        if r.random()<.3:v["render"]={"radius":R(.01,.1),"resolution":r.choice(["auto","full","half"]),"walls":kind=="box"}
        vols.append(v)
    m["liqua"]={"volumes":vols}
    return rules,m
for i in range(int(sys.argv[2]),int(sys.argv[3])):
    d=f"{sys.argv[1]}/{i}";os.makedirs(d+"/maps",exist_ok=True)
    a,b=make(i)
    json.dump({"rules":"rules.json"},open(d+"/game.json","w"));json.dump(a,open(d+"/rules.json","w"));json.dump(b,open(d+"/maps/m.json","w"))
