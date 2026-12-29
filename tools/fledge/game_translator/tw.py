from places import ROOT, WORK
"""C++ of the game layer to Fledge. Expressions give X(text, type, prec); what is not known becomes TODO(...)."""
import sys,re,json,collections,os
from tw_types import *
ATOM,UN,MUL,ADD,CMP,AND,OR,TERN=10,9,8,7,5,4,3,2
BIT=1     # & | ^ << >> : always in parentheses inside of others
class X:
    __slots__=("t","y","p","lit","neg")
    def __init__(s,t,y,p=ATOM,lit=False,neg=None): s.t=t;s.y=y;s.p=p;s.lit=lit;s.neg=neg
    def at(s,p): return s.t if s.p>=p else "("+s.t+")"
class Skip(Exception): pass
OPP={"==":"!=","!=":"==","<":">=",">":"<=","<=":">",">=":"<"}
def C(a,o,b): return X(a+o+b,BOOL,CMP,False,a+OPP[o]+b)
ASSIGN={"=","+=","-=","*=","/=","%=","&=","|=","^=","<<=",">>="}
class Tr:
    def __init__(s,tree,types,cfg):
        s.t=tree;s.T=types;s.cfg=cfg;s.why=collections.Counter();s.fids={};s.core={};s.outs={};s.stm=None;s.owner_of={};s.path_ty={};s.mods=set();s.modname={};s.names_in=collections.defaultdict(set);s.done={};s.queue=[];s.out=collections.defaultdict(list)
        s.uses=collections.defaultdict(set);s.pairs=set();s.clone=set();s.same=set();s.fresh=set();s.used_types={};s.externs={};s.pools={};s.resources={};s.consts={};s.spec={}
        s.defs={}
        for l in tree.funcs.values():
            for d in l:
                if any(c["kind"] in("CompoundStmt","CXXTryStmt") for c in kids(d)): s.defs[s.canon(d["id"])]=d
        for d in tree.tops: s.module(d)
        s.mods|=cfg["foreign"]
        s.avoid=set()
    def canon(s,i):
        while True:
            d=s.t.decl.get(i);p=d and d.get("previousDecl")
            if p is None or p not in s.t.decl: return i
            i=p
    def bad(s,why):
        s.why[why]+=1; s.fbad.append(why); return X("TODO("+re.sub(r"[^\w .,:<>=*&-]"," ",why)+")",Ty("bad",name=why))
    # ------------------------------------------------ names
    def module(s,d):
        f=s.t.file(d);f=f.replace(ROOT+"","")
        m=s.modname.get(f)
        if m is None:
            b=snake(os.path.basename(f).split(".")[0]);m=s.cfg["modules"].get(f,b)
            s.modname[f]=m;s.mods.add(m)
        return m
    def fn(s,d):
        """module and name of a function"""
        i=s.canon(d["id"])
        if i in s.fids: return s.fids[i]
        df=s.defs.get(i,d); par=s.t.parent.get(i) or s.t.parent.get(df["id"]); m=s.module(df)
        base="drop_"+snake(par.get("name") or "it") if d["kind"]=="CXXDestructorDecl" else snake(d["name"]).rstrip("_") if d["kind"]!="CXXConstructorDecl" else "make_"+snake(par.get("name") or "it")
        if base in KEY: base+="_"
        if base.startswith("operator"): base="op_"+{"==":"same","()":"call","[]":"at","=":"set","<":"less","+":"add","-":"sub","*":"mul","/":"div"}.get(d["name"][8:],"x")
        cls=par if par and par["kind"] in("CXXRecordDecl","ClassTemplateSpecializationDecl") else None
        l=s.names_in[m]
        if (base in l or base in s.mods or cls and base.rstrip("_") in("size","empty","clear","reset","begin","end","find","get","set","add","push","at","op_x","op_same","init","build","update","step","apply")) and cls and s.T.norm(cls.get("q") or cls["name"]) not in CTXN: base=snake(cls["name"]).rstrip("_")+"_"+base.rstrip("_")
        n=base;c=2
        while n in l or n in KEY or n in s.mods or n=="row": n=f"{base.rstrip('_')}{c}";c+=1
        l.add(n);s.fids[i]=(m,n);return s.fids[i]
    def is_out(s,d):
        """What is not translated here: by its file, by what it takes, and what is in Fledge already."""
        i=s.canon(d["id"]);r=s.outs.get(i)
        if r is None:
            df=s.defs.get(i);r=df is None or bool(s.cfg["outside"].search(s.t.file(df))) and not s.cfg["inside"].search(s.t.file(df)) or bool(s.cfg["not"].search(d["type"][0]))
            if not r: r=any(x.get("kind")=="DeclRefExpr" and str(x["ref"][2]).startswith("nemi_fdg_") for x in walk(df))
            if r and s.hand:
                try: m,n=s.fn(df or d)
                except KeyError: m=n=None
                if n in s.hand.get(m,((),))[0]: r=False
            s.outs[i]=r
        return r
    def call_name(s,d):
        df=s.defs.get(s.canon(d["id"]),d)
        if s.is_out(df):
            m,n=s.fn(df);s.externs[s.canon(d["id"])]=df;s.uses[s.mod].add("outside");return "outside."+snake(m)+"_"+n
        m,n=s.fn(d);s.want(d)
        return n if m==s.mod else (s.uses[s.mod].add(m) or f"{m}.{n}")
    def want(s,d):
        i=s.canon(d["id"])
        if i in s.done: return
        s.done[i]=1
        if i in s.defs: s.queue.append(s.defs[i])
        else: s.externs[i]=d
    def rt(s,name):
        """something of the runtime: module.name"""
        m=name.split(".")[0]
        if m!=s.mod: s.uses[s.mod].add(m); return name
        return name[len(m)+1:]
    def fl(s,y,item=False):
        """The type in Fledge."""
        k=y.k
        if k in("int","long","u64","bool","str","f32","f64"): return k
        if k=="num": return s.rt("num.Num")
        if k=="void": return ""
        if k in("enum","heap"): return s.tyname(y)
        if k=="val": return s.rt(y.name) if "." in y.name else s.tyname(y)
        if k=="row": return "int"
        if k=="ptr" and y.a.k=="fn" and y.a.null: return s.fl(y.a)
        if k=="ptr": return s.fl(y.a)+"?" if y.a.k not in("num","int") else "TODO_ptr"
        if k=="opt": x=s.fl(y.a);return x+("" if x.endswith("?") else "?")
        if k=="list": return "["+(y.item or s.fl(y.a))+"]"
        if k=="map": return "{"+s.key(y.a)+": "+s.fl(y.b)+"}"
        if k=="set": return "{"+s.key(y.a)+": bool}"
        if k=="pair": return s.rt("pairs.Pair")+f"[{s.fl(y.a)}, {s.fl(y.b)}]"
        if k=="ctx": return s.rt("game.Game")
        if k=="pool": return s.rt("pools.Pool")+"["+s.fl(y.a)+"]"
        if k=="pbox": return "["+(y.item or s.fl(y.a))+"]"
        if k=="players": return s.rt("game.Game")
        if k=="box": return "["+s.fl(y.a)+"]"
        if k=="json": return s.rt("json_values.Json")
        if k=="fn": return s.fnty(y)
        s.why["type "+str(y.name)]+=1;s.fbad.append("type "+str(y.name));return "TODO_"+re.sub(r"\W+","_",str(y.name))
    def within(s,op,f):
        """f() where the types of the function around a lambda are known."""
        e=s.t.encl.get(op.get("id"));k=(s.T.here,s.T.near)
        if e is not None: s.T.at(e)
        try: return f()
        finally: s.T.here,s.T.near=k
    def fnty(s,y):
        if y.null: z=Ty("fn",y.rec,name=y.name);return "("+s.fnty(z)+")?"
        if y.rec: return s.within(y.rec,lambda:s.fnty_(y))
        return s.fnty_(y)
    def fnty_(s,y):
        if y.rec:
            a=[]
            for p in s.params(y.rec):
                q=s.T.of(p["type"])
                if q.k!="ctx": a.append("["+s.fl(q)+"]" if s.is_box(p) else s.fl(q))
            r=s.fl(s.lam_ret(y.rec));return "fn("+", ".join(a)+")"+(" -> "+r if r else "")
        m=re.match(r"(.*?)\((.*)\)( const)?$",y.name or "")
        if not m: s.why["type of a lambda"]+=1;s.fbad.append("type of a lambda");return "TODO_fn"
        a=[s.fl(s.T.of((x,None))) for x in args_of(m[2])];r=s.fl(s.T.of((m[1].strip(),None)))
        return "fn("+", ".join(x for x in a)+")"+(" -> "+r if r else "")
    def key(s,y): return "str" if y.k=="list" else "u64" if y.k=="val" and y.name=="pools.Entity" else "long" if y.k in("enum","num") else s.fl(y)
    def tyname(s,y):
        r=y.rec;q=r.get("q",r["name"]);n=s.cfg["given"].get(q)
        if n: return s.rt(n[0])+(f"[{s.rt('num.Num')}]" if n[1] else "")
        m=s.module(r)
        if q not in s.used_types:
            c=r["name"]
            if c in s.names_in[m] and "<" not in q: c="".join(x[:1].upper()+x[1:] for x in re.split(r"\W+",q)[-2:])
            b=c;i=2
            while c in s.names_in[m]: c=f"{b}{i}";i+=1
            s.names_in[m].add(c);s.used_types[q]=(m,c,r,y.k)
            s.tqueue.append(q)
        m,c,_,_=s.used_types[q]
        return c if m==s.mod else (s.uses[s.mod].add(m) or f"{m}.{c}")
    def zero(s,y,w=None):
        k=y.k
        if k in("int","long","u64"): return "0"
        if k=="num": return s.rt("num.zero")+"()"
        if k in("f32","f64"): return "0.0"
        if k=="bool": return "false"
        if k=="str": return '""'
        if k=="row": return "-1"
        if k in("ptr","opt"): return "none"
        if k=="pbox": return "[]"
        if k=="ctx": return "g"
        if k=="json": return s.rt("json_values.new_json")+"()"
        if k=="fn" and y.null: return "none"
        if k=="pool": return s.rt("pools.pool")+f"(() => {'long(0)' if y.a.k=='long' else s.zero(y.a)})"
        if k=="list":
            if y.name is None: return "[]"
            z=s.zero(y.a)
            if y.a.k in VALK: return f"array({y.name}, {z})"
            return "["+", ".join([z]*y.name)+"]"
        if k in("map","set"): return "{}"
        if k=="pair": return s.rt("pairs.Pair")+f" {{ a: {s.zero(y.a)}, b: {s.zero(y.b)} }}"
        if k=="enum":
            f=next(c["name"] for c in kids(y.rec) if c["kind"]=="EnumConstantDecl");return s.tyname(y)+"."+f
        if k in("val","heap"):
            if "." in (y.name or ""):
                m,c=y.name.split(".");return s.rt(m+".new_"+snake(c).rstrip("_"))+"()"
            n=s.tyname(y).split("[")[0];m,_,c=n.rpartition(".")
            s.fresh.add(y.rec.get("q"));return (m+"." if m else "")+"new_"+snake(c).rstrip("_")+"()"
        return s.bad("value of "+str(y)).t
    def copy(s,x):
        """A copy of what is not a value."""
        y=x.y
        if y.k in VALK or y.k in("ptr","ctx","bad","json","box"): return x
        if y.k=="opt" and y.a.k in VALK: return x
        if y.k=="list" and (y.a.k in VALK): return X(f"{x.at(ATOM)}[..]",y)
        return X(s.copier(y)+f"({x.t})",y)
    def copier(s,y):
        if y.k=="heap":
            if "." in (y.name or ""): m,c=y.name.split(".");return s.rt(m+".clone_"+snake(c).rstrip("_"))
            n=s.tyname(y).split("[")[0];m,_,c=n.rpartition(".");s.clone.add(y.rec.get("q"));return (m+"." if m else "")+"clone_"+snake(c).rstrip("_")
        n="clone_"+re.sub(r"\W+","_",s.short(y)).strip("_").lower();s.clones[n]=y;s.uses[s.mod].add("clones");return ("" if s.mod=="clones" else "clones.")+n
    def short(s,y):
        if y.k=="list": return "list_"+(y.item or s.short(y.a))
        if y.k=="pair": return "pair_"+s.short(y.a)+"_"+s.short(y.b)
        if y.k in("map","set"): return y.k+"_"+s.short(y.a)+("_"+s.short(y.b) if y.b else "")
        if y.k in("heap","val","enum"): return snake((y.name or "").split(".")[-1])
        if y.k in("opt","ptr"): return "maybe_"+s.short(y.a)
        return y.k
    # ------------------------------------------------ expressions
    def ty(s,n):
        t=n.get("type");return s.T.of(t) if t else VOID
    def ex(s,n):
        f=getattr(s,"x_"+n["kind"],None)
        if f: return f(n)
        c=kids(n)
        if n["kind"] in SKIPC or n["kind"] in("OpaqueValueExpr","CXXRewrittenBinaryOperator","CXXStdInitializerListExpr"): return s.ex(c[0]) if c else s.bad(n["kind"])
        return s.bad(n["kind"])
    def val(s,x):
        """A row as the component itself."""
        if x.y.k=="row": return X(f"{s.pool(x.y)}.data[{x.t}]",Ty("val",x.y.rec,name=x.y.name))
        return x
    def pool(s,y): return "g."+s.poolname(y.rec.get("q"))
    def poolname(s,q):
        if q not in s.pools:
            n=snake(q.split("::")[-1]).rstrip("_");n={"list":"list_"}.get(n,n)
            while n in [p for p in s.pools.values()]: n=snake(q.split("::")[-2])+"_"+n
            n=re.sub(r'\W+','',n);s.pools[q]=n
        return s.pools[q]
    def resname(s,q):
        q=s.T.norm(q)
        if q=="game::Rules": return "rules"
        if q=="game::GameState": return "state"
        if q not in s.resources:
            n=snake(re.sub(r"<.*","",q).split("::")[-1]).rstrip("_");s.resources[q]=n
        return s.resources[q]
    def x_CXXRewrittenBinaryOperator(s,n):
        c=strip(kids(n)[0])
        if c["kind"] in("BinaryOperator","CXXOperatorCallExpr"):
            q=kids(c);o=c.get("opcode") or s.opname(c);q=q if c["kind"]=="BinaryOperator" else q[1:]
            i=strip(q[0])
            if i["kind"]=="CXXOperatorCallExpr" and s.opname(i)=="<=>": a,b=kids(i)[1:];return s.two(o,a,b,n)
            if len(q)>1:
                i=strip(q[1])
                if i["kind"]=="CXXOperatorCallExpr" and s.opname(i)=="<=>": a,b=kids(i)[1:];return s.two({"<":">",">":"<","<=":">=",">=":"<="}[o],b,a,n) if False else s.two(o,a,b,n)
        return s.ex(c)
    def two(s,o,a,b,n):
        x,z=s.val(s.ex(a)),s.val(s.ex(b))
        if x.y.k in("heap",) and x.y.rec: return s.bad("order of "+str(x.y))
        return s.cmp(o,x,z)
    def x_ParenExpr(s,n):
        x=s.ex(kids(n)[0]);return x
    def conv(s,x,y):
        """x as the type y where C++ converts by itself."""
        a,b=x.y.k,y.k
        if a=="iter" and b=="bool": return X(f"len({x.y.name})>{x.t if x.t!='0' else 0}",BOOL,CMP)
        if a=="ctx" and b=="bool": return X("true",BOOL,ATOM,False,"false")
        if a=="iter" and b in("pbox","list"): return X(x.y.name if x.t=="0" else f"{x.y.name}[{x.t}..]",y)
        if b=="str" and x.t=="none": return X('""',STR)
        if a==b=="list" and y.item and x.t.startswith("[") and x.y.item!=y.item and not y.a.k=="list": k=s.uniq("items");s.pre.append(f"let {k}: {s.fl(y)} = {re.sub(chr(92)+'['+chr(92)+'.'+chr(92)+'.'+chr(92)+']$','',x.t)}");return X(k,y)
        if a==b or b in("void","bad") or a=="bad": return x
        if a=="row" and b in("val",): return s.val(x)
        if b in("int","long","u64") and a in("int","long","u64"):
            if x.lit: return X(x.t,y,x.p,True)
            if b=="long" and a=="int": return X(x.t,y,x.p)
            return X(f"{b}({x.t})",y)
        if b=="bool" and a in("int","long","u64"): return C(x.at(ADD),"!=","0")
        if b=="bool" and a=="num": return C(x.at(ADD),"!=",s.zero(NUM))
        if b=="bool" and a=="str": return C(x.at(ADD),"!=",'""')
        if b=="bool" and a=="pbox": return X(f"len({x.t})>0",BOOL,CMP,False,f"len({x.t})==0")
        if b=="pbox" and x.t=="none": return X("[]",y)
        if b=="bool" and a=="fn": return C(x.at(ADD),"!=","none") if x.y.null else X("true",BOOL)
        if b=="bool" and a in("ptr","opt"): return C(x.at(ADD),"!=","none")
        if b=="bool" and a=="row": return C(x.at(ADD),">=","0")
        if a=="bool" and b in("int","long","u64"): return X(f"{x.at(OR)} ? 1 : 0",y,TERN)
        if a=="enum" and b in("int","long","u64"): return X(f"{s.ordinal(x.y)}({x.t})",INT if b!="u64" else y) if b!="u64" else X(f"u64({s.ordinal(x.y)}({x.t}))",y)
        if b=="num" and a in("int","long"): return X(f"{s.rt('num.of')}({x.t})",NUM)
        if b in("f32","f64"):
            if x.lit: t=x.t;return X(t if "." in t else t+".0",y,x.p,True)
            return X(f"{b}({x.t})",y)
        if a in("f32","f64") and b in("int","long"): return X(f"{b}({x.t})",y)
        if b=="opt" and a==y.a.k or b=="ptr" : return X(x.t,y,x.p) if a==y.a.k else x
        return x
    def ordinal(s,y):
        n=s.tyname(y);m,_,c=n.rpartition(".");s.used_types.setdefault(y.rec["q"],(m or s.mod,c,y.rec,"enum"));return (m+"." if m else "")+"ordinal_"+snake(c)
    def x_ImplicitCastExpr(s,n):
        c=kids(n)[0];k=n.get("castKind")
        if k=="NullToPointer": 
            y=s.ty(n);return X("-1" if y.k=="row" else "[]" if y.k=="pbox" else "0" if y.k=="int" else "none",y)
        x=s.ex(c)
        if n["type"][0].replace("const ","").strip()=="void *" and x.y.k!="int": x=s.conv(x,BOOL);return X("1" if x.t=="true" else f"{x.at(OR)} ? 1 : 0",INT,TERN)
        if k in("IntegralCast","IntegralToBoolean","PointerToBoolean","IntegralToFloating","FloatingCast","FloatingToIntegral","FloatingToBoolean"):
            y=s.ty(n)
            if k=="IntegralCast" and y.k=="int" and x.y.k in("u64","long") :
                w=n["type"][1] or n["type"][0]
                if "unsigned long" in w: return x     # an index of C++: stays what it is
            if k=="IntegralCast" and y.k in("int","long") and x.y.k in("int","long","u64") and x.y.k==y.k: return x
            return s.conv(x,y)
        if k=="LValueToRValue" and x.y.k=="row" and not (n["type"][0].endswith("*")): return s.val(x)
        if k=="ConstructorConversion" or k=="UserDefinedConversion": return x
        return x
    def cast(s,n):
        c=kids(n)[-1];y=s.ty(n);k=n.get("castKind")
        if y.k=="void": return s.ex(c)
        x=s.ex(c)
        if k in("NoOp","ConstructorConversion","UserDefinedConversion","BaseToDerived","DerivedToBase","UncheckedDerivedToBase") and not(y.k=="enum" or x.y.k=="enum"):
            if y.k in("int","long","u64") and x.y.k in("int","long","u64") and x.y.k!=y.k: return s.narrow(x,y,n)
            return x if k!="NoOp" else s.conv(x,y)
        if y.k=="enum":
            if x.y.k=="enum": return x
            n2=s.tyname(y);m,_,c2=n2.rpartition(".");return X(f"{m+'.' if m else ''}{snake(c2)}_of({s.conv(x,INT).t})",y)
        if k=="IntegralCast" or y.k in("int","long","u64"): return s.narrow(s.conv(x,INT) if x.y.k in("enum","bool") else x,y,n)
        return s.conv(x,y)
    W={"char":255,"unsigned char":255,"uint8_t":255,"unsigned short":65535,"uint16_t":65535,"unsigned int":4294967295,"uint32_t":4294967295}
    def narrow(s,x,y,n):
        w=re.sub(r"^const ","",n["type"][1] or n["type"][0]);c=kids(n)[-1];cw=re.sub(r"^const ","",(strip(c).get("type") or ("","") )[1] or (strip(c).get("type") or ("",))[0])
        if x.lit or x.y.k in("f32","f64","num","bad"): return s.conv(x,y)
        if w in s.W and s.size(cw)>s.size(w) and not s.small(strip(c),s.W[w]): return X(f"{x.at(MUL) if x.p!=BIT else '('+x.t+')'}&{s.W[w]}",y if x.y.k!="u64" else U64,BIT) if x.y.k!="u64" else X(f"{'int' if y.k=='int' else 'long'}({x.at(MUL)}&{s.W[w]})",y)
        if w in("signed char","int8_t","short","int16_t") and s.size(cw)>s.size(w) and False: pass
        return s.conv(x,y)
    def size(s,w): return {"bool":1,"char":1,"signed char":1,"unsigned char":1,"uint8_t":1,"int8_t":1,"short":2,"unsigned short":2,"uint16_t":2,"int16_t":2,"int":4,"unsigned int":4,"uint32_t":4,"int32_t":4}.get(w,8)
    def small(s,n,m):
        """Nothing goes lost in m, as far as one can see: indices, sizes, sums of flags."""
        if n["kind"]=="IntegerLiteral": return int(n["value"])<=m
        return n["kind"] in("CXXMemberCallExpr","DeclRefExpr","MemberExpr","CallExpr","ArraySubscriptExpr") or n["kind"]=="ConditionalOperator" or n["kind"]=="BinaryOperator" and n["opcode"] in("+","|","/","%","&") and all(s.small(strip(c),m) for c in kids(n)) or n["kind"]=="CXXOperatorCallExpr"
    x_CXXStaticCastExpr=x_CXXFunctionalCastExpr=x_CStyleCastExpr=x_CXXConstCastExpr=cast
    def x_IntegerLiteral(s,n):
        t=s.t.src(n);y=s.ty(n)
        if t.startswith(("0x","0X")): return X(re.sub(r"[uUlL']+","",t),y,ATOM,True)
        return X(n["value"],y,ATOM,True)
    def x_UserDefinedLiteral(s,n):
        t=s.t.src(n);m=re.match(r"(\d+)_fx",t)
        if not m:
            q=[x for x in walk(n) if x.get("kind")=="IntegerLiteral"]
            if s.ty(n).k=="num" and q: return X(f"{s.rt('num.of')}({q[0]['value']})",NUM)
        return X(f"{s.rt('num.of')}({m[1]})",NUM) if m else s.bad("literal "+t)
    def x_FloatingLiteral(s,n):
        t=s.t.src(n).rstrip("fFlL") or n["value"]
        if t.endswith("."): t+="0"
        if t.startswith("."): t="0"+t
        return X(t if re.search(r"[.eE]",t) else t+".0",s.ty(n),ATOM,True)
    def x_CharacterLiteral(s,n):
        v=n["value"];return X("'"+chr(v)+"'" if 32<=v<127 and v not in(39,92) else str(v),INT,ATOM,True)
    def x_CXXBoolLiteralExpr(s,n): return X("true" if n["value"] else "false",BOOL)
    def x_StringLiteral(s,n): return X(n["value"],STR,ATOM,True)
    def x_CXXNullPtrLiteralExpr(s,n): return X("none",Ty("ptr",a=VOID))
    def x_GNUNullExpr(s,n): return X("none",Ty("ptr",a=VOID))
    def x_CXXScalarValueInitExpr(s,n): y=s.ty(n);return X(s.zero(y),y)
    def x_SubstNonTypeTemplateParmExpr(s,n): return s.ex(kids(n)[-1])
    def x_RequiresExpr(s,n):
        m=re.search(r"(\w+)\.(\w+)",s.t.src(n));p=m and next((p for p in s.params(s.fdecl) if p.get("name")==m[1]),None)
        if not p: return s.bad("RequiresExpr")
        y=s.T.of(p["type"]);return X("true" if y.rec and any(c.get("name")==m[2] for c in kids(y.rec)) else "false",BOOL)
    def x_UnaryExprOrTypeTraitExpr(s,n):
        t=n.get("argType") or n.get("type");w=(t[1] or t[0]) if isinstance(t,(tuple,list)) else str(t);w=re.sub(r"^const ","",w)
        return X(str(8 if "Fixed" in w or "Entity" in w else s.size(w)),INT,ATOM,True)
    x_ImplicitValueInitExpr=x_CXXScalarValueInitExpr
    def x_CXXThisExpr(s,n):
        if "self" in s.subst: return s.subst["self"]
        return X("me",s.self_ty) if s.self_ty and s.self_ty.k!="ctx" else X("g",CTX)
    def x_DeclRefExpr(s,n):
        i,k,name,ty=n["ref"]
        if k=="EnumConstantDecl":
            d=s.t.decl.get(i);e=d and d.get("enum")
            if not e: return s.bad("enum constant "+str(name))
            if e.get("scopedEnumTag"): y=Ty("enum",e,name=e["name"]);return X(s.tyname(y)+"."+name,y)
            return s.enum_const(e,d)
        if name=="nullopt": return X("none",Ty("opt",a=VOID))
        if i in s.subst: return s.subst[i]
        if i in s.lams: return X(s.lam_value(i),Ty("fn",name="lambda"))
        if k in("FunctionDecl","CXXMethodDecl"):
            d=s.t.decl.get(i)
            return X(s.call_name(d),Ty("fn",name=ty[1] or ty[0])) if d else s.bad("function "+str(name))
        d=s.t.decl.get(i)
        if k=="VarDecl" and i not in s.local:
            if name in s.cfg["globals"]: q=s.cfg["globals"][name];s.core[q[0]]=q[1];s.glob_used=True;return X("g.core."+q[0],q[1])
            if name in s.cfg["consts"] and not(d and "Fixed.h" in s.t.file(d)): r=s.cfg["consts"][name];return X(s.rt(r[0]),r[1])
            return s.glob(d) if d else s.bad("name "+str(name))
        y=s.vty.get(i) or s.T.of(ty)
        t=s.nm(i,name)
        if i in s.boxed: return X(t+"[0]",y)
        return X(t,y)
    def enum_const(s,e,d):
        q=d["id"]
        if q not in s.consts:
            m=s.module(e);n=snake(re.sub(r"^k([A-Z])",r"\1",d["name"])).upper().rstrip("_")
            while n in s.names_in[m]: n+="_"
            v=0
            for c in kids(e):
                if c["kind"]!="EnumConstantDecl": continue
                q2=[x for x in walk(c) if x.get("kind")=="ConstantExpr" and "value" in x]
                if q2: v=int(q2[0]["value"])
                elif kids(c) and strip(kids(c)[0])["kind"]=="IntegerLiteral": v=int(strip(kids(c)[0])["value"])
                if c["id"]==q: break
                v+=1
            s.names_in[m].add(n);s.consts[q]=(m,n,str(v),LONG if v>=1<<31 else INT)
        m,n,v,y=s.consts[q]
        return X(n if m==s.mod else (s.uses[s.mod].add(m) or f"{m}.{n}"),y)
    def glob(s,d):
        i=d["id"]
        if i not in s.consts:
            m=s.module(d);y=s.T.of(d["type"]);n=snake(re.sub(r"^k([A-Z])",r"\1",d["name"])).upper().rstrip("_")
            while n in s.names_in[m]: n+="_"
            s.names_in[m].add(n);s.consts[i]=(m,n,None,y)
            save=s.mod;s.mod=m;c=[x for x in kids(d) if "Attr" not in x["kind"]]
            x=s.conv(s.ex(c[-1]),y) if c else X(s.zero(y),y)
            s.mod=save
            simple=y.k in("int","long","bool","str","u64") and not re.search(r"[a-z_]+\(",x.t) and "?" not in x.t
            if not simple:
                b=l=n.lower().rstrip("_");q=2
                while l in s.names_in[m] or l in KEY: l=f"{b}{q}";q+=1
                s.names_in[m].add(l)
            s.consts.pop(i);s.consts[i]=(m,n if simple else l,x.t,y,simple)
        r=s.consts[i];m,n,y=r[0],r[1],r[3]
        t=n if m==s.mod else (s.uses[s.mod].add(m) or f"{m}.{n}")
        return X(t if len(r)<5 or r[4] else t+"()",y)
    def nm(s,i,name=None):
        if i not in s.names: s.names[i]=s.uniq(name or s.t.decl[i].get("name") or "x",i)
        return s.names[i]
    def uniq(s,name,i=None):
        n=snake(name)
        if n in s.avoid or n in s.mods: n=n.rstrip("_")+"_"
        b=n;c=2
        while n in s.scope and (i is None or s.scope[n]!=i) or n in s.names_in[s.mod]: n=f"{b.rstrip('_')}{c}";c+=1
        s.scope[n]=i;return n
    # fields
    def field(s,x,name):
        """The field of a struct of ours."""
        y=x.y
        if y.k=="ptr": x=X(f"{s.rt('pairs.the')}({x.t})",y.a);y=y.a
        if y.k=="iter": x=X(f"{y.name}[{x.t}]",y.a.a);y=x.y
        if y.k=="row": x=s.val(x)
        s.path_ty[x.at(ATOM)]=y
        return X(f"{x.at(ATOM)}.{name}",None)
    def x_MemberExpr(s,n):
        c=kids(n);name=n.get("name","").lstrip("->.");d=s.t.decl.get(n.get("referencedMemberDecl"))
        if not c: return s.bad("member "+name)
        x=s.ex(c[0]);y=x.y
        if d is not None and d["kind"]=="VarDecl": return s.glob(d)
        if d is not None and d["kind"]=="EnumConstantDecl": return s.enum_const(d["enum"],d)
        if y.k=="ptr" and y.a.k in("pair",): x=s.field(x,"");x.t=x.t[:-1];y=y.a
        if y.k=="mapit":
            if y.a.k=="map" and name=="second": return X(f"{y.name}[{x.t}]",y.a.b)
            z=y.a.a;return X(f"{s.rt('pools.unpacked')}({x.t})",z) if z.k=="val" else X(x.t,z)
        if y.k=="pair" and name in("first","second"): return X(f"{x.at(ATOM)}.{'a' if name=='first' else 'b'}",y.a if name=="first" else y.b)
        if y.k=="ctx":
            own=d and s.t.parent.get(d["id"]);q=s.T.norm(own.get("q") or own.get("name","")) if own else ""
            r=s.cfg["ctx_fields"].get(name)
            if r: return X(r,s.ty(n))
            y=s.fty(d,n);s.core[snake(name)]=y;return X("g.core."+snake(name),y)
        r=s.field(x,snake(name));r.y=s.fty(d,n);return X("g",CTX) if r.y.k=="ctx" else r
    def fty(s,d,n):
        y=s.T.of(d["type"]) if d and d["kind"]=="FieldDecl" else s.ty(n)
        return y
    def x_ArraySubscriptExpr(s,n):
        a,b=kids(n)[:2];return s.at(s.ex(a),s.ex(b))
    inserts=False
    def inserting(s,e):
        """The place e, made when it is one of a map: an operator[] of C++ does that."""
        q=strip(e);s.inserts=q["kind"]=="CXXOperatorCallExpr" and s.opname(q)=="[]" and s.T.of(kids(q)[1]["type"]).k=="map"
        try: return s.ex(e)
        finally: s.inserts=False
    def idx(s,b):
        while b.y.k=="int" and re.fullmatch(r"int\([^()]*\)",b.t) and False: pass
        if b.y.k=="enum": return f"{s.ordinal(b.y)}({b.t})"
        if b.y.k=="bool": return b.t+" ? 1 : 0"
        return b.t
    def at(s,a,b):
        y=a.y;s.path_ty[a.at(ATOM)]=y.a if y.k=="ptr" else y
        if y.k=="ptr": a=X(f"{s.rt('pairs.the')}({a.t})",y.a);y=y.a
        if y.k in("list","pbox"): return X(f"{a.at(ATOM)}[{s.idx(b)}]",y.a)
        if y.k=="iter": return X(f"{y.name}[{s.idx(b) if a.t=='0' else a.at(ADD) if s.idx(b)=='0' else a.at(ADD)+'+'+s.idx(b)}]",y.a.a)
        if y.k=="players": return s.player(s.idx(b))
        if y.k=="str": return X(f"int({a.at(ATOM)}[{s.idx(b)}])",INT)
        if y.k=="map":
            k=s.keyx(b,y.a);m=a.at(ATOM)
            if s.inserts:
                if "(" in k or "[" in k: q=s.uniq("key");s.pre.append(f"let {q} = {k}");k=q
                s.pre.append(f"if !has({m}, {k}) {{ {m}[{k}] = {s.zero(y.b)} }}")
            return X(f"{m}[{k}]",y.b)
        return s.bad("index of "+str(y))
    def player(s,i):
        y=s.T.of(("nemi::PlayerInfo",None));p=s.pool(y);return X(f"{s.rt('pools.get')}({p}, {s.seats()}[{i}])",y)
    def seats(s):
        y=s.T.of(("nemi::PlayerRoster",None));s.restype["PlayerRoster"]=y;return f"{s.rt('pairs.the')}(g.{s.resname('PlayerRoster')}).by_slot"
    def keyx(s,b,y): return f"{s.rt('texts.key')}({b.t})" if y.k=="list" else f"{s.rt('pools.packed')}({b.t})" if y.k=="val" else f"long({s.ordinal(y)}({b.t}))" if y.k=="enum" else s.conv(b,y).t
    def x_UnaryOperator(s,n):
        o=n["opcode"];c=kids(n)[0]
        if o in("++","--"): return s.step_ex(n,c,o)
        if o=="&" and strip(c)["kind"]=="DeclRefExpr" and strip(c)["ref"][1]=="FieldDecl": return X(f"it => it.{snake(strip(c)['ref'][2])}",s.ty(n),TERN)
        x=s.ex(c)
        if o=="*" and x.y.k=="iter" and x.y.a.k in("list","pbox"): return X(f"{x.y.name}[{x.t}]",x.y.a.a)
        if o=="*" and x.y.k=="pbox": return X(f"{x.at(ATOM)}[0]",x.y.a)
        if o=="*":
            if x.y.k=="ptr": return x if x.y.a.k in("fn",) else X(f"{s.rt('pairs.the')}({x.t})",x.y.a)
            return x
        if o=="&":
            if x.y.k=="heap": return X(x.t,Ty("ptr",x.y.rec,a=x.y,name=x.y.name),x.p)
            if x.y.k in("row","ctx","fn","ptr"): return x
            if x.y.k in("list","map","set"): return X(x.t,Ty("ptr",a=x.y),x.p)
            if x.y.k=="val":
                m=re.fullmatch(r"g\.(\w+)\.data\[(.*)\]",x.t)
                if m: return X(m[2],Ty("row",x.y.rec,name=x.y.name))
            if x.y.k in VALK|{"opt"}:
                q=strip(c)
                if q["kind"] in("ArraySubscriptExpr","CXXOperatorCallExpr") :
                    m=re.fullmatch(r"(.*)\[([^\[\]]*)\]",x.t)
                    if m and m[2]=="0": return X(m[1],Ty("pbox",a=x.y))
                    if m and "const" in (n.get("type") or ("",))[0]: return X(f"{m[1]}[{m[2]}..]",Ty("pbox",a=x.y))
                    return s.bad("address in a list")
                return X(s.boxarg(c),Ty("pbox",a=x.y))
            return s.bad("address of "+str(x.y))
        if o=="!":
            x=s.conv(x,BOOL)
            if x.neg: return X(x.neg,BOOL,CMP,False,x.t)
            return X("!"+x.at(UN),BOOL,UN)
        if o=="+": return x
        if o=="-":
            if x.y.k=="bool": x=s.conv(x,INT)
            return X("-"+x.at(UN),x.y,UN,x.lit)
        if o=="~":
            w=n["type"][1] or n["type"][0]
            if w in("unsigned int",): return X(f"{x.at(MUL)}^4294967295",x.y,BIT)
            return X("~"+x.at(UN),x.y,UN)
        if o=="__extension__": return x
        return s.bad("unary "+o)
    def unify(s,a,b):
        if a.y.k in("int","long","u64","enum","bool","f32","f64") and b.y.k in("int","long","u64","enum","bool","f32","f64"):
            if a.y.k=="enum" and b.y.k=="enum" and a.y.name==b.y.name or a.y.k=="bool" and b.y.k=="bool": return a,b
            for k,y in (("f64",F64),("f32",F32),("u64",U64)):
                if k in(a.y.k,b.y.k): return s.conv(a,y),s.conv(b,y)
            y=LONG if "long" in(a.y.k,b.y.k) else INT
            if a.y.k in("enum","bool"): a=s.conv(a,INT)
            if b.y.k in("enum","bool"): b=s.conv(b,INT)
            return a,b
        return a,b
    def x_BinaryOperator(s,n):
        c=kids(n);o=n["opcode"]
        if o in ASSIGN:
            s.pre+=s.capture(lambda:s.assign(o,c[0],c[1],n));return s.val(s.ex(c[0]))
        if o==",": s.pre+=s.capture(lambda:s.expr_st(c[0]));return s.ex(c[1])
        if o in(".*","->*"): f=s.ex(c[1]);x=s.ex(c[0]);m=re.match(r"(.*?) \((.*)\)",f.y.name or "");return X(f"{f.t}({x.t})",s.T.of((m[1],None)) if m else s.ty(n))
        if o in("&&","||"):
            a=s.conv(s.ex(c[0]),BOOL);b,p,q=s.aside(lambda:s.conv(s.ex(c[1]),BOOL))
            if not p and not q: return s.bin(o,a,b,n)
            k=s.uniq("so");s.pre+=[f"var {k} = {a.t}",f"if {k if o=='&&' else '!'+k} {{"]+["\t"+z for z in p]+[f"\t{k} = {b.t}"]+["\t"+z for z in q]+["}"];return X(k,BOOL)
        a,b=s.ex(c[0]),s.ex(c[1]);return s.bin(o,a,b,n)
    x_CompoundAssignOperator=x_BinaryOperator
    def aside(s,f):
        a,b=s.pre,s.post;s.pre,s.post=[],[]
        x=f();p,q=s.pre,s.post;s.pre,s.post=a,b;return x,p,q
    def capture(s,f):
        l,i=s.lines,s.ind;a,b=s.pre,s.post;s.lines=[];s.ind=0;s.pre=[];s.post=[]
        f();s.flush_pre();s.flush_post();r=s.lines;s.lines,s.ind,s.pre,s.post=l,i,a,b;return r
    def step_ex(s,n,c,o):
        x=s.val(s.ex(c))
        if n.get("isPostfix") or n["kind"]=="CXXOperatorCallExpr" and len(kids(n))>2:
            k=s.uniq("was");s.pre+=[f"let {k} = {x.t}",f"{x.t} {o[0]}= 1"];return X(k,x.y)
        s.pre.append(f"{x.t} {o[0]}= 1");return x
    def bin(s,o,a,b,n):
        w=(n["type"][1] or n["type"][0]) if n and n.get("type") else ""
        if o in("&&","||"):
            p=AND if o=="&&" else OR;a,b=s.conv(a,BOOL),s.conv(b,BOOL);return X(f"{a.at(p)}{o}{b.at(p+1 if b.p==p else p)}",BOOL,p)
        if o in("==","!=","<",">","<=",">="): return s.cmp(o,a,b)
        if o=="-" and b.y.k=="iter" and a.y.k in("ptr","heap"): return X(f"{s.rt('pairs.place_where')}({b.y.name}, it => {s.one(b.y.a.a)}(it, {a.t}))",INT)
        a,b=s.unify(a,b);y=a.y
        if a.y.k=="int" and b.y.k=="long" or a.lit and b.y.k!="bad": y=b.y
        lit=a.lit and b.lit
        if o in("&","|","^","<<",">>"):
            if o in("<<",">>") : y=a.y
            if o in("<<",) and y.k=="int" and "long" in w and not lit: y=LONG;a=X(f"long({a.t})",LONG)
            r=X(f"{a.at(MUL) if a.p!=BIT or o not in '&|' or o not in a.t else a.t}{o}{b.at(MUL)}",y,BIT,lit)
            if o=="<<" and w=="unsigned int" and not lit: return X(f"{r.t}&4294967295",y,BIT)
            return r
        p=ADD if o in "+-" else MUL
        r=X(f"{a.at(p)}{o}{b.at(p+1 if o in '-/%*' or b.t.startswith('-') else p)}",y,p,lit)
        if w=="unsigned int" and o in("*","-") and not lit: return X(f"{r.t}&4294967295",y,BIT)
        return r
    def cmp(s,o,a,b):
        for x,z in((a,b),(b,a)):
            if z.t=="none" and x.y.k=="str": return C(x.at(ADD),o,'""')
            if x.y.k=="pbox" and z.t in("none","[]"): return X(f"len({x.t}){'==' if o=='==' else '>'}0",BOOL,CMP,False,f"len({x.t}){'>' if o=='==' else '=='}0")
            if z.t=="none" and x.y.k=="row": return C(x.at(ADD),'<' if o=='==' else '>=',"0")
            if z.t=="none" and x.y.k in("heap","list","ctx"): return X("false" if o=="==" else "true",BOOL)
            if z.t=="none": return C(x.at(ADD),o,"none")
        if a.y.k=="row" and b.y.k!="row" or a.y.k=="val": a,b=s.val(a),s.val(b)
        if a.y.k=="enum" and b.y.k=="enum" and o in("<",">","<=",">="): a,b=s.conv(a,INT),s.conv(b,INT)
        a,b=s.unify(a,b)
        if a.y.k=="pair" and o in("<",">","<=",">="):
            if o in(">","<="): a,b=b,a
            r=s.before(a.y)+f"({a.t}, {b.t})";return X(r if o in"<>" else "!"+r,BOOL,ATOM if o in"<>" else UN)
        if a.y.k in("heap","pair","list","set","map") and o in("==","!="):
            return X(("!" if o=="!=" else "")+s.samer(a.y)+f"({a.t}, {b.t})",BOOL,UN if o=="!=" else ATOM)
        if a.y.k=="ptr" and o in("==","!="): return X(("!" if o=="!=" else "")+s.one(a.y.a if a.y.a.rec else b.y.a)+f"({a.t}, {b.t})",BOOL,UN if o=="!=" else ATOM)
        return C(a.at(ADD),o,b.at(ADD))
    def one(s,y):
        n="one_"+re.sub(r"\W+","_",s.short(y)).strip("_").lower();s.ones[n]=y;s.uses[s.mod].add("clones");return ("" if s.mod=="clones" else "clones.")+n
    def before(s,y):
        n="before_"+re.sub(r"\W+","_",s.short(y)).strip("_").lower();s.orders[n]=y;s.uses[s.mod].add("clones");return ("" if s.mod=="clones" else "clones.")+n
    def samer(s,y):
        n="same_"+re.sub(r"\W+","_",s.short(y)).strip("_").lower();s.sames[n]=y;s.uses[s.mod].add("clones");return ("" if s.mod=="clones" else "clones.")+n
    def x_SizeOfPackExpr(s,n):
        if not hasattr(s,"packs"):
            s.packs={}
            for d in s.t.decl.values():
                if d["kind"]!="ClassTemplateSpecializationDecl" or d.get("name")!="PoolList": continue
                l=len(list(s.T.targs(d)))
                for x in walk(d):
                    if x.get("kind")=="SizeOfPackExpr": s.packs[id(x)]=l
        l=s.packs.get(id(n));return X(str(l),INT) if l else s.bad("SizeOfPackExpr")
    def x_ConditionalOperator(s,n):
        c=s.conv(s.ex(kids(n)[0]),BOOL);y=s.ty(n);a,p,q=s.aside(lambda:s.ex(kids(n)[1]));b,p2,q2=s.aside(lambda:s.ex(kids(n)[2]))
        if p or q or p2 or q2:
            if y.k=="bad": y=a.y if a.y.k!="bad" else b.y
            k=s.uniq("one_of");a=s.conv(s.val(a) if y.k!="row" else a,y);b=s.conv(s.val(b) if y.k!="row" else b,y)
            s.pre+=[f"var {k}: {s.fl(y)} = {s.zero(y)}",f"if {c.t} {{"]+["\t"+z for z in p]+[f"\t{k} = {a.t}"]+["\t"+z for z in q]+["} else {"]+["\t"+z for z in p2]+[f"\t{k} = {b.t}"]+["\t"+z for z in q2]+["}"];return X(k,y)
        if y.k in("val","num") or a.y.k=="row" and y.k!="row": a,b=s.val(a),s.val(b)
        if y.k in("ptr","row","opt") : 
            a,b=(X("-1",y) if q.t=="none" and y.k=="row" else q for q in(a,b))
        else: a,b=s.unify(a,b)
        if "mapit" in(a.y.k,b.y.k):
            end='"\\0"' if (a.y if a.t!="$end" else b.y).a.a.k=="str" else "-9223372036854775807"
            a,b=(X(end,q.y) if q.t=="$end" else q for q in(a,b));return X(f"{c.at(OR)} ? {a.at(OR)} : {b.at(OR)}",Ty("mapit",a=a.y.a,name=a.y.name),TERN)
        if "str" in(a.y.k,b.y.k): a,b=s.conv(a,STR),s.conv(b,STR)
        if {a.y.k,b.y.k}=={"int","long"}: a,b=(X(f"long({q.t})",LONG) if q.y.k=="int" else q for q in(a,b))
        a,b=(X(f"{q.y.k}({q.t})",q.y) if q.lit and q.y.k in("long","u64") else q for q in(a,b))
        z=b.y if a.t in("none","-1") or a.y.k=="int" and b.y.k=="long" or a.lit else a.y
        return X(f"{c.at(OR)} ? {a.at(OR)} : {b.at(OR)}",z if z.k!="bad" else y,TERN)
    # ---- construction
    def inits(s,n):
        n=strip(n)
        while n["kind"] in("CXXStdInitializerListExpr","CXXFunctionalCastExpr") or n["kind"]=="CXXConstructExpr" and len(kids(n))==1: n=strip(kids(n)[0])
        return n
    def x_InitListExpr(s,n):
        y=s.ty(n);c=kids(n)
        if y.k=="list":
            if not c: return X(s.zero(y),y)
            q=[s.own(e,y.a) for e in c if e["kind"] not in("ArrayInitLoopExpr",)]
            if y.name and len(c)==1 and s.ty(c[0]).k=="list" and y.a.k!="list": z=s.ex(c[0]);return X(z.t if z.t[:1]=="[" or z.t.startswith("array(") else s.zero(y),y)
            if y.name and len(q)<y.name: q+=[s.zero(y.a)]*(y.name-len(q))
            return X("["+", ".join(q)+"]",y)
        if y.k in VALK-{"val"} : return s.conv(s.ex(c[0]),y) if c else X(s.zero(y),y)
        if y.k in("heap","val"): return s.make(y,c)
        if y.k=="pair": return s.pair(y,c)
        if len(c)==1: return s.ex(c[0])
        return s.bad("list for "+str(y))
    def pair(s,y,c):
        return X(f"{s.rt('pairs.Pair')} {{ a: {s.own(c[0],y.a)}, b: {s.own(c[1],y.b)} }}",y)
    def own(s,e,y):
        """What an initialiser puts into a place of type y: a copy unless it is new or moved."""
        x=s.ex(e);x=s.val(x) if y.k not in("row",) else x
        if y.k=="row" and x.t=="none": return "-1"
        return s.conv(x,y).t
    def make(s,y,c):
        """An aggregate with these values in the order of its fields; the rest as usual."""
        if any(strip(e)["kind"]=="CXXDefaultInitExpr" for e in c) and "." in (y.name or ""): return X(s.zero(y),y)
        if y.name=="vec.V3" and len(c)==3: return X(f"{s.rt('vec.V3')} {{ x: {s.ex(c[0]).t}, y: {s.ex(c[1]).t}, z: {s.ex(c[2]).t} }}",y)
        if y.name=="vec.V2" and len(c)==2: return X(f"{s.rt('vec.V2')} {{ x: {s.ex(c[0]).t}, y: {s.ex(c[1]).t} }}",y)
        if y.name=="pools.Entity" and len(c)==2: return X(f"{s.rt('pools.Entity')} {{ index: {s.ex(c[0]).t}, gen: {s.ex(c[1]).t} }}",y)
        fs=s.T.fields(y.rec) if y.rec else [];used=[(f,e) for f,e in zip(fs,c) if s.said(s.T.of(f["type"]))];fs=[f for f in fs if s.said(s.T.of(f["type"]))]
        real=[(f,e) for f,e in used if strip(e)["kind"] not in("CXXDefaultInitExpr","ImplicitValueInitExpr")]
        if not real: return X(s.zero(y),y)
        if len(real)==len(fs):
            t=s.tyname(y).split("[")[0]
            return X(f"{t} {{ "+", ".join(f"{snake(f['name'])}: {s.own(e,s.T.of(f['type']))}" for f,e in real)+" }",y)
        n=s.maker(y,[f["name"] for f,_ in real]);return X(f"{n}({', '.join(s.own(e,s.T.of(f['type'])) for f,e in real)})",y)
    def maker(s,y,names):
        q=y.rec["q"];n=s.tyname(y).split("[")[0];m,_,c=n.rpartition(".");s.fresh.add(q)
        k=(q,tuple(names))
        if k not in s.makers:
            home=m or s.mod;b=snake(c).rstrip("_")+"_with";w=b;i=2
            if home in s.cfg["foreign"]: home="makers"
            while w in s.names_in[home]: w=f"{b}{i}";i+=1
            s.names_in[home].add(w);s.makers[k]=(home,w,y)
        home,w,_=s.makers[k]
        return w if home==s.mod else (s.uses[s.mod].add(home) or f"{home}.{w}")
    def x_CXXConstructExpr(s,n):
        y=s.ty(n);c=[e for e in kids(n) if e["kind"]!="CXXDefaultArgExpr"]
        if y.k=="ctx": return X("g",CTX)
        if not c: return X(s.zero(y),y)
        if len(c)==1:
            x=s.ex(c[0])
            if x.y.k in("iter","mapit"): return x
            if x.t=="none" and y.k in("bad","opt"): return X("none",Ty("opt",a=VOID))
            if y.k=="list" and x.y.k==y.a.k and x.y.k in("val","num","enum","str"): return X(f"[{x.t}]",y)
            ct=(n.get("ctorType") or ("",))[0] or ""
            if y.k=="list" and x.y.k in("int","long"): z=s.zero(y.a);return X(f"array({x.t}, {z})",y) if y.a.k in VALK else s.many(x.t,z,y)
            if x.y.rec and y.rec and x.y.k==y.k=="heap" and x.y.rec.get("q")!=y.rec.get("q"):
                d=s.ctor(n)
                if d: return d
            if x.y.k==y.k or y.k in("heap","list","map","set","pair"):
                l=strip(c[0]);moved="&&" in ct or l["kind"] in("CXXTemporaryObjectExpr","CXXMemberCallExpr","CallExpr","InitListExpr","CXXFunctionalCastExpr","CXXOperatorCallExpr") and "&&" in ct
                if x.y.k=="row" and y.k=="val": return s.val(x)
                if y.k=="list" and x.y.k=="list" and re.match(r"(const )?(std::)?span<",(n["type"][1] or n["type"][0])): return x
                if y.k in("heap","list","map","set","pair") and x.y.k==y.k: return x if moved or s.is_new(c[0]) else s.copy(x)
                if x.y.k==y.k and not(x.y.rec and y.rec and x.y.rec.get("q")!=y.rec.get("q")): return x
            if y.k=="str" and x.y.k=="str": return x
            if y.k in("opt","fn","ptr","json"): return x if x.y.k!="ctx" else x
            d=s.ctor(n)
            if d: return d
            return s.conv(x,y) if y.k in VALK else s.bad(f"{y} from {x.y}")
        if y.k=="list" and len(c)>=2:
            w=s.range(c[0],c[1])
            if w: return X(w.t+("" if w.p=="new" else "[..]"),y)
            a=s.ex(c[0])
            if a.y.k in("iter","pbox","list") and s.ex(c[1]).y.k in("int","long"):
                l,i=(a.y.name,a.t) if a.y.k=="iter" else (a.at(ATOM),"0");b=s.ex(c[1]).at(ADD);return X(f"{l}[{i}..{b}]" if i=="0" else f"{l}[{i}..{i}+{b}]",y)
            if a.y.k in("int","long"): v=s.own(c[1],y.a);return X(f"array({a.t}, {v})",y) if y.a.k in VALK else s.many(a.t,s.copy(s.ex(c[1])).t,y)
        if y.k=="str" and len(c)==2:
            a=s.ex(c[0]);b=s.ex(c[1])
            if a.y.k in("int","long"): return X(f"{s.rt('texts.many')}({a.t}, {b.t})",STR)
        if y.k=="pair" and len(c)==2: return s.pair(y,c)
        if y.name in("vec.V3","vec.V2","pools.Entity"): return s.make(y,c)
        return s.ctor(n) or s.bad("constructor of "+str(y))
    def many(s,n,z,y):
        if not re.search(r"\[\]|\{\}|\bnone\b",z): return X(f"{s.rt('pairs.many')}({n}, () => {z})",y)
        k=s.uniq("each_empty");s.pre+=[f"let {k}: {s.fl(y)} = []",f"for _ in 0..{n} {{ push({k}, {z}) }}"];return X(k,y)
    x_CXXTemporaryObjectExpr=x_CXXConstructExpr
    def ctor(s,n):
        y=s.ty(n)
        if y.k not in("heap","val") or not y.rec: return None
        c=kids(n)
        if len(c)==1 and s.T.norm((n.get("ctorType") or ("",))[0].split("(",1)[-1].split(")")[0].replace("&&","&")).split("::")[-1]==y.rec["name"]: return s.ex(c[0])
        l=[d for d in kids(y.rec) if d["kind"]=="CXXConstructorDecl" and not d.get("isImplicit") and len([p for p in kids(d) if p["kind"]=="ParmVarDecl"])==len(c) and (d["type"][0].split("(",1)[1] if "(" in d["type"][0] else "")==(n.get("ctorType",("(",))[0].split("(",1)[1] if "(" in n.get("ctorType",("(",))[0] else "")]
        if len(l)!=1: return None
        return X(f"{s.call_name(l[0])}({', '.join(s.args(c,l[0]))})",y)
    def is_new(s,n):
        n=strip(n);return n["kind"] in("CXXTemporaryObjectExpr","InitListExpr","LambdaExpr","CXXConstructExpr","CXXScalarValueInitExpr","ImplicitValueInitExpr") or n["kind"]=="CXXFunctionalCastExpr" and s.is_new(kids(n)[0]) or n["kind"] in("CallExpr","CXXMemberCallExpr","CXXOperatorCallExpr") and not (n.get("ret_ref") or s.gives_ref(n)) or n["kind"]=="ConditionalOperator" and all(s.is_new(c) for c in kids(n)[1:])
    def gives_ref(s,n):
        f=strip(kids(n)[0]);t=None
        if f["kind"]=="DeclRefExpr" and f["ref"][3]: t=f["ref"][3][0]
        elif f["kind"]=="MemberExpr":
            d=s.t.decl.get(f.get("referencedMemberDecl"));t=d["type"][0] if d else None
            if t is None: return f.get("name","").lstrip("->.") in("at","front","back","value","get")
        if n["kind"]=="CallExpr" and f["kind"]=="DeclRefExpr" and f["ref"][2]=="move": return False
        return bool(t and re.match(r"[^(]*&\s*\(",t) and not re.match(r"[^(]*&&\s*\(",t))
    def x_CXXDefaultInitExpr(s,n): return s.bad("default init")
    def x_LambdaExpr(s,n): return s.lam_inline(n)
    def x_CXXThrowExpr(s,n): return s.bad("throw in an expression")
    def x_CXXTypeidExpr(s,n): return s.bad("typeid")
    # ---- calls
    def std_name(s,n):
        f=strip(kids(n)[0])
        if f["kind"]=="DeclRefExpr" and f["ref"][1] in("FunctionDecl","CXXMethodDecl") and f["ref"][0] not in s.t.decl: return f["ref"][2]
    def params(s,d): return [p for p in kids(d) if p["kind"]=="ParmVarDecl"]
    def pt(s,p): return s.asval.get(p.get("id")) or s.T.of(p["type"])
    def is_archive(s,d): return d is not None and (d.get("name")=="operator()" and s.t.file(d).endswith("engine/core/Archive.h") or d.get("name")=="io" and "Archive" in d["type"][0].split(",")[0])
    def is_box(s,p):
        if p.get("id") in s.asval: return True
        t=p["type"][0].strip();q=(p["type"][1] or t)
        if not q.endswith("&") or q.endswith("&&") or re.match(r"const\b",q) or " const &" in q: return False
        y=s.pt(p);return y.k in VALK-{"row","fn"} or y.k in("opt","ptr")
    def args(s,a,d):
        ps=s.params(d);out=[]
        for i,e in enumerate(a):
            p=ps[i] if i<len(ps) else None
            if e["kind"]=="CXXDefaultArgExpr":
                df=s.defs.get(s.canon(d["id"]));q=None
                for z in (p,):
                    if z and kids(z): q=kids(z)[-1]
                if q is None:
                    f=s.t.decl.get(s.canon(d["id"]));fp=s.params(f) if f else []
                    if i<len(fp) and kids(fp[i]): q=kids(fp[i])[-1]
                if q is None: out.append(s.bad("default argument").t);continue
                e=q
            y=s.pt(p) if p else None
            if y and y.k=="ctx": continue
            if p and s.is_box(p): out.append(s.boxarg(e));continue
            x=s.ex(e)
            if y:
                if y.k=="row":
                    if x.t=="none": x=X("-1",y)
                    elif x.y.k=="val":
                        m=re.fullmatch(r"g\.(\w+)\.data\[(.*)\]",x.t);x=X(m[2],y) if m else s.bad("component without a row")
                else: x=s.conv(s.val(x),y)
                byval=not (p["type"][1] or p["type"][0]).rstrip().endswith(("&","*"))
            if x.y.k!="ctx": out.append(x.t)
        return out
    def boxarg(s,e):
        q=strip(e)
        if q["kind"]=="DeclRefExpr" and q["ref"][0] in s.boxed: return s.nm(q["ref"][0],q["ref"][2])
        x=s.val(s.ex(e))
        if x.y.k=="bad": return x.t
        # a place: in a box and back after the call
        b=s.uniq("at_"+re.sub(r"\W+","_",x.t.split(".")[-1]).strip("_"));s.pre.append(f"let {b} = [{x.t}]");s.post.append(f"{x.t} = {b}[0]");return b
    def ctxarg(s,d):
        """whether the function of ours gets the game"""
        i=s.canon(d["id"])
        if i in s.spec: return s.spec[i]
        s.spec[i]=False
        r=any(s.pt(p).k in("ctx","row") for p in s.params(d))
        par=s.t.parent.get(i) or s.t.parent.get(d["id"])
        if par and par["kind"]=="CXXRecordDecl" and s.T.norm(par.get("q") or par.get("name","")) in CTXN: r=True
        if par and par.get("q") in s.T.comps and s.T.struct_kind(par)=="val": r=True
        if not r and i in s.defs:
            for x in walk(s.defs[i]):
                if x.get("kind") in("DeclRefExpr","MemberExpr","CXXConstructExpr") :
                    if x["kind"]=="MemberExpr" and x.get("referencedMemberDecl") in s.t.decl:
                        f=s.t.decl[x["referencedMemberDecl"]]
                        if f["kind"]=="CXXMethodDecl" and s.ctxarg(f): r=True;break
                    if x["kind"]=="DeclRefExpr" and x["ref"][1] in("FunctionDecl","CXXMethodDecl") and x["ref"][0] in s.t.decl and s.ctxarg(s.t.decl[x["ref"][0]]): r=True;break
                    if x["kind"]=="MemberExpr" and kids(x) and kids(x)[0].get("type"):
                        z=s.T.of(kids(x)[0]["type"])
                        if z.k=="row" or z.k=="val" and (z.rec or {}).get("q") in s.T.comps and strip(kids(x)[0])["kind"]!="DeclRefExpr": r=True;break
                    ty=x.get("type")
                    if ty and s.T.of(ty).k in("row","ctx"): r=True;break
        s.spec[i]=r;return r
    def call(s,d,a,me=None,n=None):
        q=s.qual(d);h=s.cfg["calls"].get(q) or s.cfg["calls"].get(d["name"]) if d["name"] in s.cfg["calls"] or q in s.cfg["calls"] else None
        y=s.T.of((re.sub(r"\s*\(.*","",d["type"][0].split("->")[-1].strip() if "->" in d["type"][0] else d["type"][0].split("(")[0]).strip(),None))
        ry=s.ty(n) if n else y
        if ry.k=="val" and y.k=="row" or ry.k=="bad" and y.k!="bad": ry=y
        if ry.k=="val" and s.T.norm(d["type"][0].split("(")[0]).strip() and d["type"][0].split("(")[0].strip().endswith("&") and s.T.norm(ry.rec.get("q","")) in s.T.comps if ry.rec else False: ry=Ty("row",ry.rec,name=ry.name)
        if h is not None: return h(s,d,a,me,ry) if callable(h) else X(f"{s.rt(h)}({', '.join(([me.t] if me and me.y.k!='ctx' else [])+s.args(a,d))})",ry)
        A=s.args(a,d)
        if d.get("storageClass")=="static" or s.t.decl.get(s.canon(d["id"]),d).get("storageClass")=="static": me=None
        if me is not None: s.owner_of[s.canon(d["id"])]=me.y
        if me is not None and me.y.k!="ctx":
            if me.y.k=="ptr": me=X(f"{s.rt('pairs.the')}({me.t})",me.y.a)
            A=[me.t]+A
        if s.ctxarg(d): A=["g"]+A
        return X(f"{s.call_name(d)}({', '.join(A)})",ry)
    def qual(s,d):
        p=s.t.parent.get(s.canon(d["id"])) or s.t.parent.get(d["id"])
        while p and p["kind"] in("FunctionTemplateDecl",): p=s.t.parent.get(p["id"])
        return ((p.get("name") or "")+"::" if p and p["kind"] in("CXXRecordDecl","ClassTemplateSpecializationDecl") else "")+d["name"]
    def x_CallExpr(s,n):
        c=kids(n);f=strip(c[0]);a=c[1:];sn=s.std_name(n)
        if sn is not None: return s.std(sn,a,n)
        if f["kind"]=="DeclRefExpr":
            d=s.t.decl.get(f["ref"][0])
            if d and d["kind"] in("FunctionDecl","CXXMethodDecl"): return s.call(d,a,None,n)
            x=s.ex(f);return X(f"{x.t}({', '.join(s.val(s.ex(e)).t for e in a)})",s.ty(n))
        if f["kind"]=="MemberExpr" and s.t.decl.get(f.get("referencedMemberDecl"),{}).get("kind")=="CXXMethodDecl": return s.call(s.t.decl[f["referencedMemberDecl"]],a,None,n)
        if f["kind"]=="MemberExpr": x=s.ex(f);return X(f"{x.t}({', '.join(s.val(s.ex(e)).t for e in a)})",s.ty(n))
        return s.bad("call of "+f["kind"])
    def range(s,a,b):
        """begin and end of one list: the list; else a part of it"""
        x,y=s.iter(a),s.iter(b)
        if not x or not y or x[0].t!=y[0].t: return None
        l=x[0]
        if x[1]=="0" and y[1]=="$": return l
        hi="len("+l.t+")" if y[1]=="$" else y[1].replace("$","len("+l.t+")");r=X(f"{l.at(ATOM)}[{'' if x[1]=='0' else x[1]}..{'' if y[1]=='$' else hi}]",l.y,"new");return r
    def iter(s,n):
        """(list, index) of an iterator; $ is the end"""
        n=strip(n)
        while n["kind"]=="CXXConstructExpr" and len(kids(n))==1: n=strip(kids(n)[0])
        if n["kind"]=="CXXMemberCallExpr":
            m=strip(kids(n)[0]);k=m.get("name","").lstrip("->.")
            if k in("begin","cbegin","data"): return s.ex(kids(m)[0]),"0"
            if k in("end","cend"): return s.ex(kids(m)[0]),"$"
        if n["kind"]=="CallExpr" and s.std_name(n) in("begin","end"): return s.ex(kids(n)[1]),"0" if s.std_name(n)=="begin" else "$"
        if n["kind"]=="DeclRefExpr" and n["ref"][0] in s.iters: l=s.iters[n["ref"][0]];return l,s.nm(n["ref"][0],n["ref"][2])
        if n["kind"]=="CXXOperatorCallExpr" and s.opname(n) in("+","-"):
            c=kids(n);x=s.iter(c[1])
            if x: 
                e=s.ex(c[2]);return x[0],(e.t if x[1]=="0" and s.opname(n)=="+" else x[1]+s.opname(n)+e.at(MUL))
        if n["kind"] in("DeclRefExpr","MemberExpr") and "[" in (n.get("type") or ("",))[0]: return s.ex(n),"0"
        return None
    def opname(s,n):
        f=strip(kids(n)[0]);return (f["ref"][2] if f["kind"]=="DeclRefExpr" else f.get("name","")).replace("operator","").strip()
    def lam_of(s,a):
        a=strip(a)
        while a["kind"] in("CXXConstructExpr","CXXFunctionalCastExpr") and len(kids(a))==1: a=strip(kids(a)[0])
        return a if a["kind"]=="LambdaExpr" else None
    def std(s,f,a,n):
        y=s.ty(n)
        if f in("max","min") and not a:
            w=re.sub(r"^const ","",n["type"][1] or n["type"][0]);h=s.t.src(n)
            z={"int":(-2147483648,2147483647),"unsigned int":(0,4294967295),"long":(-9223372036854775807,9223372036854775807),"unsigned char":(0,255),"unsigned short":(0,65535),"short":(-32768,32767),"unsigned long":(0,9223372036854775807)}.get(w)
            if y.k=="u64": return X("0" if f=="min" else "18446744073709551615",y)
            return X(str(z[f=="max"]),LONG if abs(z[f=="max"])>2147483647 else y) if z else s.bad("function "+f)
        if f=="bit_cast":
            x=s.val(s.ex(a[0]))
            if x.y.k=="num": return X(f"unchecked(long({s.rt('num.bits')}({x.t})))",LONG)
            if y.k=="num": return X(f"{s.rt('num.of_bits')}(unchecked(u64({x.t})))",NUM)
            if x.t.startswith("chance."): return X(x.t,LONG)
            return X(f"unchecked(u64({x.t}))",y) if y.k=="u64" and x.y.k=="long" else X(f"unchecked(long({x.t}))",y) if y.k=="long" and x.y.k=="u64" else x
        if f=="popcount": x=s.ex(a[0]);return X(f"{s.rt('texts.ones')}(u64({x.t}))",INT)
        if f=="getenv": return X('""',STR)
        if f=="strcmp": return X(f"{s.rt('texts.order')}({s.ex(a[0]).t}, {s.ex(a[1]).t})",INT)
        if f=="abort": return X(f"{s.rt('pairs.stop')}(\"abort\")",VOID)
        if f=="now": return X("0",LONG)
        if f in("duration_cast","get_id"): return s.ex(a[0]) if a else X("0",LONG)
        if f=="make_tuple" and len(a)==3: v=[s.val(s.ex(e)) for e in a];P=s.rt("pairs.Pair");return X(f"{P} {{ a: {v[0].t}, b: {P} {{ a: {v[1].t}, b: {v[2].t} }} }}",Ty("pair",a=v[0].y,b=Ty("pair",a=v[1].y,b=v[2].y)))
        if f=="tie" and len(a)==2: v=[s.val(s.ex(e)) for e in a];return X(f"{s.rt('pairs.Pair')} {{ a: {v[0].t}, b: {v[1].t} }}",Ty("pair",a=v[0].y,b=v[1].y))
        if f in("isxdigit","isdigit","isalpha","isalnum","tolower","toupper","isspace"): return X(f"{s.rt('texts.'+f)}({s.ex(a[0]).t})",y)
        if f in("move","forward","as_const","ref","cref","launder","addressof"): return s.ex(a[0])
        if f in("max","min"):
            if len(a)==1 or s.inits(a[0])["kind"]=="InitListExpr":
                q=[s.ex(e) for e in kids(s.inits(a[0]))]
            else:
                q=[s.ex(e) for e in a[:2]]
                if len(a)>2: return s.bad("max with an order")
            x=q[0]
            for z in q[1:]:
                x,z=s.unify(x,z)
                if x.y.k=="num": x=X(f"{s.rt('num.'+('most' if f=='max' else 'least'))}({x.t}, {z.t})",NUM)
                else:
                    if x.lit and not z.lit: x,z=z,x
                    x=X(f"{f}({x.t}, {z.t})",LONG if z.y.k=="long" else x.y)
            return x
        if f=="clamp":
            x,l,h=(s.ex(e) for e in a[:3])
            if x.y.k=="num": return X(f"{s.rt('num.within')}({x.t}, {l.t}, {h.t})",NUM)
            x,l=s.unify(x,l);x,h=s.unify(x,h);return X(f"min(max({x.t}, {l.t}), {h.t})",x.y)
        if f in("abs","fabs","llabs"): x=s.ex(a[0]);return X(f"abs({x.t})",x.y)
        if f in("sqrt","floor","ceil","sin","cos","atan2","round","fmod","pow"): return X((f if f in("sqrt","floor") else "math."+f)+"("+", ".join(s.conv(s.ex(e),y).t for e in a)+")",y)
        if f in("lround","llround"): return X(f"long(math.round({s.ex(a[0]).t}))",LONG)
        if f=="to_string": return X(f"str({s.ex(a[0]).t})",STR)
        if f in("make_shared","make_unique"):
            z=y.a if y.k=="ptr" else y
            if not a: return X(s.zero(z),z)
            if len(a)==1: x=s.ex(a[0]);return x if s.is_new(a[0]) or "&&" in "" else s.copy(x)
            return s.bad("make_shared")
        if f in("make_pair",): return X(f"{s.rt('pairs.Pair')} {{ a: {s.val(s.ex(a[0])).t}, b: {s.val(s.ex(a[1])).t} }}",y)
        if f=="get" and len(a)==1: return s.bad("std::get")
        if f in("size","ssize"): return X(f"len({s.ex(a[0]).t})",INT)
        if f in("isfinite",): return X(f"{s.ex(a[0]).t}<=1.7976931348623157e308",BOOL,CMP)
        if f in("any_of","all_of","none_of","find_if","count_if","find","count","accumulate","binary_search","lower_bound","upper_bound","max_element","min_element","is_sorted"):
            r=s.range(a[0],a[1])
            if r is None: return s.bad("std::"+f+" of iterators")
            if f in("any_of","all_of","none_of","count_if"):
                g=s.lam_arg(a[2]);t={"any_of":"any","all_of":"all","none_of":"!any","count_if":"count"}[f]
                return X(f"{t}({r.t}, {g})",INT if f=="count_if" else BOOL,UN if t[0]=="!" else ATOM)
            if f in("find","count") and r.y.a.k not in("num","int","long","u64","bool","str","enum"):
                v=s.conv(s.val(s.ex(a[2])),r.y.a).at(ADD);q=f"it => {s.alike(r.y.a,'it',v)}"
                return X(f"{s.rt('pairs.place_where')}({r.t}, {q})",Ty("iter",a=r.y,name=r.t)) if f=="find" else X(f"count({r.t}, {q})",INT)
            if f in("find",) : return X(f"{s.rt('pairs.place')}({r.t}, {s.conv(s.ex(a[2]),r.y.a).t})",Ty("iter",a=r.y,name=r.t))
            if f=="find_if": return X(f"{s.rt('pairs.place_where')}({r.t}, {s.lam_arg(a[2])})",Ty("iter",a=r.y,name=r.t))
            if f=="count": return X(f"{s.rt('pairs.times_in')}({r.t}, {s.conv(s.ex(a[2]),r.y.a).t})",INT)
            if f=="accumulate" : return s.bad("accumulate")
            if f=="binary_search" and len(a)==3: return X(f"{s.rt('pairs.in_order')}({r.t}, {s.ex(a[2]).t})",BOOL)
            if f=="binary_search":
                v=s.val(s.ex(a[2]));return X(f"{s.rt('pairs.in_order_by')}({r.t}, {v.t}, {s.lam_arg(a[3])})",BOOL)
            if f in("lower_bound","upper_bound"):
                if len(a)==3 and r.y.a.k=="pair": return X(f"{s.rt('pairs.'+('lower_by' if f[0]=='l' else 'upper_by'))}({r.t}, {s.val(s.ex(a[2])).t}, (a, b) => {s.before(r.y.a)}(a, b))",Ty("iter",a=r.y,name=r.t))
                if len(a)==3: return X(f"{s.rt('pairs.'+('first_not_below' if f[0]=='l' else 'first_above'))}({r.t}, {s.val(s.ex(a[2])).t})",Ty("iter",a=r.y,name=r.t))
                g=s.lam_of(a[3])
                if g:
                    v=s.val(s.ex(a[2]))
                    return X(f"{s.rt('pairs.'+('lower_by' if f[0]=='l' else 'upper_by'))}({r.t}, {v.t}, {s.lam_arg(a[3])})",Ty("iter",a=r.y,name=r.t))
            if f in("max_element","min_element") and len(a)==2: return X(f"{s.rt('pairs.'+f)}({r.t})",Ty("iter",a=r.y,name=r.t))
            if f=="is_sorted": return X(f"{s.rt('pairs.is_sorted')}({r.t}, {s.lam_arg(a[2]) if len(a)>2 else '(p1, p2) => p1<p2'})",BOOL)
            return s.bad("std::"+f)
        if f=="distance":
            x,z=s.iter(a[0]),s.iter(a[1])
            if x and z: return X((z[1].replace("$",f"len({z[0].t})")+("" if x[1]=="0" else "-"+x[1])),INT,ADD)
        return s.bad("std::"+f)
    def lam_arg(s,a):
        l=s.lam_of(a)
        if l: return s.lam_inline(l).t
        return s.ex(a).t
    def x_CXXNewExpr(s,n):
        y=s.ty(n);y=y.a if y.k=="ptr" else y;c=kids(n)
        return X(s.zero(y),Ty("ptr",y.rec,a=y,name=y.name),"new") if y.k=="heap" else s.bad("CXXNewExpr")
    def x_CXXMemberCallExpr(s,n):
        c=kids(n);m=strip(c[0]);a=c[1:]
        if m["kind"]=="MemberExpr" and m.get("name","").lstrip("->.")=="operator bool" and s.ty(n).k=="bool":
            x=s.ex(kids(m)[0])
            if x.y.k=="bool": return x
        if m["kind"]!="MemberExpr": return s.bad("call of a member pointer")
        name=m.get("name","").lstrip("->.");d=s.t.decl.get(m.get("referencedMemberDecl"));o=kids(m)[0]
        if d is not None:
            q=s.qual(d)
            if q.startswith(("World::","Pool::")): return s.world(name,d,o,a,n)
            x=s.ex(o)
            if x.y.k=="players": return s.member(x,name,a,n)
            h=s.cfg["calls"].get(q)
            if h is None and q.split("::")[0]=="Simulation": h=s.cfg["calls"].get(q) or s.sim(name)
            if h is not None and callable(h): return h(s,d,a,x,s.ty(n))
            return s.call(d,a,x,n)
        return s.member(s.ex(o),name,a,n)
    def sim(s,name): return None
    def world(s,name,d,o,a,n):
        ts=[z for z in s.T.targs(d)];w=s.ex(o)
        if w.y.k=="pool":
            v=[s.val(s.ex(e)) for e in a if e["kind"]!="CXXDefaultArgExpr"];p=w.t;y=w.y.a
            if name=="size": return X(f"len({w.at(ATOM)}.owner)",INT)
            if name=="dataAt": return X(f"{w.at(ATOM)}.data[{v[0].t}]",y)
            if name=="entityAt": return X(f"{w.at(ATOM)}.owner[{v[0].t}]",Ty("val",name="pools.Entity"))
            f={"hasEntity":("has",BOOL),"get":("of_index",y),"remove":("drop_index",VOID),"clear":("empty",VOID)}.get(name)
            if name=="has": return X(f"{s.rt('pools.row_at')}({p}, {v[0].t})>=0",BOOL,CMP)
            if name=="get" and y.k in VALK: return X(f"{w.at(ATOM)}.data[{s.rt('pools.row_at')}({p}, {v[0].t})]",y)
            if f: return X(f"{s.rt('pools.'+f[0])}({', '.join([p]+[z.t for z in v])})",f[1])
            if name in("emplace","appendSequential"): return X(f"{s.rt('pools.place')}({p}, {v[0].t}, {v[1].t if len(v)>1 else s.zero(y)})",y)
        if w.y.k!="ctx": return s.bad("world of "+str(w.y))
        def comp():
            y=s.T.of((ts[0],None));return y
        if name in("get","tryGet","tryGetConst"):
            y=comp();e=s.val(s.ex(a[0]));p=s.pool(y);f="pools.row" 
            if y.k=="val": return X(f"{s.rt(f)}({p}, {e.t})",Ty("row",y.rec,name=y.name,null=name!="get"))
            if name=="get": return X(f"{s.rt('pools.get')}({p}, {e.t})",y)
            return X(f"{s.rt('pools.'+('find' if name=='tryGet' else 'look'))}({p}, {e.t})",Ty("ptr",y.rec,a=y,name=y.name))
        if name=="has": y=comp();return X(f"{s.rt('pools.has')}({s.pool(y)}, {s.val(s.ex(a[0])).t})",BOOL)
        if name=="add":
            y=comp();e=s.val(s.ex(a[0]));v=[q for q in a[1:]]
            if not v: x=s.zero(y)
            elif len(v)==1 and s.val(s.ex(v[0])).y.k==y.k and s.val(s.ex(v[0])).y.name==y.name: x=s.val(s.ex(v[0])).t if s.is_new(v[0]) or y.k=="val" or s.moved(v[0]) else s.copy(s.ex(v[0])).t
            else: x=s.make(y,v).t
            t=f"{s.rt('pools.put' if y.k=='val' else 'pools.place')}({s.pool(y)}, {e.t}, {x})"
            return X(t,Ty("row",y.rec,name=y.name) if y.k=="val" else y)
        if name=="remove": y=comp();return X(f"{s.rt('pools.drop')}({s.pool(y)}, {s.val(s.ex(a[0])).t})",VOID)
        if name in("resource","resourceConst"):
            y=comp();r="g."+s.resname(ts[0]);s.restype[s.T.norm(ts[0])]=y;return X(r,Ty("ptr",y.rec,a=y,name=y.name) if s.T.norm(ts[0]) not in("SideRoster",) else y)
        if name=="setResource":
            y=comp();r="g."+s.resname(ts[0]);s.restype[s.T.norm(ts[0])]=y;s.pre.append(f"{r} = "+(s.own_arg(a[0]) if a else s.zero(y)));return X(f"{s.rt('pairs.the')}({r})",y)
        if name=="eraseResource": y=comp();s.pre.append(f"g.{s.resname(ts[0])} = none");return X("",VOID)
        if name=="create": return X(f"{s.rt('game.create')}(g)",Ty("val",s.t.records.get("Entity"),name="pools.Entity"))
        if name=="alive": return X(f"{s.rt('pools.alive')}(g.living, {s.val(s.ex(a[0])).t})",BOOL)
        if name=="destroyLater": return X(f"{s.rt('game.destroy_later')}(g, {s.val(s.ex(a[0])).t})",VOID)
        if name=="destroy": return X(f"{s.rt('game.destroy')}(g, {s.val(s.ex(a[0])).t})",VOID)
        if name=="flush": return X(f"{s.rt('game.flush')}(g)",VOID)
        if name=="pool": y=comp();return X(s.pool(y),Ty("pool",a=y))
        if name in("count","countExisting"): return X(f"len({s.pool(comp())}.owner)",INT)
        if name in("each","eachExisting","eachExistingConst"): return s.bad("each in an expression")
        return s.bad("World::"+name)
    def own_arg(s,e):
        x=s.val(s.ex(e));return x.t if s.is_new(e) or s.moved(e) else s.copy(x).t
    def moved(s,e):
        e=strip(e);return e["kind"]=="CallExpr" and s.std_name(e) in("move","forward")
    def member(s,x,name,a,n):
        """a method of the standard library"""
        y=x.y;t=x.at(ATOM);r=s.ty(n)
        if y.k=="ptr":
            if name=="get": return x
            if name=="operator bool": return s.conv(x,BOOL)
            if name in("load",): return x
            if y.a.k in("list","str","map","set"): x=X(f"{s.rt('pairs.the')}({x.t})",y.a);y=x.y;t=x.t
            else: return s.bad("pointer."+name)
        if y.k=="list":
            if name in("size",): return X(f"len({x.t})",INT)
            if name=="empty": return X(f"len({x.t})==0",BOOL,CMP,False,f"len({x.t})>0")
            if name=="back": return X(f"{t}[len({x.t})-1]",y.a)
            if name=="front": return X(f"{t}[0]",y.a)
            if name=="at": return s.at(x,s.ex(a[0]))
            if name in("begin","cbegin","data"): return X("0",Ty("iter",a=y,name=x.t))
            if name in("end","cend"): return X(f"len({x.t})",Ty("iter",a=y,name=x.t))
            if name in("push_back","emplace_back"):
                if name=="emplace_back" and (len(a)!=1 or s.val(s.ex(a[0])).y.k!=y.a.k): v=s.make(y.a,a).t if y.a.k in("heap","val") else s.pair(y.a,a).t if y.a.k=="pair" and len(a)==2 else s.zero(y.a) if not a else s.conv(s.ex(a[0]),y.a).t
                elif y.a.k=="row": v=s.ex(a[0]).t
                else: v=s.own_arg(a[0]) if y.a.k not in VALK else s.conv(s.val(s.ex(a[0])),y.a).t
                if s.stm is not n: s.pre.append(f"push({x.t}, {v})");return X(f"{t}[len({x.t})-1]",y.a)
                return X(f"push({x.t}, {v})",VOID)
            if name=="pop_back": return X(f"pop({x.t})",VOID)
            if name=="capacity": return X(f"len({x.t})",INT)
            if name in("subspan","first","last"):
                v=[s.ex(e).at(ADD) for e in a if e["kind"]!="CXXDefaultArgExpr"]
                r1=f"{v[0]}..{v[0]}+{v[1]}" if name=="subspan" and len(v)>1 else f"{v[0]}.." if name=="subspan" else f"0..{v[0]}" if name=="first" else f"len({x.t})-{v[0]}.."
                return X(f"{t}[{r1}]",y)
            if name in("reserve","shrink_to_fit"): return X("",VOID)
            if name=="clear": return X(f"{s.rt('pairs.clear')}({x.t})",VOID)
            if name in("resize","assign") and a and not(name=="assign" and s.range(a[0],a[1])):
                q=s.ex(a[0])
                if q.y.k in("long","u64"): s.subst_size=X(f"int({q.t})",INT)
                else: s.subst_size=q
            if name=="resize":
                v=s.ex(a[1]).t if len(a)>1 else s.zero(y.a)
                if y.a.k in VALK: return X(f"{s.rt('pairs.resize')}({x.t}, {s.subst_size.t}, {v})",VOID)
                return X(f"{s.rt('pairs.resize_with')}({x.t}, {s.subst_size.t}, () => {v})",VOID)
            if name=="assign" and len(a)==2:
                if s.range(a[0],a[1]): return X(f"{s.rt('pairs.become')}({x.t}, {s.range(a[0],a[1]).t})",VOID)
                v=s.conv(s.val(s.ex(a[1])),y.a).t
                if y.a.k in VALK: return X(f"{s.rt('pairs.assign')}({x.t}, {s.subst_size.t}, {v})",VOID)
                return X(f"{s.rt('pairs.assign_with')}({x.t}, {s.subst_size.t}, () => {v})",VOID)
            if name=="fill": return X(f"{s.rt('pairs.fill')}({x.t}, {s.ex(a[0]).t})",VOID)
            if name=="insert":
                it=s.iter(a[0]) or s.itx(a[0])
                if it and len(a)==2 and s.ex(a[1]).y.k=="list" and y.a.k!="list":
                    v=s.conv(s.ex(a[1]),y).t;at=it[1];return X(f"{s.rt('pairs.append')}({x.t}, {v})" if at in("$",f"len({x.t})") else f"{s.rt('pairs.put_in')}({x.t}, {at}, {v})",VOID)
                if it and len(a)==2 and s.stm is not n:
                    v=s.own_arg(a[1]) if y.a.k not in VALK else s.conv(s.val(s.ex(a[1])),y.a).t;at=it[1].replace('$','len('+x.t+')');k=s.uniq("at");s.pre+=[f"let {k} = {at}",f"insert({x.t}, {k}, {v})"];return X(k,Ty("iter",a=y,name=x.t))
                if it and len(a)==2:
                    v=s.own_arg(a[1]) if y.a.k not in VALK else s.conv(s.val(s.ex(a[1])),y.a).t
                    return X(f"insert({x.t}, {it[1].replace('$','len('+x.t+')')}, {v})",VOID)
                r2=len(a)==3 and s.range(a[1],a[2])
                if len(a)==3 and it and not r2 and s.ex(a[1]).y.k in("int","long"):
                    v=s.own_arg(a[2]);k=s.uniq("more");s.pre+=[f"let {k}: {s.fl(y)} = []",f"for _ in 0..{s.ex(a[1]).at(ADD)} {{ push({k}, {v}) }}"];return X(f"{s.rt('pairs.put_in')}({x.t}, {it[1].replace('$','len('+x.t+')')}, {k})",VOID)
                r2=len(a)==3 and s.range(a[1],a[2])
                if r2 and it and it[1]!="$": return X(f"{s.rt('pairs.put_in')}({x.t}, {it[1]}, {r2.t})",VOID)
                if r2 and it and it[1]=="$": return X(f"{s.rt('pairs.append')}({x.t}, {r2.t})",VOID)
            if name=="erase":
                q=strip(a[0])
                while q["kind"]=="CXXConstructExpr" and len(kids(q))==1: q=strip(kids(q)[0])
                if len(a)==2 and q["kind"]=="CallExpr" and s.std_name(q) in("remove_if","remove","unique"):
                    b=kids(q)[1:];w=s.std_name(q)
                    if w=="remove_if": return X(f"{s.rt('pairs.drop_where')}({x.t}, {s.lam_arg(b[2])})",VOID)
                    if w=="remove" and y.a.k not in("num","int","long","u64","bool","str","enum"): return X(f"{s.rt('pairs.drop_where')}({x.t}, it => {s.alike(y.a,'it',s.val(s.ex(b[2])).at(ADD))})",VOID)
                    if w=="remove": return X(f"{s.rt('pairs.drop_value')}({x.t}, {s.val(s.ex(b[2])).t})",VOID)
                    if len(b)==2 and y.a.k not in("num","int","long","u64","bool","str","enum"): return X(f"{s.rt('pairs.drop_doubles_by')}({x.t}, (a, b) => {s.alike(y.a,'a','b')})",VOID)
                    if len(b)==2: return X(f"{s.rt('pairs.drop_doubles')}({x.t})",VOID)
                it=s.iter(a[0]) or s.itx(a[0])
                if it and len(a)==1: return X(f"remove({x.t}, {it[1].replace('$','len('+x.t+')')})",VOID)
                it2=len(a)==2 and (s.iter(a[1]) or s.itx(a[1]))
                if it and it2: return X(f"{s.rt('pairs.cut')}({x.t}, {it[1]}, {it2[1].replace('$','len('+x.t+')')})",VOID)
            if name=="swap": z=s.ex(a[0]);return X(f"{s.rt('pairs.swap')}({x.t}, {z.t})",VOID)
        if y.k=="players":
            if name=="size": return X(f"len({s.seats()})",INT)
            if name=="empty": return X(f"len({s.seats()})==0",BOOL,CMP)
            if name in("at","front","back"): return s.player(s.idx(s.ex(a[0])) if a else "0" if name=="front" else f"len({s.seats()})-1")
            if name=="entity": return X(f"{s.seats()}[{s.ex(a[0]).t}]",Ty("val",name="pools.Entity"))
        if y.k in("int","long","u64") and name in("fetch_add",): s.post.append(f"{x.t} += {s.ex(a[0]).t}");return x
        if y.k in("int","long","u64","bool") and name in("store",): s.pre.append(f"{x.t} = {s.ex(a[0]).t}");return X("",VOID)
        if y.k in("int","long","u64","bool") and name in("count","load","time_since_epoch"): return x
        if y.k=="str":
            if name in("size","length"): return X(f"len({x.t})",INT)
            if name=="empty": return X(f"{t}==\"\"",BOOL,CMP)
            if name in("c_str","data","operator basic_string_view","str"): return x
            if name=="substr": 
                p=s.ex(a[0]);e=[q for q in a[1:] if q["kind"]!="CXXDefaultArgExpr"]
                return X(f"{t}[{p.t}..]",STR) if not e else X(f"{s.rt('texts.part')}({x.t}, {p.t}, {s.ex(e[0]).t})",STR)
            if name in("find","rfind"):
                e=[q for q in a[1:] if q["kind"]!="CXXDefaultArgExpr"];z=s.ex(a[0])
                if name=="rfind" and e and s.ex(e[0]).t=="0": return X(f"({t}[..min(len({x.t}), len({z.t}))]=={z.at(ADD)} ? 0 : -1)",INT)
                if not e: return X(f"{s.rt('texts.'+('at' if name=='find' else 'last_at'))}({x.t}, {z.t if z.y.k=='str' else 'chr('+z.t+')'})",INT)
                if name=="find" and e: return X(f"{s.rt('texts.at_after')}({x.t}, {z.t if z.y.k=='str' else 'chr('+z.t+')'}, {s.ex(e[0]).t})",INT)
            if name=="back": return X(f"int({t}[len({x.t})-1])",INT)
            if name=="front": return X(f"int({t}[0])",INT)
            if name=="compare": return X(f"{s.rt('texts.order')}({x.t}, {s.ex(a[0]).t})",INT)
            if name=="starts_with": return X(f"{s.rt('texts.starts')}({x.t}, {s.ex(a[0]).t})",BOOL)
            if name=="clear": s.pre.append(f'{x.t} = ""');return X("",VOID)
            if name in("push_back",): s.pre.append(f"{x.t} += chr({s.ex(a[0]).t})");return X("",VOID)
            if name=="append" and len(a)==1: s.pre.append(f"{x.t} += {s.ex(a[0]).t}");return X("",VOID)
        if y.k in("map","set"):
            if name=="size": return X(f"len({x.t})",INT)
            if name=="empty": return X(f"len({x.t})==0",BOOL,CMP,False,f"len({x.t})>0")
            if name=="clear": return X(f"{s.rt('pairs.clear_map')}({x.t})",VOID)
            if name in("count","contains"): z=X(f"has({x.t}, {s.keyx(s.val(s.ex(a[0])),y.a)})",BOOL);return z if name=="contains" else s.conv(z,INT)
            if name=="insert" and y.k=="set" and len(a)==1: s.pre.append(f"{t}[{s.keyx(s.val(s.ex(a[0])),y.a)}] = true");return X("",VOID)
            if name=="erase" and len(a)==1:
                q=s.ex(a[0])
                if q.y.k!="iter" and s.mapit(a[0]) is None: return X(f"{s.rt('pairs.forget')}({x.t}, {s.keyx(s.val(q),y.a)})",VOID)
            if name=="at": return s.at(x,s.ex(a[0]))
            if name=="find": return X(s.keyx(s.val(s.ex(a[0])),y.a),Ty("mapit",a=y,name=x.t))
            if name=="end": return X("$end",Ty("mapit",a=y,name=x.t))
            if name in("emplace","insert_or_assign","try_emplace") and len(a)==2: s.pre.append(f"{t}[{s.keyx(s.val(s.ex(a[0])),y.a)}] = {s.own_arg(a[1])}") ;return X("",VOID) if name=="insert_or_assign" else X(f"TODO(map.emplace)",Ty("bad",name="emplace"))
        if y.k=="opt":
            if name in("has_value","operator bool"): return C(x.at(ADD),"!=","none")
            if name=="value": return X(f"{s.rt('pairs.the')}({x.t})",y.a)
            if name=="value_or": return X(f"{x.at(ADD)} ?? {s.ex(a[0]).at(ADD)}",y.a,TERN)
            if name=="reset": s.pre.append(f"{x.t} = none");return X("",VOID)
        if y.k=="fn" and name=="operator bool": return s.conv(x,BOOL)
        if y.k=="iter": pass
        return s.bad(f"{y.k}.{name}")
    def itx(s,e):
        x=s.ex(e);return (X(x.y.name,x.y.a),x.t) if x.y.k=="iter" else None
    def mapit(s,e): x=s.ex(e);return x if x.y.k=="mapit" else None
    def x_CXXOperatorCallExpr(s,n):
        c=kids(n);o=s.opname(n);a=c[1:]
        d=strip(c[0]);d=s.t.decl.get(d["ref"][0]) if d["kind"]=="DeclRefExpr" else None
        if o=="()":
            f=strip(a[0])
            if f["kind"]=="LambdaExpr":
                s.lams[id(f)]=s.lift(f,"step");return s.lam_call(id(f),a[1:],n)
            if f["kind"]=="DeclRefExpr" and f["ref"][0] in s.lams: return s.lam_call(f["ref"][0],a[1:],n)
            x=s.ex(a[0])
            if x.y.k=="fn" and x.y.rec is not None: return X(f"{x.t}({', '.join(s.args(a[1:],x.y.rec))})",s.lam_ret(x.y.rec))
            if x.y.k in("fn","ptr"):
                t=(x.t if x.y.k=="fn" and not x.y.null else f"{s.rt('pairs.the')}({x.t})")
                if not re.fullmatch(r"\w+",t): k=s.uniq("does");s.pre.append(f"let {k} = {t}");t=k
                m=re.match(r"(.*?)\((.*)\)$",(x.y.name if x.y.k=="fn" else x.y.a.name) or "");ps=[s.T.of((q,None)) for q in args_of(m[2])] if m else []
                q=[]
                for i,e in enumerate(a[1:]):
                    z=s.ex(e)
                    if z.y.k=="ctx": q.append("g");continue
                    q.append(z.t if i<len(ps) and ps[i].k=="row" else s.val(z).t)
                return X(f"{t}({', '.join(q)})",s.ty(n))
            if d: return s.call(d,a[1:],x,n)
            return s.bad("operator() of "+str(x.y))
        if o in ASSIGN: s.pre+=s.capture(lambda:s.assign(o,a[0],a[1],n));return s.val(s.ex(a[0]))
        if o in("++","--"): return s.step_ex(n,a[0],o)
        if o in("*","->") and len(a)==1:
            if s.iter(a[0]): l,i=s.iter(a[0]);return X(f"{l.at(ATOM)}[{i.replace('$','len('+l.t+')')}]",l.y.a)
            x=s.ex(a[0])
            if x.y.k in("ptr","opt"): return X(f"{s.rt('pairs.the')}({x.t})",x.y.a)
            if x.y.k=="iter": return X(f"{x.y.name}[{x.t}]",x.y.a.a)
            if x.y.k=="mapit": return X(x.t,x.y)
            if x.y.k in("num","val") and o=="*": pass
            else: return s.bad("* of "+str(x.y))
        if o=="[]":
            x=s.ex(a[0]);i=s.val(s.ex(a[1]))
            if x.y.k in("list","str","map","players"): return s.at(x,i)
            if d: return s.call(d,a[1:],x,n)
            return s.bad("[] of "+str(x.y))
        if o in("==","!="):
            i,j=s.iter(a[0]),s.iter(a[1])
            if i and j and i[0].t==j[0].t: return X(f"{i[1].replace('$','len('+i[0].t+')')}{o}{j[1].replace('$','len('+j[0].t+')')}",BOOL,CMP)
        q=[s.val(s.ex(e)) for e in a]
        if len(q)==2 and (q[0].y.k=="mapit" or q[1].y.k=="mapit"):
            k=q[0] if q[1].t=="$end" else q[1]
            if o in("==","!="): return X(f"{'!' if o=='==' else ''}has({k.y.name}, {k.t})",BOOL,UN if o=="==" else ATOM)
        if len(q)==2 and "iter" in(q[0].y.k,q[1].y.k):
            if o in("==","!=","<","-"): return X(f"{q[0].at(ADD)}{o}{q[1].at(MUL)}",BOOL if o!="-" else INT,CMP if o!="-" else ADD)
        if o=="-" and len(q)==1: return X("-"+q[0].at(UN),q[0].y,UN)
        if len(q)==2:
            x,z=q
            if x.y.k in("int","long","u64") and z.y.k in("int","long","u64"): return s.bin(o,x,z,n)
            if x.y.k=="num" and z.y.k in("int","long") and o in("*","/"): return X(f"{s.rt('num.'+('times' if o=='*' else 'part'))}({x.t}, {z.t})",NUM)
            if x.y.k in("num","val") and o in("+","-","*","/"):
                p=ADD if o in"+-" else MUL;return X(f"{x.at(p)}{o}{z.at(p+1 if o!='+' else p)}",x.y if x.y.k=="val" else z.y if z.y.k=="val" else x.y,p)
            if o in("==","!=","<",">","<=",">="):
                if x.y.k=="opt" or z.y.k=="opt": return s.cmp(o,x,z)
                if x.y.k=="str" and o not in("==","!="): return X(f"{x.at(ADD)}{o}{z.at(ADD)}",BOOL,CMP)
                return s.cmp(o,x,z)
            if x.y.k=="str" or z.y.k=="str":
                if o=="+": return X(f"{x.at(ADD) if x.y.k=='str' else 'chr('+x.t+')'}+{z.at(ADD) if z.y.k=='str' else 'chr('+z.t+')'}",STR,ADD)
        if d: return s.call(d,a[1:],s.ex(a[0]),n) if d["kind"]=="CXXMethodDecl" else s.call(d,a,None,n)
        return s.bad("operator "+o+" of "+str(q[0].y))
