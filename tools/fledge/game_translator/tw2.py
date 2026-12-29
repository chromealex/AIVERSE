"""Statements, lambdas, functions and files of the translator."""
from tw import *
ROOTED={'json_tree','collections','map_steps','map_flow','real','chances','math','encoding','random'}
def by_row(text):
    """The component is put into its table first; `fields` reads into its row."""
    return re.sub(r"""\t\tlet c = (.*)\n\t\tfields\(TODO\(component without a row\)\)\n((?:\t\tlet e = .*\n)?)\t\tif !a\.ok\|\|(.*) \{\n\t\t\tarchive\.fail\(a\)\n\t\t\treturn\n\t\t\}\n\t\tpools\.(\w+)\((g\.\w+), e, c\)\n""",
        lambda m:f"{m[2]}\t\tif !a.ok||{m[3]} {{\n\t\t\tarchive.fail(a)\n\t\t\treturn\n\t\t}}\n\t\tpools.{m[4]}({m[5]}, e, {m[1]})\n\t\tfields(pools.row({m[5]}, e))\n\t\tif !a.ok {{ return }}\n",text)
def finish(out):
    """What needs all files: writing one member of each side."""
    files={f:open(out+"/"+f).read() for f in os.listdir(out) if f.endswith(".fdg")};G=files.get("game_state.fdg","");want={}
    for f,x in files.items():
        def one(m): want.setdefault(m[1],set()).add(m[3]);return f"scatter_sides{m[1]}_{m[3]}(g, {m[2]})"
        files[f]=re.sub(r"scatter_sides(\d*)\(g, (\w+), it => it\.(\w+)\)",one,x)
    def wide(m):
        b=m[0]
        for v in set(re.findall(r"(?m)^\t+(\w+) = archive\.half\(a, \1\)",b)): b=re.sub(rf"(?m)^(\t+var {v}) = ",r"\1: long = ",b)
        return b
    for f in files: files[f]=re.sub(r"(?ms)^fn \w+\([^\n]*\{\n.*?^\}\n",wide,files[f])
    G=files.get("game_state.fdg","")
    def spread(m):
        n=re.match(r"fn scatter_sides(\d*)",m[0])[1]
        return "\n\n".join(re.sub(r"member\((sides\.of\(g, g\.\w+, slot\))\)",rf"\1.{w}",m[0]).replace(f"scatter_sides{n}(",f"scatter_sides{n}_{w}(").replace(re.search(r", member: fn\(.*?\) -> \S+\) ->",m[0])[0],") ->") for w in sorted(want.get(n,())))
    files["game_state.fdg"]=re.sub(r"(?ms)^fn scatter_sides\d*\(.*?^\}",spread,G)
    for f,x in files.items(): open(out+"/"+f,"w").write(x)
def writers(text):
    """An Archive that writes into a local string."""
    for m in re.finditer(r"\tvar (\w+) = \"\"\n\tlet at_\1 = \[\1\]\n\tlet at_\1(\d*) = \[\1\]\n\tlet (\w+) = outside\.archive_make_archive\(at_\1\2\)\n(?:\t\1 = at_\1\d*\[0\]\n)+",text):
        text=text.replace(m[0],f"\tlet {m[3]} = archive.writer()\n")
        text=re.sub(rf"digest\.text\((\w+), {m[1]}\)",rf"digest.written(\1, {m[3]}.data)",text)
        text=text.replace(f"return {m[3]}.ok ? {m[1]} : ",f"return {m[3]}.ok ? str({m[3]}.data) : ")
    return text
def scripts_out(text):
    """The part of the scripts stays with C++ as long as they are Lua."""
    a=text.index("\tlet ss = g.script_store\n",text.index("fn serialize_state("));b=text.index("\tif grid_fields.grid_fields_data",a)
    text=text[:a]+"\toutside.archive_part(g, a, outside.SCRIPTS)\n"+text[b:]
    text=re.sub(r"(?m)^(fn io_pool\d*\(g: game\.Game, a: archive\.Archive\) \{\n)\tlet p = g\.script_data\n(?:.*\n)*?\}$",lambda m:m[1]+"\toutside.archive_part(g, a, outside.SCRIPT_DATA)\n}",text)
    text=re.sub(r"(?m)^fn .*\{\} // script\..*$","",text)
    return re.sub(r"(?ms)^(?://[^\n]*\n)*fn \w+\([^\n]*\{\n.*?^\}\n",lambda m:"" if re.search(r"script\.Script(Timer|Cooldowns|Store)|g\.script_cooldowns",m[0]) else m[0],text)
def pool_list(text): return text.replace("\tTODO(CXXFoldExpr)\n","")
class Tw(Tr):
    def __init__(s,tree,types,cfg):
        super().__init__(tree,types,cfg)
        s.hand={};s.deep=set()
        here=os.path.dirname(os.path.abspath(__file__))+"/hand"
        for f in os.listdir(here) if os.path.isdir(here) else ():
            t=open(here+"/"+f).read();s.hand[f[:-4]]=(set(re.findall(r"(?m)^fn (\w+)",t)),re.findall(r"(?m)^use (.+)$",t),re.sub(r"(?m)^use .+\n","",t))
        s.asval={};s.tqueue=[];s.left={};s.clones={};s.orders={};s.ones={};s.sames={};s.makers={};s.restype={};s.report={};s.fbad=[];s.pre=[];s.post=[];s.subst={};s.lams={};s.iters={};s.local=set();s.vty={};s.names={};s.boxed=set();s.scope={};s.self_ty=None;s.mod="";s.lines=[];s.ind=1
    # ------------------------------------------------ statements
    def emit(s,t):
        if t: s.lines.append("\t"*s.ind+t)
    def flush_pre(s):
        for p in s.pre: s.emit(p)
        s.pre=[]
    def flush_post(s):
        for p in s.post: s.emit(p)
        s.post=[]
    def comments(s,n):
        p=spot(n.get("b"))
        if not p or p[0]!=s.file: return
        if s.last is not None and s.last<p[1]:
            for m in re.finditer(rb"(?m)//[ ]?(.*)$",s.text[s.last:p[1]]): s.emit("// "+m[1].decode(errors="replace").strip())
        s.last=max(s.last or 0,p[1])
    def block(s,n):
        mark=len(s.drops)
        for c in kids(n): s.st(c)
        if len(s.drops)>mark:
            if not re.match(r"\s*(return|continue|break)\b",s.lines[-1] if s.lines else ""):
                for z in reversed(s.drops[mark:]): s.emit(z)
            del s.drops[mark:]
        e=spot(n.get("e"))
        if e and e[0]==s.file: s.comments({"b":e})
    def st(s,n):
        s.comments(n)
        f=getattr(s,"s_"+n["kind"],None)
        if f: f(n)
        else: s.expr_st(n)
        s.flush_pre();s.flush_post()
    def sub(s,n):
        s.ind+=1;keep=dict(s.scope)
        s.block(n) if n["kind"]=="CompoundStmt" else s.st(n)
        s.scope=keep;s.ind-=1
    def line(s,f):
        """A line whose expressions may need lines before and after it."""
        a,b=s.pre,s.post;s.pre,s.post=[],[]
        t=f();s.flush_pre();s.emit(t);s.flush_post();s.pre,s.post=a,b
    def expr_st(s,n):
        n=strip(n);k=n["kind"];s.stm=n
        if k in("CallExpr","CXXOperatorCallExpr"):
            f=strip(kids(n)[0]);f=s.t.decl.get(f["ref"][0]) if f["kind"]=="DeclRefExpr" else None
            if s.is_archive(f): return s.saves.each(s.ex(kids(n)[1]).t,kids(n)[2:])
        if k in("CStyleCastExpr","CXXFunctionalCastExpr","CXXStaticCastExpr") and (n["type"][0]=="void"): return
        if k=="UnaryOperator" and n["opcode"] in("++","--"):
            x=s.val(s.inserting(kids(n)[0]));s.flush_pre();return s.emit(f"{x.t} {n['opcode'][0]}= 1")
        if k in("BinaryOperator","CompoundAssignOperator") and n["opcode"] in ASSIGN: c=kids(n);return s.assign(n["opcode"],c[0],c[1],n)
        if k=="BinaryOperator" and n["opcode"]==",": return [s.expr_st(c) for c in kids(n)] and None
        if k=="BinaryOperator" and n["opcode"] in("&&","||"):
            a,b=kids(n);x=s.conv(s.ex(a),BOOL);s.flush_pre();s.emit("if "+(x.t if n["opcode"]=="&&" else "!"+x.at(UN))+" {");s.sub(b);return s.emit("}")
        if k=="CXXOperatorCallExpr":
            c=kids(n);o=s.opname(n)
            if o in ASSIGN: return s.assign(o,c[1],c[2],n)
            if o in("++","--"):
                i=s.root(c[1])
                x=s.inserting(c[1]);s.flush_pre();return s.emit(f"{x.t} {o[0]}= 1")
        if k=="ConditionalOperator":
            c,a,b=kids(n);x=s.conv(s.ex(c),BOOL);s.flush_pre();s.emit(f"if {x.t} {{");s.sub(a)
            if strip(b)["kind"] in("CXXFunctionalCastExpr","CXXScalarValueInitExpr") : return s.emit("}")
            s.emit("} else {");s.sub(b);return s.emit("}")
        if k=="CXXThrowExpr": return s.throw(n)
        if k=="CallExpr":
            f=s.std_name(n);a=kids(n)[1:]
            if f is not None and s.std_st(f,a,n): return
            if f in("__assert_fail","fprintf","printf","fflush"): return
        if k=="CXXMemberCallExpr":
            m=strip(kids(n)[0]);d=s.t.decl.get(m.get("referencedMemberDecl")) if m["kind"]=="MemberExpr" else None
            if d is not None and s.qual(d).startswith("World::") and d["name"] in("each","eachExisting","eachExistingConst"): return s.each(d,kids(n)[1:],n)
            if m["kind"]=="MemberExpr" and m.get("name","").lstrip("->.")=="reset" and d is None:
                x=s.ex(kids(m)[0]);a=kids(n)[1:];s.flush_pre();a=[q for q in a if q["kind"]!="CXXDefaultArgExpr"];return s.emit(f"{x.t} = "+(s.ex(a[0]).t if a else "none"))
        def go():
            x=s.ex(n)
            return x.t if re.search(r"\(|TODO",x.t) and k not in("DeclRefExpr","MemberExpr") else ""
        s.line(go)
    def throw(s,n):
        c=kids(n)
        if not c: return s.emit(s.rt("pairs.stop")+'("again")')
        t=[x for x in walk(c[0]) if x.get("kind") in("StringLiteral",)]
        e=strip(c[0])
        while e["kind"] in("CXXConstructExpr","CXXFunctionalCastExpr","CXXTemporaryObjectExpr") and len(kids(e))==1 and s.T.of(e["type"]).k!="str": e=strip(kids(e)[0])
        x=s.ex(e) if e.get("type") else X('""',STR)
        s.emit(f"{s.rt('pairs.stop')}({x.t if x.y.k=='str' else t and t[0]['value'] or '`error`'})")
        if s.ret.k!="void" : s.emit("return "+s.zero(s.ret))
        else: s.emit("return")
    def std_st(s,f,a,n):
        if f in("sort","stable_sort"):
            r=s.range(a[0],a[1])
            if not r or r.p=="new" and "[" not in r.t: s.emit(s.bad("sort").t);return True
            if r.p=="new": s.emit(s.bad("sort of a part").t);return True
            l=a[2] if len(a)>2 else None
            if l is None:
                if r.y.a.k in("int","long","u64","str"): s.emit(f"sort({r.t})")
                else: s.emit(f"{s.rt('pairs.sort_with')}({r.t}, (a, b) => {s.less(r.y.a)})")
            else: s.line(lambda:f"{s.rt('pairs.sort_with')}({r.t}, {s.lam_arg(l)})")
            return True
        if f in("partial_sort","nth_element"): s.emit(s.bad(f).t);return True
        if f=="swap":
            x,y=s.ex(a[0]),s.ex(a[1]);s.flush_pre()
            for z in(x,y):
                m=re.match(r"^([\w.]+)\[(.*(?:chance\.|pop\().*)\]$",z.t)
                if m: o=s.uniq("other");s.emit(f"let {o} = {m[2]}");z.t=f"{m[1]}[{o}]"
            k=s.uniq("kept");s.emit(f"let {k} = {x.t}");s.emit(f"{x.t} = {y.t}");s.emit(f"{y.t} = {k}");return True
        if f=="reverse":
            r=s.range(a[0],a[1]);s.emit(f"reverse({r.t})" if r and r.p!="new" else s.bad("reverse of a part").t);return True
        if f=="fill" and strip(a[0])["kind"]!="CXXMemberCallExpr":
            q,r=s.iter(a[0]),s.iter(a[1])
            if q and r: v=s.val(s.ex(a[2]));s.emit(f"{s.rt('pairs.fill_part')}({q[0].t}, {q[1]}, {r[1]}, {v.t})");return True
        if f in("fill","iota"):
            r=s.range(a[0],a[1])
            if f=="fill" and r and r.p!="new": v=s.conv(s.val(s.ex(a[2])),r.y.a);s.emit(f"{s.rt('pairs.fill')}({r.t}, {v.t})");return True
            if f=="iota" and r: s.emit(f"{s.rt('pairs.count_from')}({r.t}, {s.ex(a[2]).t})");return True
        if f in("copy",):
            r=s.range(a[0],a[1]);q=s.iter(a[2])
            if r and q: s.emit(f"{s.rt('pairs.write')}({q[0].t}, {q[1]}, {r.t})");return True
        if f in("push_heap","pop_heap"):
            r=s.range(a[0],a[1]);l=s.lam_arg(a[2]) if len(a)>2 and strip(a[2])["kind"] in("LambdaExpr","DeclRefExpr") else None
            if r and l is None and len(a)>2:
                x=s.ex(a[2])
                if "greater<" in str(strip(a[2])["type"]): l=f"(a, b) => {s.before(r.y.a)}(b, a)" if r.y.a.k=="pair" else "(a, b) => b<a"
                elif x.y.k=="heap":
                    if "greater<" in (x.y.rec.get("q") or ""): l=f"(a, b) => {s.before(r.y.a)}(b, a)" if r.y.a.k=="pair" else "(a, b) => b<a"
                    else:
                        o=next((c for c in kids(x.y.rec) if c["kind"]=="CXXMethodDecl" and c["name"]=="operator()"),None)
                        if o: l=f"(a, b) => {s.call_name(o)}({'g, ' if s.ctxarg(o) else ''}{x.t}, a, b)"
            if r and l: s.emit(f"{s.rt('pairs.'+f)}({r.t}, {l})");return True
        if f=="erase_if":
            x=s.ex(a[0]);s.line(lambda:f"{s.rt('pairs.drop_where')}({x.t}, {s.lam_arg(a[1])})");return True
        if f=="exchange": return False
        return False
    def less(s,y):
        if y.k=="pair":
            def one(y,p): return (f"a.{p}<b.{p}",f"a.{p}==b.{p}") if y.k!="enum" else (f"{s.ordinal(y)}(a.{p})<{s.ordinal(y)}(b.{p})",f"a.{p}==b.{p}")
            a,e=one(y.a,"a");b,_=one(y.b,"b");return f"{a}||{e}&&{b}"
        return "a<b"
    def assign(s,o,a,b,n):
        if strip(a)["kind"]=="ConditionalOperator":
            c,p,q=kids(strip(a));x=s.conv(s.ex(c),BOOL);s.flush_pre();s.emit(f"if {x.t} {{");s.ind+=1;s.assign(o,p,b,n);s.ind-=1;s.emit("} else {");s.ind+=1;s.assign(o,q,b,n);s.ind-=1;return s.emit("}")
        b0=strip(b)
        if o=="=" and (b0["kind"]=="BinaryOperator" and b0["opcode"]=="=" or b0["kind"]=="CXXOperatorCallExpr" and s.opname(b0)=="="):
            c=kids(b0);c=c[1:] if b0["kind"]=="CXXOperatorCallExpr" else c
            s.assign("=",c[0],c[1],b0);x=s.val(s.ex(a));return s.emit(f"{x.t} = {s.conv(s.val(s.ex(c[0])),x.y).t}")
        if b0["kind"]=="UnaryOperator" and b0["opcode"] in("++","--"):
            q=kids(b0)[0]
            if b0.get("isPostfix"): s.assign(o,a,q,n);return s.expr_st(b0)
            s.expr_st(b0);return s.assign(o,a,q,n)
        def go():
            x=s.ex(a) if o=="=" else s.inserting(a);w=a.get("type") or ("",None);m=re.fullmatch(r"int\((.*)\[([^\[\]]*)\]\)",x.t)
            if m and o=="=": v=s.ex(b);return f"{m[1]} = {s.rt('texts.with_byte')}({m[1]}, {m[2]}, {v.t})"
            star=strip(a)["kind"]=="UnaryOperator"
            if x.y.k=="row" and (star or not (w[1] or w[0]).rstrip(" const").endswith("*")): x=s.val(x)
            if x.y.k=="bad": return x.t
            if o!="=" and "(" in x.t: x=X(s.steady(x.t),x.y,x.p)
            y=x.y;v=s.ex(b)
            if y.k!="row": v=s.val(v)
            if y.k=="row" and v.t=="none": v=X("-1",y)
            if o=="=":
                if y.k in("int","long") and b0["kind"] not in("IntegerLiteral",): v=s.fit(v,y,a,b)
                v=s.conv(v,y)
                if y.k in("heap","list","map","set","pair") and v.y.k==y.k and not s.is_new(b) and not s.moved(b): v=s.copy(v)
                if y.item and v.t.startswith("["): k=s.uniq("items");s.pre.append(f"let {k}: {s.fl(y)} = "+re.sub(r"\[\.\.\]$","",v.t));v=X(k,y)
                if y.k in("list","map","set","pair") and (x.t.endswith(")") or strip(a)["kind"]=="DeclRefExpr" and not s.owns(strip(a)) and re.fullmatch(r"\w+",x.t)): return s.rt("pairs.become"+{"list":"","pair":"_pair"}.get(y.k,"_map"))+f"({x.t}, {v.t})"
                if y.k=="heap" and x.t.endswith(")"): return s.setter(y)+f"({x.t}, {v.t})"
                if star and y.k=="heap" or y.k=="heap" and strip(a)["kind"]=="DeclRefExpr" and not s.owns(strip(a)): return s.setter(y)+f"({x.t}, {v.t})"
                return f"{x.t} = {v.t}"
            if y.k=="str": return f"{x.t} {o} "+(v.t if v.y.k=="str" else f"chr({v.t})")
            if y.k=="bool":
                v=s.conv(v,BOOL)
                if o in("|=","&="): return f"{x.t} = {v.at(CMP)}{'||' if o=='|=' else '&&'}{x.t}"
            if y.k=="num":
                if v.y.k in("int","long"): return f"{x.t} = {s.rt('num.'+('times' if o=='*=' else 'part'))}({x.t}, {v.t})"
                return f"{x.t} {o} {v.t}" if o in("+=","-=") else f"{x.t} = {x.t}{o[0]}{v.at(UN)}"
            if y.k in("int","long","u64"):
                if y.k=="u64" or y.k=="int" and v.y.k in("long","u64"): v=s.conv(v,y)
                r=s.bin(o[:-1],x,s.conv(v,v.y if v.y.k!="enum" and v.y.k!="bool" else INT),{"type":(a.get("type") or ("",None))})
                w=re.sub(r"^const ","",(a["type"][1] or a["type"][0]))
                if o in("+=","-=","&=","|=","^=") and s.size(w)>=4 and r.y.k==y.k and not(w=="unsigned int" and o=="-="): return f"{x.t} {o} {v.t}"
                if w in s.W and s.size(w)<4 and o in("-=","*=","<<=","+="): r=X(f"{'('+r.t+')' if r.p==BIT else r.at(MUL)}&{s.W[w]}",y,BIT)
                return f"{x.t} = {s.conv(r,y).t}"
            return f"{x.t} {o} {v.t}"
        s.line(go)
    def owns(s,r): 
        d=s.t.decl.get(r["ref"][0]);return d is not None and not (d["type"][0].rstrip().endswith("&"))
    def setter(s,y):
        n=s.copier(y).replace("clone_","become_");return n
    def fit(s,v,y,a,b):
        """A store into fewer bits."""
        w=re.sub(r"^const ","",(a["type"][1] or a["type"][0]));c=strip(b)
        return v
    # ---- declarations
    def s_DeclStmt(s,n):
        for d in kids(n):
            k=d["kind"]
            if k=="VarDecl": s.var(d)
            elif k=="DecompositionDecl": s.decomp(d)
            elif k in("CXXRecordDecl",) : pass
            elif k in("TypeAliasDecl","UsingDecl","UsingDirectiveDecl","StaticAssertDecl","TypedefDecl","UsingShadowDecl","EnumDecl","UsingEnumDecl","NamespaceAliasDecl"): pass
            else: s.emit(s.bad(k).t)
            s.flush_pre()
    def simple_path(s,t): return re.fullmatch(r"[\w.\[\]]+",t) is not None
    def var(s,d):
        i=d["id"];c=[x for x in kids(d) if "Attr" not in x["kind"]];s.local.add(i);w=d["type"][0].strip()
        y=s.T.of(d["type"])
        if y.k=="heap" and y.name in s.cfg["idle"]: s.vty[i]=y;s.subst[i]=X("idle",y);return
        if d.get("storageClass")=="static" and c and not(y.k in("list","map","set") and not w.startswith("const")):
            x=s.ex(c[-1]);s.subst[i]=X(x.t,y);return
        if c:
            l=s.lam_of(c[-1])
            if l and y.k=="fn" and "function" not in (d["type"][1] or w): return s.lam_var(d,l)
        ref=w.endswith("&") or (d["type"][1] or "").endswith("&")
        if y.k=="ctx": s.subst[i]=X("g",CTX);return
        if not c: x=X(s.zero(y),y)
        else: x=s.inserting(c[-1]) if ref and not re.match(r"const\b",(d["type"][1] or w)) else s.ex(c[-1])
        if y.k in("pbox","ptr") and w.rstrip(" const").endswith("*") and c and x.y.k in("pbox","list","iter"):
            m=re.fullmatch(r"(.*)\[([^\[\]]*)\.\.\]",x.t) if x.y.k!="iter" else None
            if x.y.k=="iter": a,o=x.y.name,x.t
            elif m: a,o=m[1],m[2]
            else: a,o=x.t,"0"
            if a not in("[]","none"):
                z=x.y.a if x.y.k=="iter" else Ty("list",a=x.y.a)
                if re.search(r"\(",a) and not a.startswith("pairs.the("): k=s.uniq("list");s.flush_pre();s.emit(f"let {k} = {a}");a=k
                else: a=s.steady(a)
                x=X(o,Ty("iter",a=z,name=a),x.p);y=Ty("bad")
        if y.k=="bad" and x.y.k in("iter","mapit"):
            if x.y.k=="iter": s.iters[i]=X(x.y.name,x.y.a);t=s.nm(i,d["name"]);s.vty[i]=x.y;s.flush_pre();return s.emit(f"{'var' if i in s.mut else 'let'} {t} = {x.t}")
            t=s.nm(i,d["name"]);s.vty[i]=x.y;s.flush_pre();s.emit(f"let {t} = {x.t}");return
        if (y.k in("bad","fn") or y.k=="ptr" and y.a.k=="bad") and x.y.k!="bad": y=x.y
        if x.y.k=="row" and (y.k=="row" or w.startswith("auto") and ref): y=Ty("row",x.y.rec,name=x.y.name,null=x.y.null)
        elif y.k=="row":
            if x.y.k=="val":
                m=re.fullmatch(r"g\.(\w+)\.data\[(.*)\]",x.t)
                if m: x=X(m[2],y)
                elif ref: s.subst[i]=x;return
                else: x=s.bad("component without a row")
            elif x.t=="none": x=X("-1",y)
        else: x=s.val(x)
        if ref and y.k in VALK-{"row","fn","str"} and i in s.refmut or ref and y.k in("opt",):
            # a name for a place
            if s.is_place(strip(c[-1])): s.subst[i]=X(s.steady(x.t),y,x.p);s.flush_pre();return
        if ref and y.k in("list","map","set","pair","ptr") and i in s.mutated_lists and s.is_place(strip(c[-1])): s.subst[i]=X(s.steady(x.t),y,x.p);s.flush_pre();return
        if not ref and c and y.k in("heap","list","map","set","pair") and x.y.k==y.k and strip(c[-1])["kind"] not in("CXXConstructExpr",) and not s.is_new(c[-1]) and not s.moved(c[-1]): x=s.copy(x)
        s.vty[i]=y;x=s.conv(x,y);t=s.nm(i,d["name"]);s.flush_pre()
        if i in s.boxed: s.emit(f"let {t}: [{s.fl(y)}] = [{x.t}]");return
        z=y.rec and y.k=="heap" and "." not in (y.name or "") and next((q for q in kids(y.rec) if q["kind"]=="CXXDestructorDecl" and not q.get("isImplicit") and any(w["kind"]=="CompoundStmt" and kids(w) for w in kids(s.defs.get(s.canon(q["id"]),q)))),None)
        if z and not ref and c:
            s.emit(f"let {t} = {x.t}");s.drops.append(f"{s.call_name(z)}({'g, ' if s.ctxarg(z) else ''}{t})");return
        a=": "+s.fl(y) if s.needs(x,y) else ""
        s.emit(f"{'var' if i in s.mut else 'let'} {t}{a} = {x.t}")
    def is_place(s,n):
        while n["kind"] in("MemberExpr","ArraySubscriptExpr","CXXOperatorCallExpr","UnaryOperator","CXXMemberCallExpr","ImplicitCastExpr","ParenExpr"):
            if n["kind"]=="CXXMemberCallExpr": return True
            c=kids(n);n=strip(c[1] if n["kind"]=="CXXOperatorCallExpr" and len(c)>1 else c[0])
        return n["kind"] in("DeclRefExpr","CXXThisExpr","CallExpr")
    def steady(s,t):
        """A path whose calls and indices are worked out once."""
        parts=[];d=0;cur=""
        for ch in t:
            if ch in "([{": 
                if ch=="[" and d==0 and cur: parts.append(cur);cur=""
                d+=1
            if ch in ")]}": d-=1
            cur+=ch
            if ch=="]" and d==0: parts.append(cur);cur=""
        if cur: parts.append(cur)
        out="";V=s.varnames()
        for p in parts:
            if p.startswith("["):
                q=p[1:-1]
                if q.isdigit() or re.fullmatch(r"\w+",q) and q not in V: out+=p;continue
                k=s.uniq("at");s.pre.append(f"let {k} = {q}");out+=f"[{k}]"
            elif "(" in p:
                e=p.rindex(")")+1;k=s.uniq("it");s.texts_ty[k]=s.path_ty.get(out+p[:e],INT);s.pre.append(f"let {k} = {out+p[:e]}");out=k+p[e:]
            else: out+=p
        return out
    def varnames(s): return {s.names[i] for i in s.mut if i in s.names}
    def needs(s,x,y):
        t=x.t
        if y.k in("list","map","set") and re.search(r"=> (\[\]|\{\})\)$",t): return True
        if t in("[]","{}","none") or t.startswith("[]") : return True
        if y.k in("long","u64") and (x.lit or x.y.k=="int" or "?" in t): return True
        if y.k in("ptr","opt"): return x.y.k!=y.k or " ? " in t
        if y.k=="list" and re.search(r"\? \[\]|: \[\]",t): return True
        if y.k=="list" and t.startswith(("[","array(")): return y.item is not None or y.a.k in("long","u64","ptr") or t.startswith("[]")
        if " ? " in t and y.k in("num","val"): return False
        return y.k=="fn" and "=>" in t
    def s_ReturnStmt(s,n):
        c=kids(n)
        if s.drops and (not c or s.ret.k=="void"):
            for z in reversed(s.drops): s.emit(z)
        if s.on_return is not None and not c: return s.emit(s.on_return)
        if not c: return s.emit("return")
        if s.ret.k=="void": s.expr_st(c[0]);return s.emit(s.on_return or "return")
        def go():
            x=s.ex(c[0]);x=x if s.ret.k=="row" else s.val(x)
            if s.ret.k=="row":
                if x.t=="none": x=X("-1",s.ret)
                elif x.y.k=="val":
                    m=re.fullmatch(r"g\.(\w+)\.data\[(.*)\]",x.t);x=X(m[2],s.ret) if m else s.bad("component without a row")
            x=s.conv(x,s.ret)
            if s.ret.k in("heap","list","map","set","pair") and not s.ret_ref and x.y.k==s.ret.k and not s.is_new(c[0]) and strip(c[0])["kind"] in("MemberExpr","CXXOperatorCallExpr","ArraySubscriptExpr","CallExpr","CXXMemberCallExpr"): x=s.copy(x)
            if s.post or s.drops:
                k=s.uniq("result");s.flush_pre();s.emit(f"let {k}{': '+s.fl(s.ret) if x.t in('none','[]','{}') else ''} = {x.t}");s.flush_post()
                for z in reversed(s.drops): s.emit(z)
                return "return "+k
            return "return "+x.t
        s.line(go)
    def s_BreakStmt(s,n): s.emit("break")
    def s_ContinueStmt(s,n):
        for x in s.incs[-1] or []: s.expr_st(x)
        s.emit("continue")
    def s_NullStmt(s,n): pass
    def s_AttributedStmt(s,n): s.st(kids(n)[-1])
    def s_CompoundStmt(s,n): s.emit("if true {");s.sub(n);s.emit("}")
    def s_CXXTryStmt(s,n): s.emit(s.bad("try").t);s.sub(kids(n)[0])
    def s_IfStmt(s,n):
        c=kids(n);els=None;s.outer(n)
        if n.get("constexpr"):
            x=s.t.src(c[0])
            v=[q for q in walk(c[0]) if q.get("kind")=="ConstantExpr" and "value" in q]
            if not v and any(q.get("kind")=="RequiresExpr" for q in walk(c[0])): v=[{"value":s.ex(c[0]).t}]
            if v: 
                if v[0]["value"] in("true",True,"1"): return s.st2(c[1])
                return s.st2(c[2]) if len(c)>2 else None
        keep=dict(s.scope)
        if n.get("hasInit") and n.get("hasVar"): s.s_DeclStmt(c.pop(0)); d=c.pop(0);s.s_DeclStmt(d)
        elif n.get("hasInit") or n.get("hasVar"):
            d=c.pop(0);s.s_DeclStmt(d) if d["kind"]=="DeclStmt" else s.st(d)
        s.chain(c[0],c[1],c[2] if n.get("hasElse") else None);s.flush_post()
    def st2(s,n): (s.block(n) if n["kind"]=="CompoundStmt" else s.st(n))
    def outer(s,n): pass
    def chain(s,c,a,b,lead="if "):
        x=s.conv(s.ex(c),BOOL)
        if lead!="if " and (s.pre or s.post):
            s.emit("} else {");s.ind+=1;s.flush_pre();s.emit("if "+x.t+" {");s.flush_post() if False else None;s.sub(a)
            if b is not None: s.emit("} else {");s.sub(b)
            s.emit("}");s.ind-=1;return s.emit("}")
        if s.post:
            k=s.uniq("so");s.flush_pre();s.emit(f"let {k} = {x.t}");s.flush_post();x=X(k,BOOL)
        s.flush_pre();s.emit(lead+x.t+" {");s.sub(a)
        if b is None: return s.emit("}")
        if b["kind"]=="IfStmt" and not b.get("hasInit") and not b.get("hasVar") and not b.get("constexpr"):
            q=kids(b);return s.chain(q[0],q[1],q[2] if b.get("hasElse") else None,"} else if ")
        s.emit("} else {");s.sub(b);s.emit("}")
    def root(s,n):
        n=strip(n)
        while n["kind"] in("MemberExpr","ArraySubscriptExpr","CXXOperatorCallExpr","UnaryOperator","CXXMemberCallExpr") and kids(n):
            c=kids(n);n=strip(c[1] if n["kind"]=="CXXOperatorCallExpr" and len(c)>1 else c[0])
        return n["ref"][0] if n["kind"]=="DeclRefExpr" else None
    def hits(s,e,ids):
        i=s.root(e)
        if i not in ids: return False
        if strip(e)["kind"]=="DeclRefExpr": return True
        d=s.t.decl.get(i);y=(s.vty.get(i) or s.T.of(d["type"])) if d and d.get("type") else VOID
        return y.k in VALK-{"row"} or s.ty(strip(e)).k in("list","map","set")
    def changes(s,n,ids):
        for x in walk(n):
            k=x.get("kind")
            if k in("BinaryOperator","CompoundAssignOperator") and x["opcode"] in ASSIGN or k=="UnaryOperator" and x["opcode"] in("++","--"):
                if s.hits(kids(x)[0],ids): return True
            if k=="CXXOperatorCallExpr" and (s.opname(x) in ASSIGN or s.opname(x) in("++","--")) and s.hits(kids(x)[1],ids): return True
            if k=="CXXMemberCallExpr":
                m=strip(kids(x)[0])
                if m["kind"]=="MemberExpr" and m.get("name","").lstrip("->.") in("push_back","emplace_back","pop_back","clear","resize","insert","erase","assign") and kids(m) and s.root(kids(m)[0]) in ids: return True
        return False
    def s_ForStmt(s,n):
        i=n["inner"];init,cond,inc,body=[(q if q and q.get("kind") else None) for q in(i[0],i[2],i[3],i[4])];keep=dict(s.scope)
        if init and init["kind"]=="DeclStmt" and len(kids(init))==1 and cond and inc:
            d=kids(init)[0];u=strip(inc);c=strip(cond)
            if d["kind"]=="VarDecl" and u["kind"]=="UnaryOperator" and u["opcode"]=="++" and s.root(kids(u)[0])==d["id"] and c["kind"]=="BinaryOperator" and c["opcode"] in("<","<=","!=") and strip(kids(c)[0])["kind"]=="DeclRefExpr" and s.root(kids(c)[0])==d["id"] and s.T.of(d["type"]).k in("int","long"):
                b=kids(c)[1];ids={x["ref"][0] for x in walk(b) if x.get("kind")=="DeclRefExpr"}
                fields=any(x.get("kind")=="MemberExpr" for x in walk(b))
                moved=strip(b)["kind"]=="MemberExpr" and strip(kids(strip(b))[0])["kind"]=="DeclRefExpr" and any(x.get("kind")=="CallExpr" and any(strip(q)["kind"]=="DeclRefExpr" and strip(q)["ref"][0]==s.root(b) and "const" not in q["type"][0] for q in kids(x)[1:]) for x in walk(body))
                if moved: print("LOOP",s.mod,s.fname,strip(b).get("name"))
                if not moved and not s.changes(body,{d["id"]}|ids) and d["id"] not in s.boxed and not (any(x.get("kind")=="CXXThisExpr" for x in walk(b)) and s.changes(body,{None})):
                    s.local.add(d["id"]);y=s.T.of(d["type"]);a=s.ex(kids(d)[-1]);e=s.ex(b);t=s.nm(d["id"],d["name"]);s.vty[d["id"]]=y
                    e=X(e.at(ADD)+"+1",e.y,ADD) if c["opcode"]=="<=" else e
                    if y.k=="long" and a.y.k=="int" and e.y.k=="int": a=X(f"long({a.t})",LONG)
                    s.flush_pre();s.emit(f"for {t} in {a.at(ADD)}..{e.at(ADD)} {{");s.incs.append(None);s.sub(body);s.incs.pop();s.scope=keep;return s.emit("}")
        if init: s.st(init)
        incs=[]
        if inc:
            q=[strip(inc)]
            while q:
                x=q.pop(0)
                if x["kind"]=="BinaryOperator" and x["opcode"]==",": q=[strip(z) for z in kids(x)]+q
                else: incs.append(x)
        x,p,q=s.aside(lambda:s.conv(s.ex(cond),BOOL)) if cond else (X("true",BOOL),0,0)
        if p or q:
            s.emit("while true {");s.ind+=1
            for z in p: s.emit(z)
            k=s.uniq("more");s.emit(f"let {k} = {x.t}")
            for z in q: s.emit(z)
            s.emit(f"if !{k} {{ break }}");s.ind-=1
        else: s.emit(f"while {x.t} {{")
        s.incs.append(incs);s.sub(body);s.ind+=1
        for z in incs: s.expr_st(z);s.flush_pre()
        s.ind-=1;s.incs.pop()
        for z in set(s.scope)-set(keep): keep[z]=object()
        s.scope=keep;s.emit("}")
    def s_WhileStmt(s,n):
        c=kids(n);s.incs.append(None)
        if n.get("hasVar"):
            s.emit("while true {");s.ind+=1;s.s_DeclStmt(c[0]);x=s.conv(s.ex(c[1]),BOOL);s.emit(f"if !{x.at(UN)} {{ break }}");s.ind-=1;s.sub(c[-1]);s.emit("}")
        else:
            x=s.conv(s.ex(c[0]),BOOL)
            if s.pre or s.post:
                s.emit("while true {");s.ind+=1;s.flush_pre();k=s.uniq("more");s.emit(f"let {k} = {x.t}");s.flush_post();s.emit(f"if !{k} {{ break }}");s.ind-=1;s.sub(c[1]);s.emit("}")
            else: s.emit(f"while {x.t} {{");s.sub(c[1]);s.emit("}")
        s.incs.pop()
    def s_DoStmt(s,n):
        c=kids(n);s.emit("while true {");s.incs.append(None);s.sub(c[0]);s.incs.pop();s.ind+=1;x=s.conv(s.ex(c[1]),BOOL);s.flush_pre();s.emit(f"if !{x.at(UN)} {{ break }}");s.ind-=1;s.emit("}")
    def s_CXXForRangeStmt(s,n):
        i=n["inner"];rng=kids([x for x in i if x and x.get("kind")=="DeclStmt"][0])[0];r=kids(rng)[-1];v=kids(kids(n)[-2])[0];body=kids(n)[-1];keep=dict(s.scope);s.incs.append(None)
        w=v["type"][0];ref=w.rstrip().endswith("&");y=s.T.of(v["type"]);s.local.add(v["id"])
        h=s.special_range(r,v,body,ref)
        if not h:
            x=s.ex(r);z=x.y
            if z.k=="ptr": x=X(f"{s.rt('pairs.the')}({x.t})",z.a);z=x.y
            if z.k=="heap" and z.name in s.cfg["walks"]: t,q=s.cfg["walks"][z.name];x=X(t.replace("$",x.at(ATOM)),Ty("list",a=s.T.of((q,None))));z=x.y
            s.flush_pre()
            if z.k=="players":
                k=s.uniq("seat");s.emit(f"for {k} in 0..len({s.seats()}) {{");t=s.nm(v["id"],v["name"]);s.vty[v["id"]]=s.T.of(("nemi::PlayerInfo",None));s.emit(f"\tlet {t} = {s.player(k).t}")
            elif z.k in("map","set"):
                ks=s.uniq("key");s.emit(f"for {ks} in {s.rt('pairs.in_order_of_keys')}({x.t}) {{");s.ind+=1
                def kx(): return X(f"{s.rt('pools.unpacked')}({ks})",z.a) if z.a.k=="val" else s.conv(X(ks,LONG if z.a.k=="enum" else z.a),z.a) if z.a.k!="enum" else X(f"{s.enum_of(z.a)}(int({ks}))",z.a)
                if v["kind"]=="DecompositionDecl":
                    bs=[q for q in kids(v) if q["kind"]=="BindingDecl"]
                    for j,b in enumerate(bs[:2]): s.local.add(b["id"]);s.t.decl[b["id"]]=b;s.subst[b["id"]]=kx() if j==0 else X(f"{x.at(ATOM)}[{ks}]",z.b)
                elif z.k=="map": s.vty[v["id"]]=Ty("pair",a=z.a,b=z.b);s.subst[v["id"]]=X(s.uniq("both"),Ty("pair",a=z.a,b=z.b));s.emit(f"let {s.subst[v['id']].t} = {s.rt('pairs.Pair')} {{ a: {kx().t}, b: {x.at(ATOM)}[{ks}] }}")
                else: s.subst[v["id"]]=kx()
                s.ind-=1
            elif z.k=="list" or z.k=="str":
                e=z.a if z.k=="list" else INT
                if v["kind"]=="DecompositionDecl":
                    t=s.uniq("row");s.emit(f"for {t} in {x.t} {{");s.ind+=1;s.bind(v,X(t,e));s.ind-=1
                else:
                    if y.k in("bad","fn") or y.k!=e.k: y=e
                    s.vty[v["id"]]=y
                    if ref and "const" not in w and y.k in VALK and v["id"] in s.refmut:
                        k=s.uniq("at_"+v["name"]);p=s.steady(x.t) if not s.simple_path(x.t) else x.t;s.flush_pre();s.subst[v["id"]]=X(f"{p}[{k}]",y);s.emit(f"for {k} in 0..len({p}) {{")
                    elif v["id"] in s.mut or v["id"] in s.boxed:
                        t=s.nm(v["id"],v["name"]);f=s.uniq("each_"+v["name"]);s.emit(f"for {f} in {x.t} {{");q=X(f,y);q=q if y.k in VALK or ref else s.copy(q)
                        s.emit("\t"+(f"let {t} = [{q.t}]" if v["id"] in s.boxed else f"var {t} = {q.t}"))
                    else:
                        t=s.nm(v["id"],v["name"])
                        if s.grows(x.t,body,r):
                            k=s.uniq("at_"+v["name"]);s.emit(f"for {k} in 0..len({x.t}) {{");s.emit(f"\tlet {t} = {x.at(ATOM)}[{k}]")
                        else: s.emit(f"for {t} in {x.t} {{")
            else: s.emit(s.bad("loop over "+str(z)).t+" {")
        s.sub(body);s.incs.pop();s.scope=keep;s.emit("}")
    def grows(s,t,body,r): i=s.root(r);return i is not None and s.changes(body,{i})
    def enum_of(s,y): n=s.tyname(y);m,_,c=n.rpartition(".");return (m+"." if m else "")+snake(c)+"_of"
    def special_range(s,r,v,body,ref):
        """sides, seats and entities in order: ranges of the engine."""
        q=strip(r)
        if q["kind"]!="CallExpr" : return False
        f=strip(kids(q)[0])
        if f["kind"]!="DeclRefExpr" or f["ref"][0] not in s.t.decl: return False
        d=s.t.decl[f["ref"][0]];name=d["name"]
        ts=list(s.T.targs(d))
        if name in("sideEconomies","allSides","sidesWith","byIndex"):
            y=s.T.of((ts[0],None)) if ts else s.T.of(("nemi::game::PlayerEconomy",None))
            if name=="sideEconomies": y=s.T.of(("nemi::game::PlayerEconomy",None))
            p=s.pool(y);t=s.nm(v["id"],v["name"]);s.vty[v["id"]]=y if y.k!="val" else Ty("row",y.rec,name=y.name)
            g=s.rt({"sideEconomies":"sides.all","allSides":"sides.all","sidesWith":"sides.having","byIndex":"pools.by_index"}[name])
            e=s.uniq("at_"+v["name"]);s.emit(f"for {e} in {g}({'' if name=='byIndex' else 'g, '}{p}) {{");s.ind+=1
            if name=="byIndex": s.emit(f"let {t} = {s.rt('pools.row')}({p}, {e})" if y.k=="val" else f"let {t} = {s.rt('pools.get')}({p}, {e})")
            else: s.emit(f"let {t} = {s.rt('sides.of')}(g, {p}, {e})")
            s.ind-=1;return True
        return False
    def decomp(s,d):
        c=kids(d);init=next(x for x in c if x["kind"]!="BindingDecl");x=s.val(s.ex(init))
        if not s.simple_path(x.t): t=s.uniq("parts");s.emit(f"let {t} = {x.t}");x=X(t,x.y)
        s.bind(d,x)
    def bind(s,d,x):
        bs=[q for q in kids(d) if q["kind"]=="BindingDecl"];y=x.y
        for j,b in enumerate(bs):
            s.local.add(b["id"]);s.t.decl[b["id"]]=b
            if y.k=="pair": z=X(x.t+"."+"ab"[j],[y.a,y.b][j])
            elif y.k in("heap","val") and y.rec: f=s.T.fields(y.rec)[j];z=X(x.t+"."+snake(f["name"]),s.T.of(f["type"]))
            elif y.k=="list": z=X(f"{x.t}[{j}]",y.a)
            else: z=s.bad("binding of "+str(y))
            s.subst[b["id"]]=z
    def s_SwitchStmt(s,n):
        c=kids(n)
        if n.get("hasInit") or n.get("hasVar"): s.s_DeclStmt(c.pop(0))
        x=s.ex(c[0]);body=c[-1];groups=[];s.flush_pre()
        if not re.fullmatch(r"[\w.]+",x.t): k=s.uniq("kind");s.emit(f"let {k} = {x.t}");x=X(k,x.y)
        def un(q,l):
            if q["kind"]=="CaseStmt":
                l.append(s.ex(kids(q)[0]));return un(kids(q)[-1],l) if len(kids(q))>1 else None
            if q["kind"]=="DefaultStmt": l.append(None);return un(kids(q)[-1],l)
            return q
        for q in kids(body):
            if q["kind"] in("CaseStmt","DefaultStmt"): l=[];z=un(q,l);groups.append((l,[z] if z else []))
            elif groups: groups[-1][1].append(q)
        def ends(z):
            if not z: return False
            k=z[-1]["kind"]
            return k in("BreakStmt","ReturnStmt","ContinueStmt") or strip(z[-1])["kind"]=="CXXThrowExpr" or k=="CompoundStmt" and ends(kids(z[-1])) or k=="IfStmt" and z[-1].get("hasElse") and all(ends([w]) for w in kids(z[-1])[-2:])
        merged=[];wait=[]
        for l,z in groups:
            if not z: wait+=l;continue
            merged.append((wait+l,z));wait=[]
        for a in range(len(merged)):
            if a+1<len(merged) and not ends(merged[a][1]): s.emit(s.bad("case that falls through").t);break
        merged=[g for g in merged if None not in g[0]]+[g for g in merged if None in g[0]];lead="if ";s.incs.append(s.incs[-1])
        for l,z in merged:
            z=s.no_break(z)
            if None in l:
                if lead=="if ": 
                    for q in z: s.st2(q)
                    s.incs.pop();return
                s.emit("} else {")
            else: s.emit(lead+"||".join(s.cmp("==",x,q).t for q in l)+" {")
            lead="} else if ";s.ind+=1;keep=dict(s.scope)
            for q in z: s.st2(q)
            s.scope=keep;s.ind-=1
        s.incs.pop();s.emit("}")
    def no_break(s,z):
        if z and z[-1]["kind"]=="BreakStmt": z=z[:-1]
        if z and z[-1]["kind"]=="CompoundStmt": q=dict(z[-1]);q["inner"]=s.no_break(kids(z[-1]));z=z[:-1]+[q]
        def inner(q):
            if q.get("kind") in("ForStmt","WhileStmt","DoStmt","CXXForRangeStmt","SwitchStmt","LambdaExpr"): return False
            return q.get("kind")=="BreakStmt" or any(inner(w) for w in kids(q))
        def ends(z):
            if not z: return False
            q=z[-1];k=q["kind"]
            return k in("BreakStmt","ReturnStmt","ContinueStmt") or k=="CompoundStmt" and ends(kids(q)) or k=="IfStmt" and bool(q.get("hasElse")) and all(ends([w]) for w in kids(q)[-2:])
        def flat(q): return kids(q) if q["kind"]=="CompoundStmt" else [q]
        def rest(z):
            """The statements without their break: what follows it goes into the other branch."""
            out=[]
            for i,q in enumerate(z):
                if q["kind"]=="BreakStmt": return out
                if not inner(q): out.append(q);continue
                more=z[i+1:]
                if q["kind"]=="CompoundStmt": return out+rest(kids(q)+more)
                if q["kind"]!="IfStmt": s.emit(s.bad("break inside of a case").t);return out
                c=kids(q);n=-2 if q.get("hasElse") else -1;a=flat(c[n]);b=flat(c[-1]) if n==-2 else []
                a=rest(a if ends(a) else a+more);b=rest(b if ends(b) else b+more)
                e=dict(q);box=lambda l,w:{"kind":"CompoundStmt","b":w.get("b"),"e":w.get("b"),"inner":l}
                e["inner"]=c[:n]+[box(a,c[n])]+([box(b,c[-1])] if b else []);e["hasElse"]=bool(b);return out+[e]
            return out
        if any(inner(q) for q in z): return rest(z)
        return z
    # ---- the loop over entities
    def each(s,d,a,n):
        l=s.lam_of(a[-1]);ts=[]
        for x in kids(d):
            if x["kind"]!="TemplateArgument": continue
            if x.get("type"): ts.append(x["type"][1] or x["type"][0])
            ts+=[y["type"][1] or y["type"][0] for y in kids(x) if y.get("type") and y["kind"]=="TemplateArgument"]
        ts=[t for t in ts if "(lambda" not in t and "function<" not in t]
        if not l: return s.emit(s.bad("each with a function").t)
        op=s.lam_op(l);ps=s.params(op);body=[c for c in kids(op) if c["kind"]=="CompoundStmt"][-1];keep=dict(s.scope)
        ys=[s.T.of((t,None)) for t in ts];P=[s.pool(y) for y in ys]
        for x in walk(op):
            if x.get("kind") in("VarDecl","ParmVarDecl","BindingDecl","DecompositionDecl"): s.local.add(x["id"])
        i=s.uniq("i");s.emit(f"for {i} in 0..len({P[0]}.owner) {{");s.ind+=1
        s.emit(f"if {i}>=len({P[0]}.owner) {{ break }}")
        used={x["ref"][0] for x in walk(body) if x.get("kind")=="DeclRefExpr"}
        e=None
        if ps[0]["id"] in used or len(ys)>1:
            e=s.nm(ps[0]["id"],ps[0].get("name") or "e");s.vty[ps[0]["id"]]=Ty("val",s.t.records.get("Entity"),name="pools.Entity");s.emit(f"let {e} = {P[0]}.owner[{i}]")
        const=d["name"].endswith("Const")
        for j,(p,y) in enumerate(zip(ps[1:],ys)):
            named=p["id"] in used
            if j==0:
                if named and y.k=="val": s.subst[p["id"]]=X(i,Ty("row",y.rec,name=y.name))
                elif named: t=s.nm(p["id"],p["name"]);s.vty[p["id"]]=y;s.emit(f"let {t} = {s.rt('pools.look_at' if const else 'pools.at')}({P[0]}, {i})")
            else:
                t=s.nm(p["id"],p.get("name") or "c");r=t if y.k=="val" else s.uniq("r");s.vty[p["id"]]=Ty("row",y.rec,name=y.name) if y.k=="val" else y
                s.emit(f"let {r} = {s.rt('pools.row_at')}({P[j]}, {e}.index)");s.emit(f"if {r}<0 {{ continue }}")
        for j,(p,y) in enumerate(zip(ps[1:],ys)):
            if j and y.k!="val" and p["id"] in used: r=s.lines[-1];s.emit(f"let {s.nm(p['id'])} = {s.rt('pools.of_index')}({P[j]}, {e}.index)")
        old=s.on_return,s.ret,s.incs,s.last;s.ret=VOID;s.incs=s.incs+[None]
        def deep(q,inloop):
            k=q.get("kind")
            if k=="LambdaExpr": return False
            if k=="ReturnStmt" and inloop: return True
            return any(deep(w,inloop or k in("ForStmt","WhileStmt","DoStmt","CXXForRangeStmt")) for w in kids(q))
        if deep(body,False):
            caps=s.frees(l)
            s.ind-=1;info=s.lift_body(l,op,body,caps,[(p,y) for p,y in zip(ps,[Ty("val",name="pools.Entity")]+ys)],"each_"+snake(ts[0].split("::")[-1]),VOID)
            s.ind+=1;q=[]
            for p in ps:
                if p["id"] in used or p["id"] in s.names or p["id"] in s.subst: q.append((s.subst[p["id"]].t if p["id"] in s.subst else s.names.get(p["id"],"")))
            s.emit(f"{info[0]}({', '.join(info[1]+[x for x in q if x])})")
        else: s.on_return="continue";s.block(body)
        s.on_return,s.ret,s.incs,_=old;s.scope=keep;s.ind-=1;s.emit("}")
    # ---- lambdas
    def G(s): return ["g"] if "g" in s.scope else []
    def lam_op(s,l):
        r=next(c for c in kids(l) if c["kind"]=="CXXRecordDecl");m=next((c for c in kids(r) if c["kind"]=="CXXMethodDecl" and c["name"]=="operator()"),None)
        if m: return m
        t=next(c for c in kids(r) if c["kind"]=="FunctionTemplateDecl");ms=[c for c in kids(t) if c["kind"]=="CXXMethodDecl"];return ms[-1]
    def frees(s,l):
        op=s.lam_op(l);inside={x["id"] for x in walk(op) if (x.get("kind") or "").endswith("Decl") and "id" in x};out=[]
        def add(i):
            if i in s.lams:
                for j in s.lams[i][1]: add(j)
            elif i in s.subst and i!="self":
                y=s.subst[i]
                for w in re.findall(r"[A-Za-z_]\w*",y.t):
                    for j,m in s.names.items():
                        if m==w and s.scope.get(w)==j and j not in out: out.append(j)
                    if w=="me":
                        if "self" not in out: out.append("self")
                    elif w!="g" and w in s.scope and s.scope[w] is None and ("text",w) not in out: out.append(("text",w))
                if "g." in y.t or y.t=="g": pass
            elif i not in out: out.append(i)
        for x in walk(op):
            if x.get("kind")=="DeclRefExpr" and x["ref"][1] in("VarDecl","ParmVarDecl","BindingDecl","DecompositionDecl") and x["ref"][0] not in inside and x["ref"][0] in s.local: add(x["ref"][0])
            if x.get("kind")=="CXXThisExpr" and s.self_ty and s.self_ty.k!="ctx" and "self" not in out: out.append("self")
        return out
    def cap(s,i):
        """(name, type, box) of what a lifted function takes along"""
        if i=="self": return "me",s.self_ty,False
        if isinstance(i,tuple): return i[1],s.texts_ty.get(i[1],INT),False
        d=s.t.decl[i];y=s.vty.get(i) or s.T.of(d["type"]);return s.nm(i,d.get("name")),y,i in s.boxed
    def lift_body(s,l,op,body,caps,ps,name,ret):
        """A function of its own out of the body of a lambda: its name and what goes along."""
        n="_"+name;c=2;b=n
        if n in s.names_in[s.mod]: n=b=b+"_"+snake(s.fname).strip("_")
        while n in s.names_in[s.mod]: n=f"{b}{c}";c+=1
        s.names_in[s.mod].add(n);C=[s.cap(i) for i in caps if i in s.vty or i=="self" or isinstance(i,tuple) or s.T.of(s.t.decl[i]["type"]).k!="ctx"]
        gives=s.G()+[c[0] for c in C];head=(["g: "+s.fl(CTX)] if s.G() else [])+[f"{t}: "+("["+s.fl(y)+"]" if box else s.fl(y)) for t,y,box in C]
        used={x["ref"][0] for x in walk(body) if x.get("kind")=="DeclRefExpr"};pre=[]
        for p,y in ps:
            if p["id"] in s.subst: s.vty[p["id"]]=s.subst[p["id"]].y;t0=s.subst.pop(p["id"]);t=s.nm(p["id"],p.get("name"));y=t0.y;head.append(f"{t}: {s.fl(y)}");s.moved_params[p["id"]]=t0;continue
            if p["id"] not in used and p["id"] not in s.names: continue
            t=s.nm(p["id"],p.get("name") or "x");y=s.vty.get(p["id"],y);
            if y.k=="ctx": continue
            head.append(f"{t}: {s.fl(y)}")
        keep=(s.lines,s.ind,s.on_return,s.ret,s.incs,s.last,s.pre,s.post,s.ret_ref);D=s.drops;s.drops=[];s.lines=[];s.ind=1;s.on_return=None;s.ret=ret;s.incs=[None];s.pre=[];s.post=[];q0=op["type"][0];s.ret_ref=(q0.split("->")[-1] if "->" in q0 else q0.split("(")[0]).strip().endswith("&") and "const" not in (q0.split("->")[-1] if "->" in q0 else q0.split("(")[0])
        for p in pre: s.emit(p)
        s.block(body);s.settle_boxes(head);lines=s.lines;s.lines,s.ind,s.on_return,s.ret,s.incs,s.last,s.pre,s.post,s.ret_ref=keep;s.drops=D
        for p,_ in ps:
            if p["id"] in s.moved_params: s.subst[p["id"]]=s.moved_params.pop(p["id"])
        r=s.fl(ret);s.extra.append(f"fn {n}({', '.join(head)}){' -> '+r if r else ''} {{\n"+"\n".join(lines)+"\n}\n");return n,gives
    def lam_ret(s,op): return s.within(op,lambda:s.lam_ret_(op))
    def lam_ret_(s,op):
        t=op["type"][0]
        if "->" in t: return s.T.of((t.split("->")[-1].strip(),None))
        t=t.split("(")[0].strip()
        if t not in("auto","decltype(auto)"): return s.T.of((t,None))
        def own(x):
            for q in kids(x):
                if q["kind"]!="LambdaExpr": yield q;yield from own(q)
        for x in own(op):
            if x["kind"]=="ReturnStmt" and kids(x): return s.ty(strip(kids(x)[0]))
        return VOID
    def lift(s,l,name):
        if id(l) in s.lifted: return s.lifted[id(l)]
        op=s.lam_op(l);caps=s.frees(l)
        for x in walk(op):
            if x.get("kind") in("VarDecl","ParmVarDecl","BindingDecl","DecompositionDecl"): s.local.add(x["id"])
        ps=s.params(op);body=[c for c in kids(op) if c["kind"]=="CompoundStmt"][-1];keep=dict(s.scope);ret=s.lam_ret(op)
        n="_"+snake(name).rstrip("_");b=n;c=2
        if n in s.names_in[s.mod]: n=b=b+"_"+snake(s.fname).strip("_")
        while n in s.names_in[s.mod]: n=f"{b}{c}";c+=1
        s.names_in[s.mod].add(n);C=[s.cap(i) for i in caps if i in s.vty or i=="self" or isinstance(i,tuple) or s.T.of(s.t.decl[i]["type"]).k!="ctx"]
        info=(n,caps,[c[0] for c in C],ps,ret);s.lifted[id(l)]=info
        head=(["g: "+s.fl(CTX)] if s.G() else [])+[f"{t}: "+("["+s.fl(y)+"]" if box else s.fl(y)) for t,y,box in C];pre=[]
        for p in ps:
            y=s.T.of(p["type"])
            if y.k=="ctx": s.subst[p["id"]]=X("g",CTX);continue
            t=s.nm(p["id"],p.get("name") or "unused");s.vty[p["id"]]=y
            if s.is_box(p): s.boxed.add(p["id"]);head.append(f"{t}: [{s.fl(y)}]")
            elif p["id"] in s.boxed: q=s.uniq("from_"+t);head.append(f"{q}: {s.fl(y)}");pre.append(f"let {t} = [{q}]")
            elif p["id"] in s.mut: q=s.uniq("from_"+t);head.append(f"{q}: {s.fl(y)}");pre.append(f"var {t} = {q}")
            else: head.append(f"{t}: {s.fl(y)}")
        save=(s.lines,s.ind,s.on_return,s.ret,s.incs,s.last,s.pre,s.post,s.ret_ref);D=s.drops;s.drops=[];s.lines=[];s.ind=1;s.on_return=None;s.ret=ret;s.incs=[None];s.pre=[];s.post=[];q0=op["type"][0];s.ret_ref=(q0.split("->")[-1] if "->" in q0 else q0.split("(")[0]).strip().endswith("&") and "const" not in (q0.split("->")[-1] if "->" in q0 else q0.split("(")[0])
        for p in pre: s.emit(p)
        s.block(body);s.settle_boxes(head);lines=s.lines;s.lines,s.ind,s.on_return,s.ret,s.incs,s.last,s.pre,s.post,s.ret_ref=save;s.drops=D;s.scope=keep
        r=s.fl(ret);s.extra.append(f"fn {n}({', '.join(head)}){' -> '+r if r else ''} {{\n"+"\n".join(lines)+"\n}\n");return info
    def lam_var(s,d,l): s.lams[d["id"]]=s.lift(l,d["name"])
    def lam_value(s,i,G=None):
        n,caps,gives,ps,ret=s.lams[i];a=[f"p{j+1}" for j,p in enumerate(ps) if s.T.of(p["type"]).k!="ctx"]
        return ("("+", ".join(a)+")" if len(a)!=1 else a[0])+f" => {n}({', '.join(s.G()+gives+a)})"
    def lam_call(s,i,a,n):
        name,caps,gives,ps,ret=s.lams[i];out=[]
        for p,e in zip(ps,a):
            y=s.T.of(p["type"])
            if y.k=="ctx": continue
            if s.is_box(p): out.append(s.boxarg(e));continue
            x=s.ex(e)
            if y.k=="row":
                if x.t=="none": x=X("-1",y)
                elif x.y.k=="val": m=re.fullmatch(r"g\.(\w+)\.data\[(.*)\]",x.t);x=X(m[2],y) if m else s.bad("component without a row")
            else: x=s.conv(s.val(x),y)
            out.append(x.t)
        return X(f"{name}({', '.join(s.G()+gives+out)})",ret if ret.k!="bad" else s.ty(n))
    def lam_inline(s,l):
        op=s.lam_op(l);ps=s.params(op);body=[c for c in kids(op) if c["kind"]=="CompoundStmt"][-1];q=kids(body)
        for x in walk(op):
            if x.get("kind") in("VarDecl","ParmVarDecl"): s.local.add(x["id"])
        if len(q)==1 and q[0]["kind"]=="ReturnStmt" and kids(q[0]) and not any(s.is_box(p) for p in ps):
            keep=dict(s.scope);a=[]
            for p in ps:
                y=s.T.of(p["type"])
                if y.k=="ctx": s.subst[p["id"]]=X("g",CTX);a.append("_");continue
                if y.k=="row": s.vty[p["id"]]=y
                a.append(s.nm(p["id"],p.get("name") or "unused"))
            n=(len(s.pre),len(s.post));x=s.conv(s.val(s.ex(kids(q[0])[0])),s.lam_ret(op));s.scope=keep
            if (len(s.pre),len(s.post))==n: return X(("("+", ".join(a)+")" if len(a)!=1 else a[0])+" => "+x.t,Ty("fn",name="lambda"),TERN)
        info=s.lift(l,"step");a=[f"p{j+1}" for j,p in enumerate(ps) if s.T.of(p["type"]).k!="ctx"]
        return X(("("+", ".join(a)+")" if len(a)!=1 else a[0])+f" => {info[0]}({', '.join(s.G()+info[2]+a)})",Ty("fn",name="lambda"),TERN)
    # ------------------------------------------------ functions
    def analyse(s,d):
        s.mut=set();s.refmut=set();s.mutated_lists=set()
        def note(e,inside):
            i=s.root(e);q=strip(e)
            if q["kind"]=="ConditionalOperator":
                for z in kids(q)[1:]: note(z,inside)
                return
            if i is None: return
            direct=q["kind"]=="DeclRefExpr";dd=s.t.decl.get(i);s.refmut.add(i)
            y=s.T.of(dd["type"]) if dd and dd.get("type") else VOID
            if direct or y.k in VALK-{"row"}:
                s.mut.add(i)
                if inside is not None and i not in inside: s.boxed.add(i)
            if direct: s.mutated_lists.add(i)
        def go(n,inside):
            k=n.get("kind")
            if k=="LambdaExpr":
                op=s.lam_op(n);ins={x["id"] for x in walk(op) if (x.get("kind") or "").endswith("Decl") and "id" in x}
                for c in kids(op):
                    if c["kind"]=="CompoundStmt": go(c,ins)
                return
            if k in("BinaryOperator","CompoundAssignOperator") and n["opcode"] in ASSIGN or k=="UnaryOperator" and n["opcode"] in("++","--"): note(kids(n)[0],inside)
            if k=="CXXOperatorCallExpr" and (s.opname(n) in ASSIGN or s.opname(n) in("++","--")): note(kids(n)[1],inside)
            if k=="CXXMemberCallExpr":
                m=strip(kids(n)[0])
                if m["kind"]=="MemberExpr" and kids(m):
                    nm=m.get("name","").lstrip("->.");i=s.root(kids(m)[0]);q=strip(kids(m)[0])
                    if nm in("fetch_add","store"): note(kids(m)[0],inside)
                    if nm in("reset","append","push_back","clear") and q["kind"]=="DeclRefExpr":
                        y=s.T.of(s.t.decl[i]["type"]) if i in s.t.decl else VOID
                        if y.k in("str","opt","ptr"): note(kids(m)[0],inside)
                f=s.t.decl.get(m.get("referencedMemberDecl")) if m["kind"]=="MemberExpr" else None;boxes(f,kids(n)[1:],inside)
            if k in("CallExpr","CXXOperatorCallExpr"):
                f=strip(kids(n)[0]);f=s.t.decl.get(f["ref"][0]) if f["kind"]=="DeclRefExpr" else None
                if s.is_archive(f):
                    for a in kids(n)[2:]: note(a,None if strip(a)["kind"]!="DeclRefExpr" else inside)
                    for c in kids(n)[2:]: go(c,inside)
                    return
            if k=="CallExpr":
                f=strip(kids(n)[0]);sn=s.std_name(n)
                if sn=="swap":
                    for a in kids(n)[1:]: note(a,inside)
                if f["kind"]=="DeclRefExpr": boxes(s.t.decl.get(f["ref"][0]),kids(n)[1:],inside)
            if k=="CXXOperatorCallExpr" and s.opname(n)=="()":
                i=s.root(kids(n)[1]);v=s.t.decl.get(i);l=v and kids(v) and s.lam_of(kids(v)[-1])
                if l: boxes(s.lam_op(l),kids(n)[2:],inside)
                elif v is not None and s.T.of(v["type"]).k=="fn" and s.T.of(v["type"]).rec: boxes(s.T.of(v["type"]).rec,kids(n)[2:],inside)
            for c in kids(n): go(c,inside)
        def boxes(f,a,inside):
            if not f or f.get("kind") not in("FunctionDecl","CXXMethodDecl","CXXConstructorDecl"): return
            for p,e in zip(s.params(f),a):
                if s.is_box(p):
                    q=strip(e);i=s.root(e)
                    if q["kind"]=="DeclRefExpr" and q["ref"][0] in s.t.decl and not s.t.decl[q["ref"][0]]["type"][0].rstrip().endswith("&"): s.boxed.add(q["ref"][0]);s.mut.add(q["ref"][0])
                    elif i is not None: s.refmut.add(i);(s.t.decl.get(i) and s.T.of(s.t.decl[i]["type"]).k in VALK-{"row"} and s.mut.add(i))
        for c in kids(d):
            if c["kind"] in("CompoundStmt","CXXCtorInitializer"): go(c,None)
    def function(s,d):
        m,name=s.fn(d);s.mod=m;s.fdecl=d;s.drops=[]
        if name in s.hand.get(m,((),))[0]:
            s.report[(m,name)]=(d["name"],[])
            if "// deep" not in s.hand[m][2]: return
            s.deep.add(m);n=len(s.out[m]);w=s.why.copy();s.function2(d,m,name);del s.out[m][n:];s.why=w;s.report[(m,name)]=(d["name"],[]);return
        s.function2(d,m,name)
    def function2(s,d,m,name):
        s.fname=d["name"];s.file=(d.get("loc") or spot(d["b"]))[0];s.text=s.t.text(s.t.files[s.file]);s.local=set();s.subst={};s.lams={};s.iters={};s.boxed=set();s.vty={};s.names={};s.scope={};s.lifted={};s.extra=[];s.lines=[];s.ind=1;s.incs=[None];s.on_return=None;s.pre=[];s.post=[];s.moved_params={};s.texts_ty={};s.fbad=[]
        for x in walk(d):
            if x.get("kind") in("VarDecl","ParmVarDecl","BindingDecl","DecompositionDecl"): s.local.add(x["id"]);s.t.decl[x["id"]]=x
        chain=[];q=s.t.parent.get(s.canon(d["id"])) or s.t.parent.get(d["id"])
        while q:
            if q["kind"] in("CXXRecordDecl","ClassTemplateSpecializationDecl"): chain.append(q)
            q=s.t.parent.get(q["id"])
        s.T.ns=(s.t.decl.get(s.canon(d["id"]),d).get("scope") or "").split("::~")[0];s.T.scope(d,chain);s.analyse(d);par=s.t.parent.get(s.canon(d["id"])) or s.t.parent.get(d["id"])
        while par and par["kind"]=="FunctionTemplateDecl": par=s.t.parent.get(par["id"])
        own=par if par and par["kind"] in("CXXRecordDecl","ClassTemplateSpecializationDecl") else None
        if own is None and d["kind"]=="CXXMethodDecl": own=s.T.rec((d.get("scope") or "").split("::~")[0])
        s.self_ty=None;head=[]
        t=d["type"][0];r=t.split("->")[-1].strip() if t.startswith("auto") and "->" in t else t.split("(")[0].strip()
        s.ret=s.T.of((r,None)) if d["kind"]!="CXXConstructorDecl" else VOID;s.ret_ref=r.endswith("&")
        if r.startswith("auto") and "->" not in t: s.ret=s.lam_ret(d)
        if s.ctxarg(d): head.append("g: "+s.fl(CTX));s.scope["g"]=None
        pre=[];ctor=d["kind"]=="CXXConstructorDecl"
        if own:
            y=s.T.of((own.get("q") or own["name"],None));s.self_ty=y
            if y.k!="ctx" and s.t.decl.get(s.canon(d["id"]),d).get("storageClass")!="static" and d.get("storageClass")!="static" and not ctor:
                if y.k=="val" and s.T.norm(own.get("q",""))in s.T.comps: y=s.self_ty=Ty("row",y.rec,name=y.name)
                head.append("me: "+s.fl(y));s.scope["me"]=None
        for p in s.params(d):
            y=s.pt(p)
            if y.k=="ctx": s.subst[p["id"]]=X("g",CTX);continue
            t=s.nm(p["id"],p.get("name") or "unused");s.vty[p["id"]]=y
            if s.is_box(p): s.boxed.add(p["id"]);head.append(f"{t}: [{s.fl(y)}]")
            elif p["id"] in s.boxed: q=s.uniq("from_"+t);head.append(f"{q}: {s.fl(y)}");pre.append(f"let {t} = [{q}]")
            elif p["id"] in s.mut and y.k in("list","map","set","heap","pair") and p["type"][0].rstrip().endswith("&"): head.append(f"{t}: {s.fl(y)}")
            elif p["id"] in s.mut and not (y.k in("list","map","set","heap") and not p["id"] in s.mutated_lists): q=s.uniq("from_"+t);head.append(f"{q}: {s.fl(y)}");pre.append(f"var {t} = {q}")
            else: head.append(f"{t}: {s.fl(y)}")
        for p in pre: s.emit(p)
        body=next(c for c in kids(d) if c["kind"] in("CompoundStmt","CXXTryStmt"))
        if ctor:
            s.emit(f"let me = {s.zero(s.self_ty)}" if s.self_ty.k!="val" else f"var me = {s.zero(s.self_ty)}")
            for c in kids(d):
                if c["kind"]=="CXXCtorInitializer" and kids(c): s.ctor_init(c)
            s.ret=VOID;s.on_return="return me"
        s.last=(spot(body["b"]) or (0,0))[1];s.block(body)
        if ctor: s.emit("return me")
        o=spot(d["b"]);com=[]
        if o:
            t=s.text[:o[1]].decode(errors="replace").split("\n");t.pop()
            while t and t[-1].strip().startswith(("//","template")): 
                z=t.pop().strip()
                if z.startswith("//"): com.insert(0,re.sub(r"^///?","//",z))
        s.settle_boxes(head)
        r=s.fl(s.ret) if not ctor else s.fl(s.self_ty)
        w="\n".join(com)+("\n" if com else "")+f"fn {name}({', '.join(head)}){' -> '+r if r else ''} {{\n"+"\n".join(s.lines)+"\n}\n"
        s.report[(m,name)]=(d["name"],list(s.fbad));s.out[m]+=s.extra+[w]
    def settle_boxes(s,head):
        """Names that get a value back from a box are not `let`."""
        L=s.lines
        for i,l in enumerate(list(L)):
            m=re.fullmatch(r"\t*(\w+) = at_\w+\[0\]",l)
            if not m: continue
            n=m[1]
            for j in range(len(L)-1,-1,-1):
                q=re.match(r"(\t*)let "+n+r"\b(?=[ :])",L[j])
                if q: L[j]=L[j].replace("let ","var ",1);break
                q=re.match(r"(\t*)for "+n+r" in ",L[j])
                if q: L[j]=L[j].replace("for "+n,"for each_"+n,1)+"\n"+q[1]+"\tvar "+n+" = each_"+n;break
            for k,h in enumerate(head):
                if h.startswith(n+":") and not any(re.match(r"\t*var "+n+r"\b",z) or "\tvar "+n+" = each_" in z for z in L): head[k]="from_"+h;L.insert(0,f"\tvar {n} = from_{n}")
    def ctor_init(s,c):
        f=c.get("anyInit")
        if strip(kids(c)[0])["kind"]=="CXXDefaultInitExpr": return
        if not f: return s.emit(s.bad("constructor list").t)
        y=s.T.of(f["type"]);x=s.conv(s.val(s.ex(kids(c)[0])),y);s.flush_pre();s.emit(f"me.{snake(f['name'])} = {x.t}")
    # ------------------------------------------------ types, constants, files
    def struct(s,q):
        m,c,r,k=s.used_types[q];s.mod=m;s.T.ns=(r.get("scope") or "").split("::~")[0];s.T.here={}
        if k=="enum":
            v=[x["name"] for x in kids(r) if x["kind"]=="EnumConstantDecl"]
            return f"enum {c} {{ {', '.join(v)} }}\n\nfn ordinal_{snake(c)}(x: {c}) -> int {{\n\treturn match x {{\n"+"\n".join(f"\t\t{x} => {i}" for i,x in enumerate(v))+f"\n\t}}\n}}\n\nfn {snake(c)}_of(n: int) -> {c} {{\n"+"\n".join(f"\tif n=={i} {{ return {c}.{x} }}" for i,x in enumerate(v[1:],1))+f"\n\treturn {c}.{v[0]}\n}}\n"
        fs=[(snake(f["name"]),s.T.of(f["type"]),f) for f in s.fields_of(r)]
        t=("@c value struct " if k=="val" else "struct ")+c+" {\n"+"".join(f"\t{n}: {s.item(y,f) if k=='val' else s.fl(y)}\n" for n,y,f in fs)+"}\n"
        return t
    def said(s,y,deep=0):
        """Whether a type can stand in a struct of the match."""
        if y is None: return True
        if y.k=="fn": return y.null
        if y.k in("bad","ctx"): return False
        if y.k=="ptr" and y.a.k in("num","int","long","bool","void","ctx"): return False
        if y.k in("heap","val") and y.rec:
            q=y.rec.get("q");f=s.t.file(y.rec)
            return True
        return s.said(y.a) and s.said(y.b) and not(y.k in("map","set") and (y.a.k in("pair","heap","opt") or y.a.k=="list" and y.a.a.k not in("long","int")))
    def fields_of(s,r):
        q=r.get("q");out=[]
        if s.cfg["unsaid"].search(s.t.file(r)) and r.get("name")!="HostCharacter": return out
        for f in s.T.fields(r):
            if not f.get("name"): continue
            y=s.T.of(f["type"])
            if q in s.T.kind and not s.said(y): s.left[(q,f["name"])]=str(y);continue
            out.append(f)
        return out
    def item(s,y,f): return ITEM.get(re.sub(r"^const ","",f["type"][1] or f["type"][0]).strip()) or s.fl(y)
    def new(s,q):
        m,c,r,k=s.used_types[q];s.mod=m;s.T.ns=(r.get("scope") or "").split("::~")[0];s.T.here={};s.subst={};s.names={};s.local=set();s.pre=[];s.post=[];s.scope={};s.self_ty=None;out=[]
        for f in s.fields_of(r):
            y=s.T.of(f["type"]);e=[x for x in kids(f) if "Attr" not in x["kind"] and "Comment" not in x["kind"]]
            try: v=s.conv(s.val(s.ex(e[-1])),y).t if e else s.zero(y)
            except Skip: v=s.zero(y)
            out.append(f"{snake(f['name'])}: {v}")
        return f"fn new_{snake(c).rstrip('_')}() -> {c} {{\n\treturn {c} {{\n\t\t"+",\n\t\t".join(out)+"\n\t}\n}\n"
    def cloner(s,q):
        m,c,r,k=s.used_types[q];s.mod=m;fs=[(snake(f["name"]),s.T.of(f["type"])) for f in s.fields_of(r)];n=snake(c).rstrip("_")
        a=f"fn clone_{n}(x: {c}) -> {c} = {c} {{ "+", ".join(f"{f}: {s.copy(X('x.'+f,y)).t}" for f,y in fs)+" }\n"
        return a+f"\nfn become_{n}(x, from: {c}) {{\n"+"\n".join(f"\tx.{f} = {s.copy(X('from.'+f,y)).t}" for f,y in fs)+"\n}\n"
    def run(s,roots,limit=100000):
        if not hasattr(s,'saves'): import saves;s.saves=saves.Saves(s)
        for d in roots: s.want(d)
        n=0
        while s.queue and n<limit:
            d=s.queue.pop();n+=1
            try: s.function(d)
            except Exception as e:
                s.report[s.fn(d)]=(d["name"],["CRASH "+type(e).__name__+" "+str(e)[:60]])
                s.why["CRASH "+type(e).__name__+" "+str(e)[:60]]+=1
                if os.environ.get("RAISE"): import traceback;print("CRASHED",s.fn(d));traceback.print_exc(limit=-3)
    def signature(s,d,name):
        """A function that stays in C++, as the match calls it."""
        s.mod="outside";head=[];used=set();s.T.ns=(s.t.decl.get(s.canon(d["id"]),d).get("scope") or "").split("::~")[0];s.T.at(d)
        if s.ctxarg(d): head.append("g: "+s.fl(CTX))
        par=s.t.parent.get(s.canon(d["id"])) or s.t.parent.get(d["id"])
        while par and par["kind"]=="FunctionTemplateDecl": par=s.t.parent.get(par["id"])
        if par and par["kind"] in("CXXRecordDecl","ClassTemplateSpecializationDecl") and d["kind"]=="CXXMethodDecl" and s.t.decl.get(s.canon(d["id"]),d).get("storageClass")!="static":
            y=s.T.of((par.get("q") or par["name"],None))
            if y.k!="ctx": head.append("me: "+s.fl(Ty("row",y.rec,name=y.name) if y.k=="val" and s.T.norm(par.get("q","")) in s.T.comps else y))
        elif d["kind"]=="CXXMethodDecl" and par is None and s.owner_of.get(s.canon(d["id"])) and s.owner_of[s.canon(d["id"])].k!="ctx": y=s.owner_of[s.canon(d["id"])];head.append("me: "+s.fl(y.a if y.k=="ptr" else y))
        for p in s.params(d):
            y=s.pt(p)
            if y.k=="ctx": continue
            n=snake(p.get("name") or "p")
            while n in used or n in s.mods or n=="me": n+="_"
            used.add(n);t=s.fl(y);head.append(f"{n}: "+("["+t+"]" if s.is_box(p) else t))
        r=d["type"][0].split("(")[0].strip();y=s.T.of((r,None)) if d["kind"]!="CXXConstructorDecl" else s.T.of((par["q"],None));t=s.fl(y)
        return f"fn {name}({', '.join(head)})"+(f" -> {t} {{\n\tpairs.stop(\"{name}\")\n\treturn {s.zero(y)}\n}}\n" if t else f" {{\n\tpairs.stop(\"{name}\")\n}}\n")
    def alike(s,y,a,b):
        if s.mod!="clones" and y.k not in VALK: return s.samer(y)+f"({a}, {b})"
        if y.k in VALK: return f"{a}=={b}"
        return s.samer(y).split(".")[-1]+f"({a}, {b})"
    def settle(s):
        T=s.texts;work=True
        while work:
            work=False
            while s.at_type<len(s.tqueue): q=s.tqueue[s.at_type];s.at_type+=1;T[s.used_types[q][0]].append(s.struct(q));work=True
            for q in [q for q in s.fresh if ("n",q) not in s.made and q in s.used_types]: s.made.add(("n",q));T[s.used_types[q][0]].append(s.new(q));work=True
            for q in [q for q in s.clone if ("c",q) not in s.made and q in s.used_types]: s.made.add(("c",q));T[s.used_types[q][0]].append(s.cloner(q));work=True
            for k,(home,w,y) in list(s.makers.items()):
                if ("m",k) in s.made: continue
                s.made.add(("m",k));work=True;q,names=k
                s.mod=home;r=y.rec;f={x["name"]:x for x in s.T.fields(r)};t=s.tyname(y);n=t.split("[")[0];a,_,b=n.rpartition(".")
                P=[(x,snake(x)+("_" if snake(x) in s.mods else "")) for x in names]
                left={x for x in names if (q,x) in s.left}
                T[home].append(f"fn {w}({', '.join(p+': '+s.fl(s.T.of(f[x]['type'])) for x,p in P)}) -> {t} {{\n\t{'let' if y.k=='heap' else 'var'} it = {(a+'.' if a else '')}new_{snake(b).rstrip('_')}()\n"+"".join(f"\tit.{snake(x)} = {p}\n" for x,p in P if x not in left)+"\treturn it\n}\n")
            for n,y in list(s.clones.items()):
                if ("l",n) in s.made: continue
                s.made.add(("l",n));work=True;s.mod="clones";t=s.fl(y)
                if y.k=="list": b=f"fn {n}(x: {t}) -> {t} {{\n\tlet out: {t} = []\n\tfor v in x {{ push(out, {s.copy(X('v',y.a)).t}) }}\n\treturn out\n}}\n"
                elif y.k=="pair": b=f"fn {n}(x: {t}) -> {t} = pairs.Pair {{ a: {s.copy(X('x.a',y.a)).t}, b: {s.copy(X('x.b',y.b)).t} }}\n"
                elif y.k in("map","set"): b=f"fn {n}(x: {t}) -> {t} {{\n\tlet out: {t} = {{}}\n\tfor k in keys(x) {{ out[k] = {s.copy(X('x[k]',y.b or BOOL)).t} }}\n\treturn out\n}}\n"
                elif y.k=="opt": b=f"fn {n}(x: {t}) -> {t} {{\n\tif let v = x {{ return {s.copy(X('v',y.a)).t} }}\n\treturn none\n}}\n"
                else: b=s.bad("copy of "+str(y)).t
                s.uses["clones"].add("pairs");T["clones"].append(b)
            for n,y in list(s.orders.items()):
                if ("o",n) in s.made: continue
                s.made.add(("o",n));work=True;s.mod="clones";t=s.fl(y)
                def less(y,a,b): return s.before(y).split(".")[-1]+f"({a}, {b})" if y.k=="pair" else f"!{a}&&{b}" if y.k=="bool" else f"{s.ordinal(y)}({a})<{s.ordinal(y)}({b})" if y.k=="enum" else f"{a}<{b}"
                T["clones"].append(f"fn {n}(a, b: {t}) -> bool = {less(y.a,'a.a','b.a')}||{s.alike(y.a,'a.a','b.a')}&&{less(y.b,'a.b','b.b')}\n")
            for n,y in list(s.ones.items()):
                if ("1",n) in s.made: continue
                s.made.add(("1",n));work=True;s.mod="clones";t=s.fl(y)
                f=next(((snake(f["name"]),s.T.of(f["type"])) for f in s.fields_of(y.rec) if s.T.of(f["type"]).k in("int","long","u64","bool","num")),None)
                if not f: T["clones"].append(s.bad("one "+t).t);continue
                f,z=f;o="!was" if z.k=="bool" else f"was==0 ? 1 : 0" if z.k!="num" else f"was=={s.rt('num.zero')}() ? {s.rt('num.one')}() : {s.rt('num.zero')}()"
                T["clones"].append(f"// Whether both are one object: what is written to one is in the other.\nfn {n}(a, b: {t}?) -> bool {{\n\tif let x = a {{\n\t\tif let y = b {{\n\t\t\tlet was = x.{f}\n\t\t\tif y.{f}!=was {{ return false }}\n\t\t\tx.{f} = {o}\n\t\t\tlet one = y.{f}!=was\n\t\t\tx.{f} = was\n\t\t\treturn one\n\t\t}}\n\t\treturn false\n\t}}\n\treturn b==none\n}}\n")
            for n,y in list(s.sames.items()):
                if ("s",n) in s.made: continue
                s.made.add(("s",n));work=True;s.mod="clones";t=s.fl(y);h=f"fn {n}(a, b: {t}) -> bool"
                if y.k=="list": b=h+f" {{\n\tif len(a)!=len(b) {{ return false }}\n\tfor i in 0..len(a) {{\n\t\tif !({s.alike(y.a,'a[i]','b[i]')}) {{ return false }}\n\t}}\n\treturn true\n}}\n"
                elif y.k=="pair": b=h+f" = {s.alike(y.a,'a.a','b.a')}&&{s.alike(y.b,'a.b','b.b')}\n"
                elif y.k=="heap": b=h+" = "+"&&".join(s.alike(s.T.of(f["type"]),"a."+snake(f["name"]),"b."+snake(f["name"])) for f in s.fields_of(y.rec))+"\n"
                else: b=s.bad("comparison of "+str(y)).t
                T["clones"].append(b)
            for i,d in list(s.externs.items()):
                if ("e",i) in s.made: continue
                s.made.add(("e",i));work=True;m,n=s.fn(d);s.uses["outside"].add("pairs")
                if snake(m)+"_"+n in s.hand.get("outside",((),))[0]: continue
                T["outside"].append(s.signature(d,snake(m)+"_"+n));s.uses["outside"].add("pairs")
            if s.queue: s.run([]);work=True
    def files(s,out):
        import shutil
        s.texts=T=collections.defaultdict(list);s.at_type=0;s.made=set();s.settle();s.mod="game"
        want={q for h in s.hand.values() for q in re.findall(r"(?<![\w.])([a-z_]\w*)\.([A-Z]\w*[a-z]\w*)",h[2])}|{(m,q) for m,h in s.hand.items() for q in re.findall(r"(?<![\w.])([A-Z]\w*[a-z]\w*)",re.sub(r"//.*","",h[2]))}
        for r in list(s.t.records.values()):
            if r.get("completeDefinition") and "<" not in r.get("q","") and (s.module(r),r.get("name")) in want: s.tyname(Ty(s.T.struct_kind(r),r,name=r["name"]))
        made={(m,q) for h in s.hand.values() for m,q in re.findall(r"(?<![\w.])([a-z_]\w*)\.new_(\w+)\(",h[2])}|{(m,q) for m,h in s.hand.items() for q in re.findall(r"(?<![\w.])new_(\w+)\(",h[2])}
        for r in list(s.t.records.values()):
            if r.get("completeDefinition") and "<" not in r.get("q","") and r.get("name") and (s.module(r),snake(r["name"]).rstrip("_")) in made: y=Ty(s.T.struct_kind(r),r,name=r["name"]);s.tyname(y);s.zero(y)
        n=-1
        while n!=(len(s.pools),len(s.restype),len(s.core)):
            n=(len(s.pools),len(s.restype),len(s.core));s.mod="game";F=[];N=[]
            G=[(k,s.fl(y),s.zero(y)) for k,y in sorted(s.core.items()) if s.said(y) or s.left.update({("GameCore",k):str(y)})]
            for q,p in sorted(s.pools.items(),key=lambda x:x[1]):
                y=s.T.of(("nemi::"+q,None));y=Ty("val",y.rec,name=y.name) if y.k=="row" else y;F.append(f"\t{p}: pools.Pool[{s.fl(y)}]");N.append(f"\t\t{p}: pools.pool(() => {s.zero(y)})")
            for q,y in sorted(s.restype.items()):
                if q in("SideRoster",): continue
                if not s.said(y): s.left[(q,"")]="resource";continue
                p=s.resname(q);t=s.fl(y);one=False;F.append(f"\t{p}: {t}"+("" if one else "?"));N.append(f"\t\t{p}: "+(s.zero(y) if one else "none"))
            s.uses["game"]|={"command","pools","num","chance","sides","simulation"};s.tyname(Ty("heap",s.T.rec("SimEvent"),name="SimEvent"));s.settle()
        T["game"].append("// What the game itself keeps beside the entities.\nstruct Core {\n"+"".join(f"\t{k}: {t}\n" for k,t,_ in G)+"}\n")
        T["game"].append("""fn create(g: Game) -> pools.Entity = pools.born(g.living)

fn destroy_later(g: Game, e: pools.Entity) { push(g.living.later, e) }

fn flush(g: Game) {
	var i = 0
	while i<len(g.living.later) {
		destroy(g, g.living.later[i])
		i += 1
	}
	while len(g.living.later)>0 { pop(g.living.later) }
}

fn destroy(g: Game, e: pools.Entity) {
	if !pools.alive(g.living, e) { return }
"""+"".join(f"\tpools.drop(g.{p}, e)\n" for p in sorted(s.pools.values()))+"""	pools.gone(g.living, e)
}
""")
        T["game"].append("// A match: its entities with their components, what there is one of, and the step it is in.\nstruct Game {\n\tliving: pools.Living\n\t// The casts of encounters have numbers of their own.\n\tcasting: pools.Living\n\ttick: long\n\ttick_rate: long\n\trestored: long\n\tdt: num.Num\n\tchance: chance.Random\n\tevents: [simulation.SimEvent]\n\t// Commands of the computer players, for the next step.\n\tsent: [command.Command]\n\tside_roster: sides.Roster\n\tcore: Core\n"+"\n".join(F)+"\n}\n\nfn new_game() -> Game {\n\treturn Game {\n\t\tliving: pools.new_living(),\n\t\tcasting: pools.new_living(),\n\t\ttick: 0,\n\t\ttick_rate: 0,\n\t\trestored: 0,\n\t\tdt: num.ratio(1, 20),\n\t\tchance: chance.new_random(),\n\t\tevents: [],\n\t\tsent: [],\n\t\tside_roster: sides.Roster { by_slot: [] },\n\t\tcore: Core { "+", ".join(f"{k}: {z}" for k,_,z in G)+" },\n"+",\n".join(N)+"\n\t}\n}\n")
        import glue
        s.glue=glue.Glue(s);s.out["crossing"].append(s.glue.made())
        while s.at_type<len(s.tqueue): q=s.tqueue[s.at_type];s.at_type+=1;T[s.used_types[q][0]].append(s.struct(q))
        C=collections.defaultdict(list)
        for r in s.consts.values():
            s.mod=r[0]
            if len(r)==4: C[r[0]].append(f"const {r[1]}{': long' if r[3].k=='long' else ''} = {r[2]}")
            elif r[4]: C[r[0]].append(f"const {r[1]}: {s.fl(r[3])} = {r[2]}")
            else: C[r[0]].append(f"fn {r[1]}() -> {s.fl(r[3])} = {r[2]}")
        shutil.rmtree(out,ignore_errors=True);os.makedirs(out);here=os.path.dirname(os.path.abspath(__file__))+"/rt"
        for f in os.listdir(here): open(out+"/"+f,"w").write(re.sub(r"(?m)^use (\w+)$",lambda q:q[0] if q[1] in ROOTED else "use game/"+q[1],open(here+"/"+f).read()))
        for m in set(T)|set(C)|set(s.out)|{'trigger_archive'}:
            if m in s.cfg["foreign"]-{"clones"}: continue
            if m in s.hand:
                own={u.split(" as ")[-1] for u in s.hand[m][1]};s.uses[m]|={u for u in s.hand[m][1] if u.split(" as ")[-1] not in s.uses[m]}
                s.uses[m]|={x for x in re.findall(r"(?<![\w.])([a-z_]\w*)\.[a-zA-Z_]\w*",re.sub(r'//.*|"[^"]*"',"",s.hand[m][2])) if x not in own and (x in T or x in s.out or x in C or x+".fdg" in os.listdir(here))}
                dr={x for l in re.findall(r"(?m)^// drop: (.*)$",s.hand[m][2]) for x in l.split()}
                if m in s.deep: s.out[m]=[x for x in s.out[m] if not re.search(r"(?m)^fn ("+"|".join(dr or {"-"})+r")\(",x) and not ("TODO" in x and "has(std::" in x)]
                s.out[m].append(s.hand[m][2])
            text="\n".join(C[m])+"\n\n"+"\n".join(T[m])+"\n"+"\n".join(s.out[m])
            for a,b in s.cfg["patches"].get(m,()):
                if a not in text: print("PATCH NOT FOUND",m,a[:80]);continue
                text=text.replace(a,b)
            text=writers(by_row(text)).replace('outside.archive_archive_make_archive(','outside.archive_of_text(')
            if m=="save": text=scripts_out(pool_list(text))
            if m=="game_core":
                a=text.index("\tlet ss = g.script_store\n",text.index('"game.scripts"'));b=text.index("\tif len(g.script_stats.owner)!=0",a);text=text[:a]+"\toutside.script_engine_script_store_hash(g, h)\n"+text[b:]
            if m=="through": text=re.sub(r"(?m)^fn through_\w*(?:script_timer|script_cooldowns)\w*\([^\n]*(?:\}|\{\n(?:\t.*\n)*\})$","",text)
            open(f"{out}/{m}.fdg","w").write("".join(f"use {'' if u in ROOTED or ' ' in u else 'game/'}{u}\n" for u in sorted(s.uses[m]) if u!=m)+"\n"+text)
        finish(out)
