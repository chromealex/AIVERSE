import tast as m,collections,re,json,pickle
t=m.Tree()
bodies={}   # canonical id -> definition
canon={}
def cn(i):
    while True:
        d=t.decl.get(i); p=d and d.get("previousDecl")
        if p is None or p not in t.decl: return i
        i=p
defs={}
for name,l in t.funcs.items():
    for d in l:
        if any(c["kind"] in("CompoundStmt","CXXTryStmt") for c in m.kids(d)): defs[cn(d["id"])]=d
E1=lambda d:t.file(d)
def callees(d):
    out=collections.Counter()
    for n in m.walk(d):
        r=None
        if n.get("kind")=="DeclRefExpr" and n.get("ref") and n["ref"][1] in("FunctionDecl","CXXMethodDecl"): r=n["ref"][0]
        elif n.get("kind")=="MemberExpr": 
            r=n.get("referencedMemberDecl")
            if r is not None and t.decl.get(r,{}).get("kind") not in("CXXMethodDecl","FunctionDecl"): r=None if r in t.decl else ("?",n.get("name"))
        if r is not None: out[r]+=1
    return out
ext=collections.defaultdict(collections.Counter);hdr=collections.Counter()
G=re.compile(r"engine/(game|bots)/")
for i,d in defs.items():
    f=t.file(d)
    if not re.search(r"engine/game/",f): continue
    if t.parent[d["id"]] and t.parent[d["id"]]["kind"]=="FunctionTemplateDecl": pass
    for r in callees(d):
        if isinstance(r,tuple): continue
        c=t.decl.get(r)
        if not c: continue
        cf=t.file(c)
        if cn(r) in defs:
            df=t.file(defs[cn(r)])
            if not G.search(df): hdr[(df,c["name"])]+=1
        elif not G.search(cf): ext[(cf,c.get("scope",""),c["name"])][f.split("/")[-1]]+=1
        else: ext[("GAME-nobody",cf,c["name"])][f.split("/")[-1]]+=1
print("defs",len(defs),"ext",len(ext),"hdr",len(hdr))
by=collections.defaultdict(list)
for (f,s,n),u in ext.items(): by[f].append((n,len(u)))
for f,l in sorted(by.items(),key=lambda x:-len(x[1])): print(f,len(l)," ".join(f"{n}:{u}" for n,u in l)[:260])
print("----hdr");by=collections.Counter()
for (f,n),c in hdr.items(): by[f]+=1
print(" ".join(f"{f}:{c}" for f,c in by.most_common()))
