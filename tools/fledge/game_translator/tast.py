from places import ROOT, WORK
import os
"""The tree of slim.py with what a translator asks of it."""
import pickle,re,sys
sys.setrecursionlimit(100000)
R=ROOT+""
SKIPC={"ImplicitCastExpr","ExprWithCleanups","MaterializeTemporaryExpr","CXXBindTemporaryExpr","ConstantExpr","ParenExpr","SubstNonTypeTemplateParmExpr"}
def kids(n): return [c for c in n.get("inner",()) if c and c.get("kind")]
def strip(n):
    while n["kind"] in SKIPC and kids(n): n=kids(n)[0]
    return n
def strip_noparen(n):
    while n["kind"] in SKIPC and n["kind"]!="ParenExpr" and kids(n): n=kids(n)[0]
    return n
def walk(n):
    st=[n]
    while st:
        x=st.pop(); yield x
        st.extend(c for c in reversed(x.get("inner",())) if c)
def args_of(s):
    out,d,cur=[],0,""
    for ch in s:
        if ch in "<(": d+=1
        if ch in ">)": d-=1
        if ch=="," and d==0: out.append(cur.strip()); cur=""
        else: cur+=ch
    if cur.strip(): out.append(cur.strip())
    return out
def plain(t): return re.sub(r"\bReal\b","Fixed",re.sub(r"\b(nemi::|const |struct |class |enum )","",t)).replace("lib::mechanics::","").replace("game::","").replace("nav::","").replace("graph_detail::","").replace("(anonymous namespace)::","").replace("std::","").replace(" >",">").strip()
class Tree:
    def __init__(s,path=WORK+"/tree.pkl"):
        s.files,s.tops=pickle.load(open(path,"rb")); s.files=[os.path.normpath(f) if f else f for f in s.files]
        s.decl={};s.parent={};s.records={};s.enums={};s.funcs={};s.alias={};s.texts={};s.lams=[];s.spec={};s.encl={}
        for t in s.tops: s.index(t,None,"::".join(x for x in t["ns"] if x!="(anon)" and x!="nemi"))
    def index(s,n,parent,scope,encl=None):
        k=n.get("kind")
        if not k: return
        if k=="LambdaExpr": s.encl[id(n)]=encl
        if k in("CXXRecordDecl","CXXMethodDecl","FunctionDecl","CXXConstructorDecl") and "id" in n: s.encl[n["id"]]=encl
        if k in("FunctionDecl","CXXMethodDecl","CXXConstructorDecl") and n.get("name")!="operator()": encl=n
        if k.endswith("Decl") and "id" in n:
            s.decl.setdefault(n["id"],n); s.parent[n["id"]]=parent; n["scope"]=scope
        q=(scope+"::" if scope else "")+n.get("name","")
        inner=scope
        if k in("CXXRecordDecl","ClassTemplateSpecializationDecl") and n.get("name"):
            inner=q
            if n.get("completeDefinition") and k=="CXXRecordDecl" and not(parent and parent["kind"]=="ClassTemplateDecl"):
                n["q"]=q; s.records.setdefault(q,n)
            elif n.get("completeDefinition") and k=="ClassTemplateSpecializationDecl":
                a=[]
                for x in n.get("inner",()):
                    if x and x["kind"]=="TemplateArgument": a.append(plain((x["type"][1] or x["type"][0]) if x.get("type") else str(x.get("value",x.get("name","?"))).replace("True","true").replace("False","false")))
                q=q+"<"+", ".join(a)+">";n["q"]=q;s.records.setdefault(q,n);s.spec.setdefault(n["name"],[]).append((a,n));inner=q
        elif k=="EnumDecl" and n.get("name"): n["q"]=q; s.enums.setdefault(q,n)
        elif k=="LambdaExpr" and n.get("b"): s.lams.append(n)
        elif k=="EnumConstantDecl": n["enum"]=parent
        elif k in("TypeAliasDecl","TypedefDecl") and n.get("type"): s.alias.setdefault(q,n["type"][1] or n["type"][0])
        elif k in("FunctionDecl","CXXMethodDecl","CXXConstructorDecl","CXXConversionDecl","CXXDestructorDecl"):
            s.funcs.setdefault(n.get("name"),[]).append(n)
            if any(c and c.get("kind")=="CompoundStmt" for c in n.get("inner",())): inner=q+"~"
        for c in n.get("inner",()):
            if c: s.index(c,n,inner,encl)
    def lambda_at(s,q):
        """The call operator of a lambda from its place in the name of a type."""
        if not hasattr(s,"lam_map"):
            s.lam_map={};import bisect;L={}
            for n in s.lams:
                p=spot(n["b"]);f=s.files[p[0]]
                if f not in L: L[f]=[0]+[i+1 for i,c in enumerate(s.text(f)) if c==10]
                l=bisect.bisect_right(L[f],p[1])-1;s.lam_map[(f.split("AIVERSE/")[-1],l+1,p[1]-L[f][l]+1)]=n
        m=re.search(r"lambda at (.*?):(\d+):(\d+)\)",q)
        n=m and s.lam_map.get((m[1].split("AIVERSE/")[-1],int(m[2]),int(m[3])))
        if not n: return None
        r=next(c for c in kids(n) if c["kind"]=="CXXRecordDecl");o=next((c for c in kids(r) if c["kind"]=="CXXMethodDecl" and c["name"]=="operator()"),None)
        if o: return o
        t=next(c for c in kids(r) if c["kind"]=="FunctionTemplateDecl");return [c for c in kids(t) if c["kind"]=="CXXMethodDecl"][-1]
    def aliased(s,q):
        """What a name of a type stands for, if only one is called so."""
        if not hasattr(s,"alias_last"):
            s.alias_last={}
            for k,v in s.alias.items(): s.alias_last.setdefault(k.split("::")[-1],set()).add(v)
        if q in s.alias: return s.alias[q]
        v=s.alias_last.get(q.split("::")[-1],())
        return next(iter(v)) if len(v)==1 else None
    def file(s,n):
        l=n.get("loc") or n.get("b")
        if l and isinstance(l[0],tuple): l=l[0]
        while (not l) and n.get("id") in s.parent and s.parent[n["id"]]: n=s.parent[n["id"]]; l=n.get("loc")
        return s.files[l[0]] if l else ""
    def text(s,f):
        if f not in s.texts:
            try: s.texts[f]=open(f if f.startswith("/") else R+f,"rb").read()
            except OSError: s.texts[f]=b""
        return s.texts[f]
    def src(s,n):
        b,e=n["b"],n["e"]
        if b and (b[0] is None or isinstance(b[0],tuple)): b=b[1] or b[0]
        if e and (e[0] is None or isinstance(e[0],tuple)): e=e[1] or e[0]
        if not b or not e or b[0]!=e[0]: return ""
        return s.text(s.files[b[0]])[b[1]:e[1]+e[2]].decode(errors="replace")
def spot(p):
    """(file, offset) where it is written in the source, for comments."""
    if p and (p[0] is None or isinstance(p[0],tuple)): p=p[0] or p[1]
    return p
