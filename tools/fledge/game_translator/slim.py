"""Reads clang's JSON tree from stdin, keeps what is of the repository, without what the translator does not read. Writes tree.pkl: (files, list of top declarations;
a namespace is not kept as a node: its declarations carry `ns`)."""
import json,sys,pickle,re,os
from places import ROOT as R
KEEP=("kind","name","opcode","castKind","value","storageClass","isArrow","hasElse","hasInit","hasVar","scopedEnumTag","completeDefinition","tagUsed","elidable","mangledName","isPostfix","constexpr","isImplicit","explicitlyDeleted","argType","isPackExpansion","access")
IDS=("id","referencedMemberDecl","previousDecl","parentDeclContextId")
cur=[None];files={};tys={};ids={}
def fid(f): return files.setdefault(f,len(files))
def nid(x): return ids.setdefault(x,len(ids)) if x!="0x0" else -1
def ty(t):
    k=(t.get("qualType",""),t.get("desugaredQualType"))
    return tys.setdefault(k,k)
def one(l):
    if "file" in l: cur[0]=l["file"]
    return (fid(cur[0]),l.get("offset",0),l.get("tokLen",0)) if "offset" in l else None
def pos(x):
    if "spellingLoc" in x or "expansionLoc" in x:
        s=one(x["spellingLoc"]) if "spellingLoc" in x else None; e=one(x["expansionLoc"]) if "expansionLoc" in x else None
        return (e,s)
    return one(x)
def slim(n):
    if not n: return n
    o={}
    if "loc" in n:
        p=pos(n["loc"]); o["loc"]=p[0] if p and isinstance(p[0],tuple) else p
    if "range" in n:
        o["b"]=pos(n["range"].get("begin",{})); o["e"]=pos(n["range"].get("end",{}))
    for k,v in n.items():
        if k in KEEP: o[k]=sys.intern(v) if isinstance(v,str) else v
        elif k in IDS: o[k]=nid(v)
        elif k in("type","ctorType","computeResultType","fixedUnderlyingType"): o[k]=ty(v)
        elif k=="referencedDecl": o["ref"]=(nid(v["id"]),v.get("kind"),v.get("name"),ty(v["type"]) if "type" in v else None)
        elif k=="bases": o[k]=[ty(b["type"]) for b in v]
        elif k=="anyInit": o[k]={"name":v.get("name"),"type":ty(v["type"]) if "type" in v else None,"id":nid(v["id"])}
    if "inner" in n:
        i=[slim(c) for c in n["inner"] if not(c and c.get("kind","").endswith("Comment"))]
        o["inner"]=i
    return o
SKIP={"std","__gnu_cxx","__cxxabiv1","__pstl"}
out=[];lines=iter(sys.stdin);FILE=re.compile(r'\s*"file": "(.*)",?$')
def skip(ind):
    end=" "*ind+"}"; inc=False
    for l in lines:
        if l.startswith(end) and l.rstrip() in(end,end+","): return
        s=l.strip()
        if s.startswith('"file": "') and not inc: cur[0]=json.loads(s.rstrip(",")[8:])
        inc=s.startswith('"includedFrom"')
def obj(ind,ns):
    """After the line `{` at this depth."""
    head=[];end=" "*ind+"}";inner=" "*(ind+2)+'"inner": ['
    for l in lines:
        if l.startswith(end) and l.rstrip() in(end,end+","):
            take(json.loads("{"+"".join(head)+"}"),ns);return
        if l.startswith(inner):
            h=json.loads("{"+"".join(head).rstrip().rstrip(",")+"}")
            if h["kind"] in("NamespaceDecl",):
                name=h.get("name") or "(anon)"
                slim(h)
                if name in SKIP: skip(ind);return
                more(ind+4,ns+(name,))
                for l in lines:
                    if l.startswith(end): return
            if h["kind"]=="LinkageSpecDecl" and not ns: slim(h);skip(ind);return
            rest=[l]
            for l in lines:
                if l.startswith(end) and l.rstrip() in(end,end+","): break
                rest.append(l)
            take(json.loads("{"+"".join(head)+"".join(rest)+"}"),ns);return
        head.append(l)
def more(ind,ns):
    op=" "*ind+"{";cl=" "*(ind-2)+"]"
    for l in lines:
        if l.startswith(op): obj(ind,ns)
        elif l.startswith(cl): return
def take(d,ns):
    s=slim(d)
    f=[k for k,v in files.items() if s.get("loc") and v==s["loc"][0]]
    if d["kind"] in("UsingDirectiveDecl","UsingDecl","UsingShadowDecl","StaticAssertDecl","EmptyDecl"): return
    if not f or not(f[0].startswith(R) or f[0].startswith("engine/")): return
    s["ns"]=ns;out.append(s)
for l in lines:
    if l.startswith('  "inner": ['): more(4,());break
print(len(out),"declarations",len(files),"files",file=sys.stderr)
pickle.dump(([f.replace(R,"") for f in files],out),open("tree.pkl","wb"),protocol=4)
