from places import ROOT, WORK
from main import *
import glob
t,T=load();s=Tw(t,T,calls.CFG)
fd={}
for f in glob.glob(ROOT+"engine/fledge/*.fdg"):
    x=open(f).read();m=f.split("/")[-1][:-4]
    for q in re.finditer(r"(?m)^(?:@c )?(value )?struct (\w+)(\[.*?\])? \{\n(.*?)\n\}",x,re.S):
        fs=[]
        for l in q[4].split("\n"):
            l=l.split("//")[0].strip()
            if ":" in l:
                a,b=l.split(":",1)
                fs+=[(n.strip(),b.strip()) for n in a.split(",")]
        fd.setdefault(q[2],[]).append((m,q[3],fs,bool(q[1])))
out=open(WORK+"/o/outside.fdg").read()
rep=json.load(open(WORK+"/o/externs.json"))
fls={f for f,_,_ in rep if "/fledge/" in f}
for q,r in t.records.items():
    f=t.file(r)
    if f not in fls: continue
    n=r["name"];mine=[(snake(x["name"]),x["type"][0]) for x in s.fields_of(r)]
    c=fd.get(n,[])
    print(f.split("engine/")[1],q,mine)
    for m,g,fs,v in c: print("      ",m,g,"value" if v else "",fs)
