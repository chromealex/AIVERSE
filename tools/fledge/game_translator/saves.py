"""Archive of the engine (engine/core/Archive.h): what `a(x, y)` and `io(a, x)` do to a value of a C++ type, by a function for each type."""
import re
from tw_types import *
from tast import *
SIZE={"bool":1,"char":-1,"signed char":-1,"unsigned char":1,"short":-2,"unsigned short":2,"int":-4,"unsigned int":4,"long":-8,"long long":-8,"unsigned long":8,"unsigned long long":8,
 "uint8_t":1,"int8_t":-1,"uint16_t":2,"int16_t":-2,"uint32_t":4,"int32_t":-4,"uint64_t":8,"int64_t":-8,"size_t":8,"TagMask":8}
def bare(q):
    q=re.sub(r"^const ","",q.strip()).rstrip("& ").strip();q=re.sub(r"\b(struct|class|enum) ","",q);return re.sub(r"^std::(?=u?int\d+_t|size_t)","",q)
class Saves:
    def __init__(v,s):
        v.s=s;v.made={};v.who={};v.own={};v.asval=s.asval
        for d in s.t.funcs.get("io",[]):
            ps=[p for p in kids(d) if p["kind"]=="ParmVarDecl"]
            if len(ps)!=2 or "Archive" not in ps[0]["type"][0] or s.t.file(d).endswith("engine/core/Archive.h") or "/actor/" in s.t.file(d): continue
            s.T.ns=(s.t.decl.get(s.canon(d["id"]),d).get("scope") or "").split("::~")[0];s.T.at(d);y=s.T.of(ps[1]["type"])
            if y.rec is None: continue
            if y.k=="row": s.asval[ps[1]["id"]]=Ty("val",y.rec,name=y.name)
            if any(k["kind"]=="CompoundStmt" for k in kids(d)): v.own.setdefault(y.rec["q"],d)
    def c_of(v,e):
        t=e["type"];return t[1] or t[0]
    def value(v,y): return y.k in("num","int","long","u64","bool","str","enum","val","row")
    def through(v,c,y,x):
        """The text that writes or reads x of the C++ type c. For a value it is what x becomes, for the rest a statement."""
        s=v.s;c=bare(c);k=y.k
        if k=="row": y=Ty("val",y.rec,name=y.name);k="val"
        A=lambda f:s.rt("archive."+f)
        if y.name=="pools.Entity": return f"{A('entity')}(a, {x})"
        if isinstance(y.name,str) and y.name.startswith("vec.V"): return f"{A('flat' if y.name.endswith('2') else 'point')}(a, {x})"
        if k=="num": return f"{A('number')}(a, {x})"
        if k=="bool": return f"{A('flag')}(a, {x})"
        if k=="str": return f"{A('text')}(a, {x})"
        if k=="enum":
            u=y.rec.get("fixedUnderlyingType");u=bare((u and (u[1] or u[0])) or "int");n=SIZE[u];o=s.ordinal(y)
            return f"{s.enum_of(y)}({A('small' if n>0 else 'signed')}(a, {o}({x}), {abs(n)}))"
        if k in("int","long","u64"):
            a=s.T.aliased(c) if c not in SIZE else None
            while a and c not in SIZE: c=bare(a);a=s.T.aliased(c) if c not in SIZE else None
            n=SIZE.get(c)
            if n is None:
                e=s.T.enum(c)
                if e: u=e.get("fixedUnderlyingType");n=SIZE.get(bare((u and (u[1] or u[0])) or "unsigned int"))
            if n is None: return s.bad("width of "+c).t
            if k=="u64": return f"{A('unsigned')}(a, {x})"
            if abs(n)==8: return f"{A('wide')}(a, {x}, 8)" if k=="long" else f"int({A('wide')}(a, {x}, 8))"
            if n==4: return f"{A('half')}(a, {x})" if k=="long" else f"int({A('half')}(a, {x}))"
            return f"{A('small' if n>0 else 'signed')}(a, {x}, {abs(n)})"
        f=v.fn(c,y)
        return f"{f}(a, {x})"
    def named(v,c,y):
        n=v.s.short(y) if y.k in("heap","val") else "_".join([y.k]+[v.named(z,q) for z,q in v.parts(c,y)])
        if y.k in("int","long"): n=re.sub(r"\W+","_",bare(c))
        return n
    def parts(v,c,y):
        c=bare(c)
        if y.k=="list":
            m=re.match(r"(.*?) ?\[(\d+)\]((?:\[\d+\])*)$",c)
            if m: return [(m[1]+m[3],y.a)]
            m=re.match(r"[\w:]+<(.*)>$",c)
            if not m:
                a=v.s.T.aliased(c)
                if a: return v.parts(a,y)
                return [("?",y.a)]
            return [(args_of(m[1])[0],y.a)]
        if y.k in("pair","map"): a=args_of(re.match(r"[\w:]+<(.*)>$",c)[1]);return [(a[0],y.a),(a[1],y.b)]
        return []
    def fn(v,c,y):
        s=v.s;k=y.k;c=bare(c)
        n="through_"+v.named(c,y)+("_fixed" if k=="list" and re.search(r"\]$",c) else "")
        if k in("heap","val") and "vehicles::" in y.rec["q"]: n+="_of_map"
        if k in("list","pair","map","heap","val"):
            t=v.s.fl(y);i=2;m=n
            while v.who.setdefault(n,t)!=t: n=f"{m}_{i}";i+=1
        if n not in v.made:
            v.made[n]=1;keep=s.mod;s.mod="through";t=s.fl(y);s.rt("archive.x");s.rt("pairs.x");b=None
            if k=="list":
                z,q=v.parts(c,y)[0];one=v.through(z,q,"x[i]");one=f"x[i] = {one}" if v.value(q) else one
                if re.search(r"\]$",c): b=f"fn {n}(a: archive.Archive, x: {t}) {{\n\tfor i in 0..len(x) {{ {one} }}\n}}\n"
                else: b=f"fn {n}(a: archive.Archive, x: {t}) {{\n\tlet n = archive.count(a, len(x), 1)\n\tif !a.writing {{ while len(x)>0 {{ pop(x) }} }}\n\tfor i in 0..n {{\n\t\tif !a.ok {{ return }}\n\t\tif !a.writing {{ push(x, {s.zero(q)}) }}\n\t\t{one}\n\t}}\n}}\n"
            elif k=="pair":
                (c1,y1),(c2,y2)=v.parts(c,y);L=[]
                for f,cc,yy in(("a",c1,y1),("b",c2,y2)): one=v.through(cc,yy,"x."+f);L.append(f"\tx.{f} = {one}\n" if v.value(yy) else f"\t{one}\n")
                b=f"fn {n}(a: archive.Archive, x: {t}) {{\n"+"".join(L)+"}\n"
            elif k=="map":
                (c1,y1),(c2,y2)=v.parts(c,y);two=v.through(c2,y2,"x[k]");two=f"x[k] = {two}" if v.value(y2) else two
                got=v.through(c2,y2,"v");got=f"let read = {got}\n\t\tif !has(x, k) {{ x[k] = read }}" if v.value(y2) else f"{got}\n\t\tif !has(x, k) {{ x[k] = v }}"
                b=f"fn {n}(a: archive.Archive, x: {t}) {{\n\tif a.writing {{\n\t\tlet all = keys(x)\n\t\tsort(all)\n\t\tarchive.count(a, len(all), 1)\n\t\tfor k in all {{\n\t\t\t{v.through(c1,y1,'k')}\n\t\t\t{two}\n\t\t}}\n\t\treturn\n\t}}\n\tlet n = archive.count(a, 0, 1)\n\tfor k in keys(x) {{ remove(x, k) }}\n\tfor _ in 0..n {{\n\t\tif !a.ok {{ return }}\n\t\tlet k = {v.through(c1,y1,s.zero(y1))}\n\t\tlet v = {s.zero(y2)}\n\t\t{got}\n\t}}\n}}\n"
            elif k in("heap","val"):
                d=v.own.get(y.rec["q"])
                mine={"vehicles::VehicleOccupant":"io_occupant","vehicles::VehicleDrive":"io_drive","vehicles::RaceState":"io_race","lib::mechanics::RaceState":"io_course","projectile::State":"io_flight"}.get(y.rec["q"])
                if mine: b=f"fn {n}(a: archive.Archive, x: {t}) {{ {s.rt('persistence.'+mine)}(a, x) }}\n" if k=="heap" else f"fn {n}(a: archive.Archive, x: {t}) -> {t} = {s.rt('persistence.'+mine)}(a, x)\n"
                elif d is None: b=f"fn {n}(a: archive.Archive, x: {t}) {{ {s.bad('no io of '+str(y.rec['q'])).t} }}\n"
                else:
                    f=s.call_name(d)
                    b=f"fn {n}(a: archive.Archive, x: {t}) {{ {f}(a, x) }}\n" if k=="heap" else f"fn {n}(a: archive.Archive, x: {t}) -> {t} {{\n\tlet at = [x]\n\t{f}(a, at)\n\treturn at[0]\n}}\n"
            else: b=f"fn {n}(a: archive.Archive, x: {t}) {{ {s.bad('archive of '+str(y)).t} }}\n"
            s.out["through"].append(b);s.mod=keep
        s.uses[s.mod].add("through") if s.mod!="through" else None
        return n if s.mod=="through" else "through."+n
    def each(v,me,args):
        s=v.s
        for e in args:
            s.flush_pre();x=s.ex(e);c=v.c_of(e);y=x.y
            if y.k=="row": x=s.val(x);y=x.y
            s.flush_pre();t=v.through(c,y,x.t)
            t=re.sub(r"\(a, ",f"({me}, ",t,1) if me!="a" and t.count("(a, ")==1 else t.replace("(a, ",f"({me}, ")
            s.emit(f"{x.t} = {t}" if v.value(y) else t);s.flush_post()
