# Small random games with heat, soft ground and nature (PHYSIS): matter_maps.py FOLDER FROM TO writes FOLDER/N/{game,rules}.json and maps/m.json.
import random,json,sys,os
def make(i):
    r=random.Random(i); w,h=24,16
    types={"walker":{"hp":60,"speed":r.choice([1.5,3]),"radius":0.3},"tank":{"hp":200,"speed":2,"radius":0.6},"rock":{"hp":50,"speed":0}}
    rules={"victory":{"mode":"score","seconds":1000000,"keyLoses":False},"types":types}
    rows=["".join(r.choice("......,.") if False else "." for _ in range(w)) for _ in range(h)]
    if r.random()<.4: rows[3]="."*8+"~~~~"+"."*(w-12)
    m={"size":[w,h],"players":[{"name":"A","team":1},{"name":"B","team":2}],"terrain":{"rows":rows},"entities":[{"type":r.choice(list(types)),"player":r.choice([1,2]),"x":r.randint(1,w-2),"y":r.randint(1,h-2)} for _ in range(r.randint(1,9))]}
    k=r.random()
    if r.random()<.75:
        vols=[]
        for _ in range(r.randint(1,2)):
            s=[r.randint(1,4),r.randint(1,2),r.randint(1,4)]
            is_=r.choice(["ice","water"])
            v={"at":[r.randint(0,18)+r.choice([0,.5]),r.choice([0,-1,.5]),r.randint(0,10)],"size":s,"cell":r.choice([.25,.5]),"ambient":r.randint(-40,40),"speed":r.choice([60,600,3000]),"walls":r.random()<.7,"matter":[{"is":is_,"at":[0,0,0],"size":s,"temperature":-8 if is_=="ice" else 4}]}
            if r.random()<.4:v["drains"]=True
            if r.random()<.5:v["climate"]=True
            vols.append(v)
        m["heat"]={"volumes":vols}
        if r.random()<.7:m["heat"]["sources"]=[{"at":[r.randint(0,20)+.5,.8,r.randint(0,12)+.5],"radius":r.randint(1,4),"temperature":r.randint(-60,1500),"wind":r.randint(0,10)}]
    if r.random()<.6: m["ground"]=GROUND(r)
    if r.random()<.75:
        n=r.randint(4,16)
        p={"grid":{"originX":r.choice([0,-2]),"originZ":r.choice([0,-1]),"width":n+2,"height":n,"cellSizeMeters":r.choice([1,2,4]),"seed":r.randint(1,99)},"climate":{"baseTemperature":r.randint(-20,30),"baseHumidity":round(r.random(),2)}}
        fl=r.random()<.7
        if fl:p["enableDisasters"]=True
        if r.random()<.5:p["enableStorms"]=True;p["storms"]=[{"id":"s","kind":"Hurricane","center":[5,0,5],"eyeRadiusMeters":2,"outerRadiusMeters":12}]
        if r.random()<.5:p["enableWindZones"]=True;p["windZones"]=[{"id":"a","center":[10,2,10],"radiusMeters":10,"velocity":[9,0,-3],"gustAmplitude":2}]
        if r.random()<.4:p["enableGravityFields"]=True;p["gravityFields"]=[{"id":"g","mode":"Attract","center":[0,3,0],"radiusMeters":30,"radialMagnitude":4}]
        if r.random()<.5:p["tornadoes"]=[{"id":"t","center":[r.randint(2,20),r.randint(2,12)],"path":{"mode":"wander","speed":3},"debris":r.random()<.5,"erosion":r.random()<.5}]
        if fl and r.random()<.5:p["ignitions"]=[{"center":[6,6],"radiusMeters":4,"strength":0.9}]
        if r.random()<.4:p["weather"]={"air":"water","banks":[{"id":"b","kind":"Thunderstorm","center":[10,10],"radiusMeters":80,"strikesPerMinute":300}]}
        if r.random()<.4:p["snowpack"]={"topology":"plane","snowfallMmPerHour":60000}
        if r.random()<.5:p["noFuelOnWater"]=True
        if r.random()<.35:p["trackedFields"]=True
        if r.random()<.1:p["autoInstall"]=False
        m["physis"]=p
    return rules,m
def GROUND(r):
    g={"fields":[{"at":[r.randint(0,6),0,r.randint(0,6)],"size":[r.randint(4,12),r.randint(4,8)],"is":r.choice(["snow","mud","sand"]),"depth":.4}]}
    if r.random()<.6:g["loads"]={"tank":{"kind":"tracks","mass":r.randint(5000,40000)}}
    if r.random()<.05:g["loads"]={"nobody":{"mass":5}}
    return g
for i in range(int(sys.argv[2]),int(sys.argv[3])):
    d=f"{sys.argv[1]}/{i}";os.makedirs(d+"/maps",exist_ok=True)
    a,b=make(i)
    json.dump({"rules":"rules.json"},open(d+"/game.json","w"));json.dump(a,open(d+"/rules.json","w"));json.dump(b,open(d+"/maps/m.json","w"))
