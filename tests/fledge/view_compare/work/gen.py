import json,random,glob,sys
R=random.Random(int(sys.argv[1])); N=int(sys.argv[2])
CLEAN=False
Qs={"blend":["alpha","additive","premultiplied","multiply","subtract","opaque"],"blendSpace":["linear","display"],"align":["camera","velocity","ground","upright","world","local"],"shape":["point","sphere","disc","ring","hemisphere","cone","box","line","donut","mesh"],"on":["birth","death","collision","trigger","manual"],"space":["world","local"],"minQuality":["off","low","medium","high"],"emitFrom":["volume","shell","edge","vertex","triangle"],"arcMode":["random","loop","pingpong","spread"],"sort":["auto","none","distance","oldest","youngest"],"textureMode":["stretch","tile","distribute"],"mode":["particle","ribbon","initial","current"],"inside":["ignore","kill","callback"],"exit":["ignore","kill","callback"],"enter":["ignore","kill","callback"],"outside":["ignore","kill","callback"]}
def lim(a,b):
    r=R.random()
    if r<.08: return R.choice([a,b]+([] if CLEAN else [0,1]))
    if r<.1 and not CLEAN: return b+1+R.random()*b
    if r<.12 and not CLEAN: return a-1
    x=a+(b-a)*R.random()**R.choice([1,4,12])
    y=round(x,R.choice([0,1,2,3,3,5,9]))
    return min(max(y,a),b) if CLEAN else y
def n(a,b): return lim(a,b)
def keys(a,b): 
    if R.random()<.1: return n(a,b)
    k=[[R.choice([0,1,.5,round(R.uniform(-.1,1.1),3)]),n(a,b)] for _ in range(R.randint(0 if R.random()<.05 and not CLEAN else 1,4))]
    if R.random()<.7:k.sort(key=lambda x:x[0])
    return k
def rng(a,b):
    r=R.random()
    if r<.45: return n(a,b)
    if r<.75: return [n(a,b),n(a,b)]
    if r<.85: return keys(a,b)
    o={"curve":keys(a,b)}
    if R.random()<.5:o["curveMin"]=keys(a,b)
    if R.random()<.05 and not CLEAN:o["x"]=1
    return o
def col():
    r=R.random()
    if r<.6: return "#"+"".join(R.choice("0123456789abcdefABCDEF") for _ in range(R.choice([6,8])))
    if r<.95 or CLEAN: return [round(R.uniform(-.1,1.2),R.choice([1,3,6])) for _ in range(R.choice([3,4]))]
    return R.choice(["#12345","red","#12345g",5,None,[1,2]])
def cols(): return col() if R.random()<.3 else [[R.choice([0,1,round(R.random(),3)]),col()] for _ in range(R.randint(1,4))]
def v3(a=-10,b=10): return [n(a,b) for _ in range(3 if R.random()<.98 or CLEAN else 2)]
def b(): return R.random()<.5
def name(): return R.choice(["sparks","builtin:cube","fx/a b.png","дым","a\"b\\c","x\ny"]+([] if CLEAN else [""])) if R.random()<.4 else "tex"+str(R.randint(0,99))
def ch(k): return R.choice(Qs[k]) if R.random()<.97 or CLEAN else "bad"
def pick(d,p):
    ks=list(d); R.shuffle(ks) if R.random()<.2 else None
    o={k:d[k]() for k in ks if R.random()<p}
    if R.random()<.03 and not CLEAN:o["oops"+str(R.randint(0,9))]=1
    if R.random()<.02:o["comment"]="hi"
    if o and R.random()<.04 and not CLEAN:o[R.choice(list(o))]=R.choice([None,"x",[],{},True,3,[[1]],[1,2,3]])
    return o
def sdf():
    r=1 if CLEAN else R.random()
    if r<.1:return R.choice(["content/a/b.sdfbin","../x.sdfbin","content/../a.sdfbin"])
    d=R.randint(3,4);return pick({"origin":v3,"spacing":lambda:n(.01,10),"dimension":lambda:d if CLEAN else R.choice([d,d,d,2,3.5,33]),"samples":lambda:[n(-5,5) for _ in range(d**3)]},1 if CLEAN else .98)
def coll():
    if R.random()<.1:return b()
    return pick({"height":lambda:n(-100,100),"bounce":lambda:n(0,2),"dampen":lambda:n(0,1),"lifeLoss":lambda:n(0,1),"minKillSpeed":lambda:n(0,1000),"maxKillSpeed":lambda:n(0,100000),"ground":b,"planes":lambda:[pick({"point":v3,"normal":lambda:v3(-1,1)},.9) for _ in range(R.randint(0,7 if R.random()<.1 and not CLEAN else 3))],"radius":lambda:n(0,10),"scene":b,"staticSphereRadius":lambda:n(0,100),"staticSphereCenter":v3,"staticSdf":sdf},.4)
def sub(): return pick({"on":lambda:ch("on"),"effect":name,"chance":lambda:n(0,1),"inheritColor":b,"inherit":lambda:[R.choice(["color","size","rotation","lifetime","duration"]+(["x"] if R.random()<.05 and not CLEAN else [])) for _ in range(R.randint(0,4))]},.8)
def burst():
    if b(): return [n(0,5),n(0,2000)]
    return pick({"time":lambda:n(0,600),"count":lambda:rng(0,2000),"cycles":lambda:R.randint(1 if CLEAN else 0,5),"interval":lambda:n(0,3),"chance":lambda:n(0,1)},.7)
def trail(): return pick({"time":lambda:n(.01,10),"width":lambda:keys(0,5),"color":cols,"texture":name,"blend":lambda:ch("blend"),"blendSpace":lambda:ch("blendSpace"),"inheritColor":b,"sizeAffectsWidth":b,"minQuality":lambda:ch("minQuality"),"mode":lambda:R.choice(["particle","ribbon"]),"ribbons":lambda:R.randint(1,16),"ratio":lambda:n(0,1),"lifeColor":cols,"lifeFraction":lambda:n(0,1),"minDistance":lambda:n(0,100),"textureMode":lambda:ch("textureMode"),"dieWithParticles":b,"sizeAffectsLifetime":b},.5)
def light(): return pick({"color":col,"radius":lambda:n(.01,100),"intensity":lambda:n(0,20),"ratio":lambda:n(0,1),"max":lambda:R.randint(0,64),"useParticleColor":b,"sizeAffectsRadius":b,"alphaAffectsIntensity":b,"radiusOverLife":lambda:keys(0,100),"intensityOverLife":lambda:keys(0,100)},.5)
def noise(): return pick({"strength":lambda:rng(0,100),"frequency":lambda:n(.001,100),"scroll":lambda:n(-100,100),"axes":v3,"octaves":lambda:R.randint(1,4),"octaveMultiplier":lambda:n(0,1),"octaveScale":lambda:n(1,4),"damping":b,"position":lambda:n(0,10),"rotation":lambda:n(-3600,3600),"size":lambda:n(0,10),"remap":lambda:keys(-1,1)},.6)
def start():
    r=R.random()
    if r<.3:return col()
    if r<.5:return [col(),col()]
    if r<.7:return cols()
    return pick({"gradient":cols,"gradientMin":cols,"overTime":b},.8)
def bysp(v,a,bb): return lambda:pick({"speed":lambda:rng(0,1000),v:lambda:keys(a,bb) if v!="color" else cols()},.95)
def em():
    d={"texture":name,"frames":lambda:[R.randint(1,16),R.randint(1,16)],"fps":lambda:n(0,120),"blend":lambda:ch("blend"),"blendSpace":lambda:ch("blendSpace"),"align":lambda:ch("align"),"burst":lambda:R.randint(0,2000),"rate":lambda:rng(0,2000),"perMeter":lambda:rng(0,200),"delay":lambda:rng(0,60),"duration":lambda:n(0,600),"loop":b,"life":lambda:rng(.01,60),"speed":lambda:rng(-500,500),"size":lambda:rng(.001,100),"rotation":lambda:rng(-3600,3600),"spin":lambda:rng(-36000,36000),"direction":v3,"spread":lambda:n(0,180),"shape":lambda:ch("shape"),"radius":lambda:n(0,100),"gravity":v3,"drag":lambda:rng(0,50),"stretch":lambda:n(0,10),"sizeOverLife":lambda:keys(0,1e6),"color":cols,"minQuality":lambda:ch("minQuality"),
"aspect":lambda:rng(.01,100),"offset":v3,"bursts":lambda:[burst() for _ in range(R.randint(0,3))],"startColor":start,"space":lambda:ch("space"),"maxParticles":lambda:R.randint(0,100000),"velocity":v3,"speedLimit":lambda:rng(0,1000),"colorBySpeed":bysp("color",0,1),"sizeBySpeed":bysp("size",0,1e6),"noise":noise,"cycles":lambda:n(.01,1000),"startFrame":lambda:rng(0,255),"arc":lambda:n(0,360),"thickness":lambda:n(0,1),"radial":lambda:n(-1,1),"hidden":b,"box":v3,"collision":coll,"subEmitters":lambda:[sub() for _ in range(R.randint(0,10 if R.random()<.1 and not CLEAN else 3))],"trail":trail,"light":light,
"prewarm":b,"donutRadius":lambda:n(0,100),"length":lambda:n(0,1000),"emitFrom":lambda:ch("emitFrom"),"mesh":name,"shapeRotation":v3,"randomDirection":lambda:n(0,1),"sphericalDirection":lambda:n(0,1),"randomPosition":lambda:n(0,100),"alignToDirection":b,"flipRotation":lambda:n(0,1),"arcMode":lambda:ch("arcMode"),"arcSpeed":lambda:n(-100,100),"arcSpread":lambda:n(0,1),"sizeY":lambda:rng(.001,100),"sizeZ":lambda:rng(.001,100),"rotation3D":lambda:pick({"x":lambda:rng(-3600,3600),"y":lambda:rng(-3600,3600)},.8),"gravityScale":lambda:rng(-100,100),"colorMin":cols,"sizeOverLifeMin":lambda:keys(0,1e6),"sizeOverLifeY":lambda:keys(0,1e6),"sizeOverLifeZ":lambda:keys(0,1e6),"spin3D":lambda:pick({"x":lambda:rng(-36000,36000),"y":lambda:rng(-36000,36000)},.8),"spinBySpeed":bysp("spin",-36000,36000),
"velocityOverLife":lambda:pick({**{k:(lambda:rng(-1000,1000)) for k in ["x","y","z","radial"]},"space":lambda:ch("space"),"orbital":v3,**{k:(lambda:rng(-36000,36000)) for k in ["orbitalX","orbitalY","orbitalZ"]},"orbitalOffset":v3,"speedModifier":lambda:rng(-100,100)},.4),"force":lambda:pick({**{k:(lambda:rng(-1000,1000)) for k in ["x","y","z"]},"space":lambda:ch("space"),"randomize":b},.6),"speedLimitAxes":lambda:pick({**{k:(lambda:rng(0,1e6)) for k in ["x","y","z"]},"space":lambda:ch("space")},.6),"limitDampen":lambda:n(0,1),"dragBySize":b,"dragBySpeed":b,"inheritVelocity":lambda:pick({"mode":lambda:R.choice(["initial","current"]),"amount":lambda:rng(-10,10)},.8),"lifeBySpeed":bysp("factor",0,100),"externalForces":lambda:n(0,100),"row":lambda:R.choice(["random",3,0,2.7]+([] if CLEAN else [300,-1,True])),"frameOverTime":lambda:rng(0,1),"framesBySpeed":lambda:rng(0,1e5),"flip":lambda:[n(0,1),n(0,1)],"sprites":lambda:[name() for _ in range(R.randint(1,3))],"pivot":v3,"cameraStretch":lambda:n(-100,100),"sort":lambda:ch("sort"),"sortOrder":lambda:R.randint(-100,100),"minScreenSize":lambda:n(0,1),"maxScreenSize":lambda:n(0,2),"meshes":lambda:[name() for _ in range(R.randint(1,4 if CLEAN else 5))],"ringBuffer":b,"trigger":lambda:pick({"volumes":lambda:[pick({"center":v3,"radius":lambda:n(0,1000)},.9) for _ in range(R.randint(1,4))],**{k:(lambda k=k:ch(k)) for k in ["inside","outside","enter","exit"]},"radius":lambda:n(0,10)},.8),
"graphInputs":lambda:[R.choice(["age","zero","attribute3","param7","random","lifetime"]) for _ in range(4)]}
    e=pick(d,R.choice([.1,.3,.6]))
    if CLEAN:
        e["burst"]=5;e["duration"]=3;e["normal"]=0;del e["normal"]
        if e.get("shape")=="mesh":e["mesh"]="builtin:cube"
        if e.get("ringBuffer"):e["maxParticles"]=9
        e.pop("blendSpace",0)
        if "trail" in e:e["trail"].pop("blendSpace",0)
        for s in e.get("subEmitters",[]):s["effect"]="x"
        if "color" in e and 0:pass
    return e
def model(): return pick({"source":name,"clip":name,"duration":lambda:n(.1,10),"loop":b,"castShadow":b,"materials":lambda:[pick({"material":name,"color":cols,"blend":lambda:R.choice(["opaque","mask","blend","alpha","additive","additive-unweighted"]),"uvSpeed":lambda:[n(-10,10),n(-10,10)],"textures":lambda:[name() for _ in range(R.randint(0,3))]},.6) for _ in range(R.randint(0,3))]},.8)
def ff(): return pick({"position":v3,"shape":lambda:R.choice(["sphere","cylinder"]),"radius":lambda:n(.01,1000),"startRadius":lambda:n(0,1000),"length":lambda:n(0,1000),"direction":v3,"gravity":lambda:n(-1000,1000),"gravityFocus":lambda:n(0,1),"rotation":lambda:n(-36000,36000),"rotationAttraction":lambda:n(0,1),"drag":lambda:n(0,100)},.5)
for _ in range(N):
    CLEAN=R.random()<.6
    o=pick({"emitters":lambda:[em() if R.random()<.98 or CLEAN else 5 for _ in range(R.randint(1,18 if R.random()<.03 and not CLEAN else 3))]},.99)
    if R.random()<.15:o["model"]=model()
    if R.random()<.2:o["forceFields"]=[ff() for _ in range(R.randint(1,9 if R.random()<.1 and not CLEAN else 3))]
    if CLEAN and 'model' in o:o['model'].update(source='m',duration=2)
    t=json.dumps(o,ensure_ascii=False)
    # no exponents
    import re
    if re.search(r'\de[-+]\d',t): continue
    print(t)
