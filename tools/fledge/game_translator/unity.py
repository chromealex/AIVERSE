import subprocess,re,os,sys,json
from places import ROOT
R=ROOT.rstrip("/")
files=[l.strip() for l in open("files.txt") if l.strip()]
inc=["-I"+os.environ["NEMI_OLD_BUILD"]+"/gen","-I"+R,"-I"+R+"/third_party/lua"]
heads=[]
for f in files:
    for m in re.finditer(r'(?m)^\s*#include\s+(["<][^">]+[">])',open(f"{R}/{f}").read()):
        h=m[1]
        if ".inc" in h or h[0]=="<" and subprocess.run(["clang++","-std=c++20","-fsyntax-only","-x","c++","-",*inc],input="#include "+h,capture_output=True,text=True).returncode: continue
        if h[0]=='"' :
            p=os.path.normpath(os.path.join(os.path.dirname(f),h[1:-1]))
            if os.path.exists(f"{R}/{p}"): h='"'+p+'"'
        if h not in heads: heads.append(h)
names=json.load(open("names.json")) if os.path.exists("names.json") else {}
def write():
    s="".join(f"#include {h}\n" for h in heads)
    for f in files:
        k=re.sub(r"\W","_",os.path.basename(f)[:-4])
        s+="".join(f"#define {n} {n}__{k}\n" for n in names.get(f,[]))+f'#include "{f}"\n'+"".join(f"#undef {n}\n" for n in names.get(f,[]))
    open("unity.cpp","w").write(s)
BAN={"Vec3","Vec2","Real","Area"}
files=[f for f in files if not f.endswith("game/Vision.cpp")]+["engine/game/Vision.cpp"]
names={f:[n for n in v if n not in BAN] for f,v in names.items()}
if "Area" not in names.setdefault("engine/game/HeatMap.cpp",[]): names["engine/game/HeatMap.cpp"].append("Area")
for r in range(12):
    write()
    o=subprocess.run(["clang++","-std=c++20","-fsyntax-only","-w","-ferror-limit=0","-I.",*inc,"unity.cpp"],capture_output=True,text=True).stderr
    errs=re.findall(r"^([^\s:]+):(\d+):\d+: (?:fatal )?error: (.*)$",o,re.M)
    new=0
    for f,l,e in errs:
        m=re.search(r"(?:redefinition of|call to|reference to|conflicting types for|functions that differ only in their return type cannot be overloaded).*?'~?(\w+)(?:<.*>)?'",e) or re.search(r"redefinition of '(\w+)'",e)
        if m and "redefinition" in e or m and ("ambiguous" in e):
            g=f.replace(R+"/","")
            if g in files and m[1] not in BAN and m[1] not in names.setdefault(g,[]): names[g].append(m[1]); new+=1
    for f,l,e in errs:
        g=f.replace(R+"/","")
        if "differ only in their return type" in e and g in files:
            t=open(f).read().split("\n")[int(l)-1]; q=re.findall(r"(\w+)\s*\(",t)
            if q and q[0] not in names.setdefault(g,[]): names[g].append(q[0]); new+=1
    print(r,len(errs),"new",new,flush=True)
    if not new: break
json.dump(names,open("names.json","w"),indent=1)
json.dump(errs,open('errs.json','w'))
for e in errs[:40]: print(e)
