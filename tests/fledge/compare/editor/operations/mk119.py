import sys,json,tempfile,random,time,os,shutil,struct,zlib
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed=int(sys.argv[1]); R=random.Random(seed); N=int(sys.argv[2]); c=R.choice; T0=time.time(); n=bad=0; E={}
def png(w,h,f):
    raw=b"".join(b"\0"+b"".join(bytes(f(x,y)) for x in range(w)) for y in range(h))
    ch=lambda t,d: struct.pack(">I",len(d))+t+d+struct.pack(">I",zlib.crc32(t+d))
    return b"\x89PNG\r\n\x1a\n"+ch(b"IHDR",struct.pack(">IIBBBBB",w,h,8,6,0,0,0))+ch(b"IDAT",zlib.compress(raw))+ch(b"IEND",b"")
t=Path(tempfile.mkdtemp()); art=t/"art"
def content(k):
    d=art/str(k); d.mkdir(parents=True)
    pics=["key_art.png","logo icon.png","Knight.png","Меню фон.png","ui/button.png","b/worker_idle.png","mod/tex.png","screen-shot.png"]
    for q in R.sample(pics,R.randint(0,6)):
        (d/q).parent.mkdir(exist_ok=True); w,h=c([(64,36),(48,48),(20,40),(128,40)]); col=[R.randrange(256) for _ in range(3)]
        (d/q).write_bytes(png(w,h,lambda x,y:(*col,255) if (x//5+y//7)%2 else (30,20,40,255)) if R.random()<.9 else b"broken")
    for q in R.sample(["mod/Knight Red.glb","tower.obj","worker.gltf","music/Theme.ogg","click.wav","attack hit.wav","Font Bold.ttf","x.otf","strange.xyz",".hidden/a.png","__MACOSX/z.png","a.b/z.txt.bak","a/victory.mp3","a.x","a/b/c/деревня.glb"],R.randint(0,9)):
        (d/q).parent.mkdir(parents=True,exist_ok=True); (d/q).write_bytes(b"d"*R.choice([10,1300000 if q.endswith("wav") else 20]))
    if R.random()<.6: (d/c(["gdd.md","docs.TXT"])).write_text(c(["Рыцари строят замок","zombie wave survive"," "])*R.randint(1,40))
    return str(d)
arts=[content(k) for k in range(4)]
S=[]
for i,b in enumerate(("@WORK@/old","@WORK@/new101")):
    h=t/str(i); (h/"p").mkdir(parents=True); os.environ["HOME"]=str(h); os.environ["NEMI_TEMPLATES_DIR"]="@HOME@/.nemi/packages/templates"; S.append((h,Srv(b,h/"p")))
W=set()
def norm(b,p): return b.replace(str(p).encode(),b"@")
def files(p): return {str(f.relative_to(p)):f for f in p.rglob("*") if f.is_file()}
def same(name,a):
    global bad
    f,g=files(S[0][0]),files(S[1][0])
    for k in sorted(set(f)|set(g)):
        x=norm(f[k].read_bytes(),S[0][0]) if k in f else None; y=norm(g[k].read_bytes(),S[1][0]) if k in g else None
        if x and b"\"resources\": {},\n  \"commands\"" in x: x=x.replace(b"  \"resources\": {},\n",b"")
        if x!=y and "projects.json" not in k and not k.endswith(".lock"):
            bad+=1; j=next((i for i,(u,v) in enumerate(zip(x or b"",y or b"")) if u!=v),0); print("DIFF file",k,x is None,y is None,json.dumps(a,ensure_ascii=False)[:500],"\n OLD",(x or b"")[max(0,j-60):j+150].decode(errors="replace").replace("\n","|"),"\n NEW",(y or b"")[max(0,j-60):j+150].decode(errors="replace").replace("\n","|"))
        elif x is not None and y is not None and (f[k].stat().st_mode!=g[k].stat().st_mode): E["mode"]=E.get("mode",0)+1; E["modef"]=k
def go(name,a):
    global n,bad
    r=[s.call(name,json.loads(json.dumps(a).replace("@",str(p)))) for p,s in S]; n+=1
    x,y=[json.dumps(v,ensure_ascii=False).replace(str(p),"@") for v,(p,_) in zip(r,S)]
    k=name+(" no" if r[0][0] else " ok"); E[k]=E.get(k,0)+1
    if x!=y and (x,y) not in W:
        W.add((x,y)); bad+=1; j=next((i for i,(u,v) in enumerate(zip(x,y)) if u!=v),0); print("DIFF",name,json.dumps(a,ensure_ascii=False)[:400],"\n OLD",x[max(0,j-80):j+300],"\n NEW",y[max(0,j-80):j+300])
ids=sorted(os.listdir("@HOME@/.nemi/packages/templates"))
wiz="skirmish mushrooms shroomwars sporelanes spellbunkers borderrush laneclash lastcolony ironfront metaltide starfall fourages clanlands flagsectors holdtheline hearthhaul underlord planets ambersands frostcrown tiles2d km2d wildfire scripted".split()
def ans(k):
    o={}
    def m(p,key,vals):
        if R.random()<p: o[key]=c(vals)
    m(.95,"title",["Моя игра","Star Wars 2","9 жизней","a-b_c  d","Игра \"X\"","'q'"]); o["title"]=str(o.get("title",""))+" %d"%k
    m(.7,"idea",["","Рыцари и замок","zombie survive waves","2d пиксели dune","я"*200,"x"+"я"*250,"hyper портрет граница",5,"  "])
    m(.3,"metaIdea",["магазин и события"]); m(.6,"genre",wiz+["auto","nope","racing",""]); m(.4,"features",[["economy","base"],["2d"],["lanes",5,""],"x",[]])
    m(.3,"orientation",["portrait","landscape","auto","zz"]); m(.5,"languages",[["ru"],["en","de"],["kk","ru"],[],["ja","en"]]); m(.3,"platforms",[["web"],["ios","android"]])
    m(.4,"seed",[0,5,99999,-3,4294967297,1.7]); m(.5,"tutorial",["both","hard","soft","none","zz"]); m(.3,"tutorialForced",[False,1]); m(.3,"tutorialSkippable",[False]); m(.3,"tutorialDim",[False])
    m(.7,"levels",[0,1,2,3,9,-4,99,2.9,"x"]); m(.4,"mapPreset",["none","lanes","field","classic","zz"]); m(.3,"mapSize",["small","large"]); m(.4,"bossEvery",[0,1,2]); m(.4,"difficultyCurve",["easy","hard"])
    m(.3,"keepTemplateMaps",[False]); m(.4,"startResourcesPercent",[150,50,5,33]); m(.3,"currencies",[["gold"],["coins","rubies"],[]])
    for b in ("upgrades","shop","daily","hints","ads","purchases","profileScreen","paletteFromArt","brandingFromArt"): m(.3,b,[True,False])
    m(.3,"xpPerLevel",[5,250]); m(.3,"interstitialEvery",[0,5]); m(.3,"stores",[["googleplay"],["steam","rustore"],["yandex-games"]]); m(.3,"studio",["Мой","Big Studio","1x",""]); m(.3,"version",["2.0",""])
    m(.7,"artDir",arts+["/no/such"]); m(.4,"ai",[{},{"tagline":{"ru":"Слоган","en":"Tag"},"intro":{"ru":"Привет","de":""},"types":{"worker":{"ru":"Пчела","en":"Bee"},"zz":{"en":"q"}},"resources":{"gold":{"en":"Honey"}},"currencies":{"gold":{"ru":"Мёд"}},"levels":[{"ru":"Раз"},{"en":"Two"}],"upgrades":{"damage":{"ru":"Жало"}}},5])
    m(.03,"artUrl",["http://127.0.0.1:1/x.zip"])
    return o
go("game_make_options",{})
for k in range(N):
    for _ in range(12): go("game_make_plan",ans(k))
    a=ans(k); a["location"]="@/P" if R.random()<.9 else ""; a["verifyLevels"]=len(sys.argv)>3
    go("game_make",a)
    same("make",a)
print("calls",n,"bad",bad,E,round(time.time()-T0))
shutil.rmtree(t)
