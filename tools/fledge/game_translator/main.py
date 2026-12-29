from places import ROOT, WORK
import sys,pickle,json,collections
from tw2 import *
import calls
import glue as glue_mod
def in_top(t,d):
    p=t.parent.get(d["id"])
    while p:
        if p["kind"] in("FunctionTemplateDecl","FunctionDecl","CXXMethodDecl") or not p.get("name") and p["kind"]=="CXXRecordDecl": return False
        p=t.parent.get(p["id"])
    return True
def load():
    t=Tree()
    for q in ('','::Body'): t.records['game::GameCore::AvoidanceJob'+q]=t.records['game::AvoidanceJob'+q]
    T=Types(t,calls.CFG);return t,T
if __name__=="__main__":
    t,T=load();s=Tw(t,T,calls.CFG);want=sys.argv[2].split(",") if len(sys.argv)>2 and sys.argv[2]!="all" else [];files=[w for w in want if w[:1].isupper()] if want else None;names={w for w in want if w[:1].islower()}
    skip=re.compile(r"/(Script\w*|Native\w*|\w*Api|LiveEdits|HostSystems|MechanicTrial|Playtest\w*)\.cpp$")
    roots=[d for d in s.defs.values() if re.search(r"engine/game/\w+\.(cpp|inc)$",t.file(d)) and (not skip.search(t.file(d))) and not s.is_out(d) and (t.file(d).split("/")[-1].split(".")[0],d["name"]) not in calls.SKIP and (files is None or t.file(d).split("/")[-1].split(".")[0] in files or d["name"] in names) and not(t.parent.get(d["id"]) and t.parent[d["id"]]["kind"]=="FunctionTemplateDecl") and not d["name"].startswith("operator") and d["kind"]!="CXXConstructorDecl" and not d["name"].startswith("~") and t.tops and in_top(t,d)]
    s.run(roots);s.files(sys.argv[1])
    ok=sum(not b for _,b in s.report.values());print(len(s.report),"functions",ok,"without a gap; externs",len(s.externs),"types",len(s.used_types))
    for w,c in s.why.most_common(int(sys.argv[3]) if len(sys.argv)>3 else 60): print(c,w)
    open(WORK+"/gl/all.fdg","w").write("".join(f"use game/{m}\n" for m in sorted({k[0] for k in s.report}|{"game","crossing"}))+"\ntest \"all\" { assert true }\n")
    json.dump({".".join(k):v for k,v in s.report.items()},open(sys.argv[1]+"/report.json","w"),indent=0)
    json.dump([[t.file(d),s.qual(d),d["type"][0]] for d in s.externs.values()],open(sys.argv[1]+"/externs.json","w"),indent=0)
    for x in s.glue.left: print("LEFT",*x)
    h,bad=glue_mod.header(s.glue);open(WORK+"/gl/crossing.h","w").write(h);print("NOT NAMED",bad,"\nCORE",s.glue.core)
