import re, collections
from tast import *
KEY=set("as assert break const continue defer delete else enum extern false fn for if impl in interface let link map match none parallel return spawn str struct test true type unchecked use value var while int long f32 f64 bool u8 u16 u32 u64 i8 i16 i128 u128 len push pop insert remove array slice chr split join find contains replace trim upper lower abs min max sum sqrt floor range sort reverse unique copy hash args print filter any all count get has keys fail float double ok err some feature target vec2 vec3 vec4 mat4 receive send close wait lock some self g".split())
def snake(s):
    s=re.sub(r"([a-z0-9])([A-Z])",r"\1_\2",s); s=re.sub(r"([A-Z]+)([A-Z][a-z])",r"\1_\2",s).lower().strip("_") or "x"
    return s+"_" if s in KEY else s
class Ty:
    """k: num int long u64 f32 f64 bool str void | enum val heap (rec) | list set opt (a) | map pair (a,b) | row (value component by its row) | ptr (heap or none) | ctx | fn | json | box | bad"""
    __slots__=("k","rec","a","b","name","null","item")
    def __init__(s,k,rec=None,a=None,b=None,name=None,null=False,item=None): s.k=k;s.rec=rec;s.a=a;s.b=b;s.name=name;s.null=null;s.item=item
    def __repr__(s): return f"{s.k}:{s.name or s.a or ''}"
INT=Ty("int");LONG=Ty("long");U64=Ty("u64");BOOL=Ty("bool");STR=Ty("str");VOID=Ty("void");NUM=Ty("num");F32=Ty("f32");F64=Ty("f64");CTX=Ty("ctx")
VALK={"num","int","long","u64","bool","str","enum","val","row","f32","f64","fn"}
CTXN={"game::GameCore","nemi::World","nemi::Simulation","nemi::game::GameCore","World","Simulation","GameCore","nemi::GameModule"}
B={"int":INT,"bool":BOOL,"short":INT,"long":LONG,"long long":LONG,"unsigned int":LONG,"unsigned char":INT,"unsigned short":INT,"signed char":INT,"char":INT,"float":F32,"double":F64,"void":VOID,
 "unsigned long":INT,"unsigned long long":U64,"uint64_t":U64,"std::uint64_t":U64,"uint32_t":LONG,"int64_t":LONG,"uint8_t":INT,"uint16_t":INT,"int8_t":INT,"int16_t":INT,"int32_t":INT,"size_t":INT,"std::size_t":INT,"ptrdiff_t":INT,"TagMask":U64}
for _k in list(B):
    if _k.endswith("_t"): B["std::"+_k]=B[_k]
ITEM={"unsigned int":"u32","uint32_t":"u32","unsigned char":"u8","uint8_t":"u8","unsigned short":"u16","uint16_t":"u16","short":"i16","signed char":"i8","int8_t":"i8","int16_t":"i16","char":"u8"}
class Types:
    def __init__(s,t,cfg):
        s.last=collections.defaultdict(list);s.laste=collections.defaultdict(list)
        s.like={"DenseBuckets":"game::SpatialHash"}
        for q in t.records: s.last[q.split("::")[-1]].append(q)
        for q in t.enums: s.laste[q.split("::")[-1]].append(q)
        s.t=t;s.cfg=cfg;s.here={};s.near={};s.scopes={};s.ns='';s.cache={};s.kind={}
        s.comps=set();s.sides=set();s.res=set()
        def targs(d):
            for x in kids(d):
                if x["kind"]=="TemplateArgument":
                    if x.get("type"): yield x["type"][1] or x["type"][0]
                    for y in kids(x):
                        if y["kind"]=="TemplateArgument" and y.get("type"): yield y["type"][1] or y["type"][0]
        s.targs=targs
        for f in ("get","tryGet","tryGetConst","has","add","remove","each","eachExistingConst","eachExisting","countExisting","sideOf","assignSides","sideIf","sidesWith","allSides","byIndex","resource","resourceConst","setResource"):
            for d in t.funcs.get(f,[]):
                p=t.parent.get(d["id"])
                while p is not None and p["kind"]=="FunctionTemplateDecl": p=t.parent.get(p["id"])
                if p is not None and p["kind"] in("CXXRecordDecl","ClassTemplateSpecializationDecl") and p.get("name")!="World": continue
                l=[re.sub(r"^const ","",x).rstrip(" &") for x in targs(d)]
                l=[x for x in l if x.startswith("nemi::") and "lambda" not in x]
                if f in("get","tryGet","tryGetConst","has","add","remove"): l=l[:1]
                (s.res if "esource" in f else s.sides if "ide" in f else s.comps).update(l)
        s.sides.add("nemi::game::PlayerEconomy");s.sides.add("nemi::PlayerInfo")
        s.comps|=s.sides
        s.comps={s.norm(x) for x in s.comps};s.sides={s.norm(x) for x in s.sides};s.res={s.norm(x) for x in s.res}
        s.structs=[]      # heap structs and values that are used, in order
        s.enums=[]
    def scope(s,d,chain):
        """The names of types that only this function and its class know."""
        if d["id"] in s.scopes: s.here,s.near=s.scopes[d["id"]];return
        s.here={};s.near={};s.scopes[d["id"]]=(s.here,s.near)
        for c in reversed(chain):
            for x in kids(c):
                if x["kind"] in("CXXRecordDecl","EnumDecl") and x.get("name") and x["name"]!=c.get("name"): s.here[x["name"]]=x
                elif x["kind"] in("TypeAliasDecl","TypedefDecl"): s.here[x["name"]]=x
        for x in walk(d):
            if x.get("kind") in("CXXRecordDecl","EnumDecl") and x.get("name") and x is not d and (x.get("completeDefinition") or x["kind"]=="EnumDecl"): s.here[x["name"]]=x
            elif x.get("kind") in("TypeAliasDecl","TypedefDecl"): s.here[x["name"]]=x
    def at(s,d):
        chain=[];q=s.t.parent.get(d["id"])
        while q:
            if q["kind"] in("CXXRecordDecl","ClassTemplateSpecializationDecl"): chain.append(q)
            q=s.t.parent.get(q["id"]) if "id" in q else None
        s.scope(d,chain)
    def norm(s,q):
        q=re.sub(r"\b(const|struct|class|enum|volatile)\b ?","",q).strip()
        while q.endswith(("&","*")): q=q[:-1].strip()
        q=q.replace("(anonymous namespace)::","")
        return q[6:] if q.startswith("nemi::") else q
    def rec(s,q):
        q=s.norm(q);w=s.like.get(re.sub(r"<.*","",q).split("::")[-1])
        if w and w in s.t.records and not q.endswith("::Window"): return s.t.records[w]
        if "::" not in q and s.ns and "game" not in s.ns:
            n=s.ns
            while n:
                if n+"::"+q in s.t.records: return s.t.records[n+"::"+q]
                n=n.rpartition("::")[0]
        for p in ("","game::"):
            if p+q in s.t.records: return s.t.records[p+q]
        if "<" in q and q.endswith(">"):
            h,a=q[:-1].split("<",1);h=h.split("::")[-1];a=[plain(x) for x in args_of(a)]
            l=[r for b,r in s.t.spec.get(h,()) if b[:len(a)]==a or [{"-1":"true","0":"false"}.get(x,x) for x in b[:len(a)]]==a]
            return l[0] if l else None
        if "<" in q:                      # a struct inside of a template
            m=re.match(r"(.*>)::(\w+)$",q);o=m and s.rec(m[1])
            if o:
                for c in kids(o):
                    if c["kind"]=="CXXRecordDecl" and c.get("name")==m[2] and c.get("completeDefinition"): return c
            return None
        l=s.last.get(q.split("::")[-1],())
        l=[x for x in l if x.endswith("::"+q)] or (l if q.count("::")==1 and "game::" not in q else [])
        if len(l)>1: l=[x for x in l if x==s.ns+"::"+q or x==s.ns+q] or [x for x in l if s.ns.startswith(x.rsplit("::",1)[0])]
        if len(l)==1: return s.t.records[l[0]]
    def enum(s,q):
        q=s.norm(q)
        for p in ("","game::"):
            if p+q in s.t.enums: return s.t.enums[p+q]
        l=[x for x in s.laste.get(q.split("::")[-1],()) if x.endswith("::"+q)] or (s.laste.get(q.split("::")[-1],[]) if q.count("::")==1 and "game::" not in q else [])
        if len(l)==1: return s.t.enums[l[0]]
    def fields(s,r):
        out=[]
        for b in r.get("bases",[]):
            k=s.like;s.like={};x=s.rec(b[1] or b[0]);s.like=k
            if x: out+=s.fields(x)
        return out+[f for f in kids(r) if f["kind"]=="FieldDecl"]
    def of(s,t):
        """The kind of a C++ type; t is (written, meant)."""
        if s.here:
            v=t[1] or t[0]
            for w in re.findall(r"(?<![\w:])\w+",v):
                if w in s.here:
                    if t not in s.near: s.near[t]=s.make(t)
                    return s.near[t]
        k=s.cache.get(t)
        if k is None:
            k=s.make(t);z=k;d_=t[1]
            while z.a is not None: z=z.a
            if z.k!="bad" and (d_ or "::" in t[0] or not re.search(r"\b[A-Z]",t[0])): s.cache[t]=k
        return k
    def make(s,t):
        w,d=t;q=(d or w).strip()
        if "<" in q:
            if re.search(r"uint64_t|TagMask",w) and "size_t" not in w: q=re.sub(r"\bunsigned long( long)?\b","uint64_t",q)
            else: q=re.sub(r"((?:unordered_)?(?:map|set)<(?:const )?)unsigned long( long)?\b",r"\1uint64_t",q)
        ref=q.endswith("&"); q=q.rstrip("& ").strip()
        ptr=False;c=re.sub(r"^const ","",q)
        c=re.sub(r" ?const$","",c)
        if re.fullmatch(r"char ?\*",re.sub(r"\bconst\b ?","",c).strip()): return STR
        if c.endswith("::*"): return s.base(re.sub(r"^const ","",c[:-1]).strip())
        while c.endswith("*"): ptr=True;c=re.sub(r" ?const$","",c[:-1].strip())
        c=re.sub(r"^const ","",c).strip()
        c=re.sub(r"\b(struct|class|enum) ","",c)
        if c in("unsigned long","unsigned long long") and re.search(r"uint64_t|TagMask|uint_fast64",w): x=U64
        else: x=s.base(c)
        if ptr:
            if x.k=="void": return INT
            if x.k=="ctx": return x
            if x.k=="row" : return x
            if x.k=="val" and (x.rec or {}).get("q") in s.comps: return Ty("row",x.rec,name=x.name,null=True)
            if x.k=="heap": return Ty("ptr",x.rec,a=x,name=x.name)
            if x.k in("num","int","long","u64","bool","f32","f64","str") or x.k=="val": return Ty("pbox",a=x,item=ITEM.get(c))
            return Ty("ptr",a=x)
        if x.k=="val" and ref and (x.rec or {}).get("q") in s.comps: return Ty("row",x.rec,name=x.name)
        return x
    def base(s,c):
        n=s.norm(c);h=s.here.get(n)
        if h is None and s.ns and "<" not in n and s.t.alias.get(s.ns+"::"+n) and s.norm(s.t.alias[s.ns+"::"+n])!=n: return s.of((s.t.alias[s.ns+"::"+n],None))
        if h is not None and h["kind"] in("TypeAliasDecl","TypedefDecl") and (h["type"][1] or h["type"][0])!=n:
            del s.here[n];y=s.of((h["type"][1] or h["type"][0],None));s.here[n]=h;return y
        if h is not None and h["kind"]=="CXXRecordDecl" and h.get("q"): return Ty(s.struct_kind(h),h,name=h["name"])
        if h is not None and h["kind"]=="EnumDecl" and h.get("q"): n=h["q"]
        if n in("Pool<TriggerRuntime>","Pool<nemi::game::TriggerRuntime>","nemi::Pool<TriggerRuntime>"): return Ty("list",a=s.of(("nemi::game::TriggerRuntime",None)))
        if re.match(r"(std::)?bitset<",n): return Ty("list",a=BOOL)
        if n.startswith("Pool<"): return Ty("pool",a=s.of((n[5:-1],None)))
        m=re.match(r"(.*?) ([\w:]+)::$",n)
        if m: return Ty("fn",name=f"{m[1]} ({m[2]} &)")
        if c in CTXN or n in CTXN: return CTX
        if c in B: return B[c]
        if n in("Fixed","FloatReal","Real") : return NUM
        m=re.match(r"(.*?) ?\[(\d+)\]$",c)
        if m: return s.lst(m[1],int(m[2]))
        if re.match(r"(sim::)?(BasicPlayerList<|PlayerList$|ConstPlayerList$)",n): return Ty("players")
        if re.match(r"std::chrono::|TelemetryClock|(std::)?atomic<",c):
            m=re.match(r"(?:std::)?atomic<(.*)>$",c);return s.of((m[1],None)) if m else LONG
        if n in("Json",): return Ty("json",name="Json")
        m=re.match(r"(?:BasicVec|FxVec)([23])(?:<|$)",n)
        if m or n in("Vec2","Vec3"): return Ty("val",s.t.records.get(n),name="vec.V"+(m[1] if m else n[3]))
        if n=="Entity": return Ty("val",s.t.records.get("Entity"),name="pools.Entity")
        if n=="Random": return Ty("heap",s.t.records.get("Random"),name="chance.Random")
        m=re.match(r"(.*?) ?\[(\d+)\]$",c)
        if m: return s.lst(m[1],int(m[2]))
        if re.match(r"(std::)?(__cxx11::)?basic_string(_view)?<char\b",c) or c in("std::string","std::string_view","string","string_view"): return STR
        m=re.match(r"(?:std::)?(\w+)<(.*)>(::\w+)?$",c)
        if m and not n.startswith(("game::","lib::")) and not m[3]:
            a=args_of(m[2]);k=m[1]
            if k in("vector","span","initializer_list","deque","array"): 
                if k=="span": a[0]=re.sub(r"^const ","",a[0])
                return s.lst(a[0],int(re.sub(r"\D","",a[1])) if k=="array" else None)
            if k in("pair","tuple") and len(a)==2: return Ty("pair",a=s.of((a[0],None)),b=s.of((a[1],None)))
            if k=="tuple" and len(a)==3:
                a=["std::uint64_t" if x=="unsigned long" else x for x in a]
                return Ty("pair",a=s.of((a[0],None)),b=Ty("pair",a=s.of((a[1],None)),b=s.of((a[2],None))))
            if k=="optional": return Ty("opt",a=s.of((a[0],None)))
            if k in("map","unordered_map"): return Ty("map",a=s.of((a[0],None)),b=s.of((a[1],None)))
            if k in("set","unordered_set"): return Ty("set",a=s.of((a[0],None)))
            if k in("unique_ptr","shared_ptr"):
                x=s.of((a[0],None)); return Ty("ptr",x.rec,a=x,name=x.name)
            if k=="function":
                return Ty("fn",name=a[0],null=True)
        if "(lambda" in c: return Ty("fn",s.t.lambda_at(c),name="lambda")
        if re.match(r".*\(.*\)$",c): return Ty("fn",name=c)
        e=None if n in s.t.records or "game::"+n in s.t.records else s.enum(n)
        if e:
            if e.get("scopedEnumTag"): return Ty("enum",e,name=e["name"])
            u=e.get("fixedUnderlyingType"); u=(u and (u[1] or u[0])) or "int"
            return LONG if "64" in u or "long" in u or u in("unsigned int","uint32_t") else INT
        r=s.rec(n)
        if r: return Ty(s.struct_kind(r),r,name=r["name"])
        a=s.t.aliased(n)
        if a and s.norm(a)!=n: return s.of((a,None))
        return Ty("bad",name=n)
    def lst(s,e,n=None):
        x=s.of((e,None)); c=re.sub(r"^const ","",e).strip()
        return Ty("list",a=x,item=ITEM.get(c),name=n)
    def struct_kind(s,r):
        q=r["q"]
        if q in s.kind: return s.kind[q]
        s.kind[q]="heap"
        if q in s.comps and q not in s.sides and q not in s.cfg.get("heap",()) and all(s.of(f["type"]).k in("num","int","long","u64","bool","enum","val") for f in s.fields(r)) and s.fields(r): s.kind[q]="val"
        elif q in s.cfg.get("values",()): s.kind[q]="val"
        return s.kind[q]
