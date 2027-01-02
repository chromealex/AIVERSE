"""The state of a match as one list of numbers: game/crossing.fdg and crossing.h, field by field the same order."""
import re
from tw_types import *
from tast import *
class Glue:
    def __init__(g,s): g.s=s;g.f={};g.q=[];g.fd=[];g.cc=[];g.left=[];g.types=[];g.lastfs=()
    def name(g,y):
        s=g.s;k=y.k
        if k in("heap","val"): 
            if y.name=="pools.Entity": return "entity"
            if (y.name or "").startswith("vec.V"): return y.name[4:].lower()
            if y.name=="chance.Random": return "random"
            m,c,_,_=s.used_types[y.rec["q"]];return f"{m}_{snake(c).strip('_')}"
        if k=="enum": m,c,_,_=s.used_types[y.rec["q"]];return f"{m}_{snake(c).strip('_')}"
        if k in("list",): return "list_"+(y.item or g.name(y.a))
        if k=="ptr": return "maybe_"+g.name(y.a)
        if k=="opt": return "maybe_"+g.name(y.a)
        if k=="set": return "set_"+g.name(y.a)
        if k in("map","pair"): return f"{k}_{g.name(y.a)}_{g.name(y.b)}"
        return k
    def can(g,y):
        if y is None: return True
        if y.k in("fn","bad","ctx","pbox","row","void","box","pool","players"): return False
        if y.k in("heap","val") and y.name not in("pools.Entity","chance.Random") and not (y.name or "").startswith("vec.V"):
            if not y.rec or y.rec["q"] not in g.s.used_types: return False
            if g.s.t.file(y.rec).endswith((".cpp",".inc")): return False
        if y.k in("map","set") and y.a.k=="list": return False
        return g.can(y.a) and g.can(y.b)
    def fl(g,y): g.s.mod="crossing";return g.s.fl(y)
    def want(g,y):
        n=g.name(y)
        if n not in g.f: g.f[n]=y;g.q.append((n,y))
        return n
    def give(g,y,x):
        k=y.k;s=g.s;s.mod="crossing"
        if k=="long": return f"push(o, {x})"
        if k=="int": return f"push(o, {x})"
        if k=="u64": return f"push(o, unchecked(long({x})))"
        if k=="bool": return f"push(o, {x} ? 1 : 0)"
        if k=="num": s.rt("num.bits");return f"push(o, unchecked(long(num.bits({x}))))"
        if k in("f32","f64"): s.uses["crossing"].add("encoding");return f"push(o, unchecked(long(encoding.f64_bits(f64({x})))))"
        if k=="str": return f"give_str(o, {x})"
        if k=="json": s.uses["crossing"].update(("json_values","json_tree","pairs"));return f"give_json(o, {x})"
        if k=="enum": m,c,_,_=s.used_types[y.rec["q"]];s.uses["crossing"].add(m);return f"push(o, {m}.ordinal_{snake(c)}({x}))"
        return f"give_{g.want(y)}(o, {x})"
    def take(g,y):
        k=y.k;s=g.s;s.mod="crossing"
        if k=="long": return "next(r)"
        if k=="int": return "int(next(r))"
        if k=="u64": return "unchecked(u64(next(r)))"
        if k=="bool": return "next(r)!=0"
        if k=="num": s.rt("num.bits");return "num.of_bits(unchecked(u64(next(r))))"
        if k in("f32","f64"): s.uses["crossing"].add("encoding");v="encoding.f64_from_bits(unchecked(u64(next(r))))";return v if k=="f64" else f"f32({v})"
        if k=="str": return "take_str(r)"
        if k=="json": s.uses["crossing"].add("json_values");return "take_json(r)"
        if k=="enum": m,c,_,_=s.used_types[y.rec["q"]];s.uses["crossing"].add(m);return f"{m}.{snake(c)}_of(int(next(r)))"
        return f"take_{g.want(y)}(r)"
    def fill(g,y,at,ptr=None):
        """A statement that brings what lies at `at` up to date, the objects in it stay the same ones."""
        if y.k in("heap","list","map","set") or (y.k in("ptr","opt") and y.a.k in("heap","list","map","set")):
            n=g.want(y)
            if y.k in("ptr","opt"): return f"{at} = fill_{n}(r, {at})"
            if y.k=="heap" and g.name(y) in("random","entity","v2","v3"): return f"{at} = {g.take(y)}"
            return f"fill_{n}(r, {at})"
        return f"{at} = {g.take(y)}"
    def filler(g,n,y,fs=()):
        t=g.fl(y);k=y.k;d=lambda y:y.k in("heap","list","map","set") and not(y.k=="heap" and g.name(y) in("random","entity","v2","v3"))
        if k=="list":
            one=g.fill(y.a,"x[i]")
            return f"fn fill_{n}(r: Row, x: {t}) {{\n\tlet n = int(next(r))\n\twhile len(x)>n {{ pop(x) }}\n\tfor i in 0..len(x) {{ {one} }}\n\twhile len(x)<n {{ push(x, {g.take(y.a)}) }}\n}}\n"
        if k in("ptr","opt"): return f"fn fill_{n}(r: Row, x: {t}) -> {t} {{\n\tif next(r)==0 {{ return none }}\n\tif let v = x {{\n\t\t{g.fill(y.a,'v')}\n\t\treturn v\n\t}}\n\treturn {g.take(y.a)}\n}}\n" if d(y.a) else ""
        if k in("map","set"):
            e=y.a
            tk="unchecked(u64(next(r)))" if e.k=="val" else "next(r)" if e.k in("enum","num") else g.take(e)
            if k=="set": v="\t\tx[k] = true\n"
            elif d(y.b): v=f"\t\tif has(x, k) {{ {g.fill(y.b,'x[k]')} }} else {{\n\t\t\tlet v = {g.take(y.b)}\n\t\t\tx[k] = v\n\t\t}}\n"
            else: v=f"\t\tlet v = {g.take(y.b)}\n\t\tx[k] = v\n"
            kt=t[1:t.index(":")] if ":" in t else t
            return f"fn fill_{n}(r: Row, x: {t}) {{\n\tlet all: {t} = {{}}\n\tfor _ in 0..int(next(r)) {{\n\t\tlet k = {tk}\n\t\tall[k] = {'true' if k=='set' else 'NOTHING'}\n{v}\t}}\n\tfor k in keys(x) {{ if !has(all, k) {{ remove(x, k) }} }}\n}}\n".replace(f"let all: {t} = {{}}",f"let all: {{{g.key_of(t)}: bool}} = {{}}").replace("NOTHING","true")
        clear = "\tx.prepared = none\n" if n=="nav_mesh_mesh" else ""
        if k=="heap": return f"fn fill_{n}(r: Row, x: {t}) {{\n"+clear+("".join(f"\t{g.fill(fy,'x.'+f)}\n" for f,fy,_ in fs) or "\treturn\n")+"}\n"
        return ""
    def key_of(g,t):
        d=0
        for i,c in enumerate(t[1:],1):
            if c in "[{(": d+=1
            elif c in "]})": d-=1
            if c==":" and d==0: return t[1:i].strip()
        return t.strip("{}")
    def one(g,n,y):
        r=g.one_(n,y)
        return r+(g.filler(n,y,g.lastfs) if n not in("entity","random","v2","v3") else "")
    def one_(g,n,y):
        t=g.fl(y);k=y.k
        if n=="entity": return "fn take_entity(r: Row) -> pools.Entity = pools.unpacked(unchecked(u64(next(r))))\nfn give_entity(o: [long], x: pools.Entity) { push(o, unchecked(long(pools.packed(x)))) }\n"
        if n=="random": g.s.rt("chance.x");return "fn take_random(r: Row) -> chance.Random = chance.Random { state: [next(r), next(r)] }\nfn give_random(o: [long], x: chance.Random) {\n\tpush(o, x.state[0])\n\tpush(o, x.state[1])\n}\n"
        if n in("v2","v3"):
            c="xyz"[:int(n[1])];return f"fn take_{n}(r: Row) -> {t} = {t} {{ "+", ".join(f"{q}: num.of_bits(unchecked(u64(next(r))))" for q in c)+f" }}\nfn give_{n}(o: [long], x: {t}) {{\n"+"".join(f"\tpush(o, unchecked(long(num.bits(x.{q}))))\n" for q in c)+"}\n"
        if k=="list":
            read=g.take(y.a)
            body=f"\tlet out: {t} = []\n\tfor _ in 0..int(next(r)) {{ push(out, {read}) }}\n"
            if n in ("list_long","list_u32","list_int","list_u8","list_u64","list_num","list_i8","list_i16","list_u16","list_bool"):
                body="\tlet n = int(next(r))\n\tif n<=0 { return [] }\n\tlet w = r.w\n\tlet at = r.at\n\tassert n<=len(w)-at\n"
                if n=="list_long":
                    body+="\tlet out = w[at..at+n]\n"
                else:
                    zero={"list_num":"num.zero()","list_bool":"false"}.get(n,"0")
                    elem=read.replace("next(r)","w[at+i]")
                    body+=f"\tlet out: {t} = array(n, {zero})\n\tfor i in 0..n {{ out[i] = {elem} }}\n"
                body+="\tr.at = at+n\n"
            return f"fn take_{n}(r: Row) -> {t} {{\n{body}\treturn out\n}}\nfn give_{n}(o: [long], x: {t}) {{\n\tpush(o, len(x))\n\tfor a in x {{ {g.give(y.a,'a')} }}\n}}\n"
        if k in("ptr","opt"): return f"fn take_{n}(r: Row) -> {t} {{\n\tif next(r)==0 {{ return none }}\n\treturn {g.take(y.a)}\n}}\nfn give_{n}(o: [long], x: {t}) {{\n\tif let v = x {{\n\t\tpush(o, 1)\n\t\t{g.give(y.a,'v')}\n\t}} else {{\n\t\tpush(o, 0)\n\t}}\n}}\n"
        if k=="pair": return f"fn take_{n}(r: Row) -> {t} {{\n\tlet a = {g.take(y.a)}\n\tlet b = {g.take(y.b)}\n\treturn {t} {{ a: a, b: b }}\n}}\nfn give_{n}(o: [long], x: {t}) {{\n\t{g.give(y.a,'x.a')}\n\t{g.give(y.b,'x.b')}\n}}\n"
        if k in("map","set"):
            q=g.s.key(y.a);e=y.a
            if e.k=="val": tk="unchecked(u64(next(r)))";gv="push(o, unchecked(long(k)))"
            elif e.k in("enum","num"): tk="next(r)";gv="push(o, k)"
            else: tk=g.take(e);gv=g.give(e,"k")
            v=f"let v = {g.take(y.b)}\n\t\tout[k] = v" if k=="map" else "out[k] = true"
            gb="\t\t"+g.give(y.b,"x[k]")+"\n" if k=="map" else ""
            return f"fn take_{n}(r: Row) -> {t} {{\n\tlet out: {t} = {{}}\n\tfor _ in 0..int(next(r)) {{\n\t\tlet k = {tk}\n\t\t{v}\n\t}}\n\treturn out\n}}\nfn give_{n}(o: [long], x: {t}) {{\n\tlet all = keys(x)\n\tsort(all)\n\tpush(o, len(all))\n\tfor k in all {{\n\t\t{gv}\n{gb}\t}}\n}}\n"
        m,c,r,kk=g.s.used_types[y.rec["q"]];s=g.s;s.T.ns=(r.get("scope") or "").split("::~")[0];s.T.here={};fs=[];rest=[]
        for f in s.fields_of(r):
            fy=s.T.of(f["type"])
            if g.can(fy) and 'void *' not in (f['type'][1] or f['type'][0]) and (y.rec["q"],f["name"]) not in SKIPF: fs.append((snake(f["name"]),fy,f["name"]))
            else: g.left.append((y.rec["q"],f["name"],str(fy)));rest.append((snake(f["name"]),s.zero(fy)))
        if n=="nav_mesh_mesh": rest.append(("prepared","none"))
        g.types.append((r,[f for _,_,f in fs]));g.lastfs=fs
        s.uses["crossing"].add(m);b=snake(c).rstrip("_")
        a="".join(f"\t{g.give(fy,'x.'+f)}\n" for f,fy,_ in fs) or "\treturn\n"
        if True: tk="".join(f"\tlet a{i} = {g.take(fy)}\n" for i,(f,fy,_) in enumerate(fs));return f"fn take_{n}(r: Row) -> {t} {{\n{tk}\treturn {t} {{ "+", ".join(f"{f}: a{i}" for i,(f,_,_) in enumerate(fs))+("".join(", "*(i>0 or bool(fs))+f"{f}: {z}" for i,(f,z) in enumerate(rest)))+f" }}\n}}\nfn give_{n}(o: [long], x: {t}) {{\n{a}}}\n"
        return f"fn take_{n}(r: Row) -> {t} {{\n\tlet x = {m}.new_{b}()\n"+"".join(f"\tx.{f} = {g.take(fy)}\n" for f,fy,_ in fs)+f"\treturn x\n}}\nfn give_{n}(o: [long], x: {t}) {{\n{a}}}\n"
    def made(g):
        s=g.s;pools=sorted((n,q) for q,n in s.pools.items());res=[(s.resname(q),q,y) for q,y in s.restype.items()];s.uses["crossing"]|={"pools","game"}
        res=sorted({r[0]:r for r in res if g.can(r[2]) and r[1]!="SideRoster" or g.left.append(("resource",r[1],str(r[2])))}.values())
        L=["\tg.living = pools.Living { gens: halves_of(take_list_long(r)), alive: bytes_of(take_list_long(r)), free: halves_of(take_list_long(r)), later: take_list_entity(r) }","\tg.casting = pools.Living { gens: halves_of(take_list_long(r)), alive: bytes_of(take_list_long(r)), free: halves_of(take_list_long(r)), later: take_list_entity(r) }","\tg.tick = next(r)","\tg.tick_rate = next(r)","\tg.restored = next(r)","\tg.dt = num.of_bits(unchecked(u64(next(r))))","\tg.chance = take_random(r)"]
        S=["\tgive_list_long(o, map(g.living.gens, x => long(x)))","\tgive_list_long(o, map(g.living.alive, x => long(x)))","\tgive_list_long(o, map(g.living.free, x => long(x)))","\tgive_list_entity(o, g.living.later)","\tgive_list_long(o, map(g.casting.gens, x => long(x)))","\tgive_list_long(o, map(g.casting.alive, x => long(x)))","\tgive_list_long(o, map(g.casting.free, x => long(x)))","\tgive_list_entity(o, g.casting.later)","\tpush(o, g.tick)","\tpush(o, g.tick_rate)","\tpush(o, g.restored)","\tpush(o, unchecked(long(num.bits(g.dt))))","\tgive_random(o, g.chance)"]
        LONG=Ty("long");E=Ty("val",name="pools.Entity",rec=s.t.records.get("Entity"))
        g.want(Ty("list",a=LONG));g.want(Ty("list",a=E,name="x"));g.want(s.T.of(("nemi::Random",None)))
        ev=s.T.of(("nemi::SimEvent",None));L.append("\tg.events = take_"+g.want(Ty("list",a=ev))+"(r)");S.append("\tgive_"+g.want(Ty("list",a=ev))+"(o, g.events)")
        s.uses["crossing"].add("sides");L.append("\tg.side_roster = sides.Roster { by_slot: take_list_entity(r) }");S.append("\tgive_list_entity(o, g.side_roster.by_slot)")
        CUT="\tpush(cuts, len(o))";S[8:8]=[CUT];S[4:4]=[CUT];S[0:0]=[CUT]
        g.pools=[]
        for n,q in pools:
            r=s.t.records.get(q) or s.T.rec(q);y=Ty(s.T.struct_kind(r),r,name=r["name"])
            if not g.can(y) or q.split('::')[-1]=='VisionCache': g.left.append(("pool",q,str(y)));continue
            z=g.want(y);g.pools.append((n,q))
            L.append(f"\ttake_pool(r, g.{n}, r => take_{z}(r))");S.append(CUT);S.append(f"\tgive_pool(o, g.{n}, (o, x) => give_{z}(o, x))")
        g.res=[]
        for n,q,y in res:
            if q.split('::')[-1] in ('VisionCache','CoreScratch'): continue
            L.append(f"\tg.{n} = {g.take(Ty('ptr',y.rec,a=y))}");S.append(CUT);S.append("\t"+g.give(Ty("ptr",y.rec,a=y),"g."+n));g.res.append((n,q))
        F=["\tfill_list_long_u32(r, g.living.gens)","\tfill_bytes(r, g.living.alive)","\tfill_list_long_u32(r, g.living.free)","\tfill_list_entity(r, g.living.later)","\tfill_list_long_u32(r, g.casting.gens)","\tfill_bytes(r, g.casting.alive)","\tfill_list_long_u32(r, g.casting.free)","\tfill_list_entity(r, g.casting.later)","\tg.tick = next(r)","\tg.tick_rate = next(r)","\tg.restored = next(r)","\tg.dt = num.of_bits(unchecked(u64(next(r))))","\tg.chance.state[0] = next(r)","\tg.chance.state[1] = next(r)","\tfill_"+g.want(Ty("list",a=ev))+"(r, g.events)","\tfill_list_entity(r, g.side_roster.by_slot)"]
        for n,q in g.pools:
            y=Ty(s.T.struct_kind(s.t.records.get(q) or s.T.rec(q)),s.t.records.get(q) or s.T.rec(q),name=(s.t.records.get(q) or s.T.rec(q))["name"]);z=g.want(y)
            how=g.fill(y,'x[i]')
            if how.startswith("x[i] = "): how=f"put_at(x, i, {how[7:]})"
            F.append(f"\tfill_pool(r, g.{n}, r => take_{z}(r), (r, x, i) => {how})")
        rt={n:y for n,q,y in res}
        for n,q in g.res: F.append("\t"+g.fill(Ty("ptr",rt[n].rec,a=rt[n]),"g."+n))
        g.core=[]
        for k,y in sorted(s.core.items()):
            if k in("compute","compute_device","native","script","systems","path_batch","vision_token"): continue
            if not s.said(y): continue
            if not g.can(y): g.left.append(("core",k,str(y)));continue
            if k in("async_device","async_stats","orca_gpu"): continue
            F.append("\t"+g.fill(y,"g.core."+k));L.append(f"\tg.core.{k} = {g.take(y)}");S.append(CUT);S.append("\t"+g.give(y,"g.core."+k));g.core.append(k)
        body=[];i=0
        while g.q: n,y=g.q.pop(0);body.append(g.one(n,y))
        head='''// The state of a match to and from C++, as one list of numbers. Made by the translator.
struct Row { w: [long], at: int }

fn next(r: Row) -> long {
	r.at += 1
	return r.w[r.at-1]
}

fn take_str(r: Row) -> str {
	let n = int(next(r))
	let b: [u8] = array(n, 0)
	for i in 0..(n+7)/8 {
		let v = unchecked(u64(next(r)))
		for k in 0..min(8, n-8*i) { b[8*i+k] = int(v>>8*k&255) }
	}
	return str(b)
}

fn give_str(o: [long], x: str) {
	push(o, len(x))
	for i in 0..(len(x)+7)/8 {
		var v: u64 = 0
		for k in 0..min(8, len(x)-8*i) { v = v|u64(x[8*i+k])<<8*k }
		push(o, unchecked(long(v)))
	}
}

// MatchCrossing.cpp lends an aligned Json address, never -1. Only a
// standalone match owns trees. Its internal moments must carry the data
// because there is no native object to refer back to on rollback.
fn give_json(o: [long], j: json_values.Json) {
	if j.at!=0||j.tree.kind==json_tree.NOTHING { push(o, j.at); return }
	push(o, -1)
	give_str(o, json_tree.write(j.tree))
}

fn take_json(r: Row) -> json_values.Json {
	let at = next(r)
	if at!=-1 { return json_values.at_address(at) }
	if let tree = json_tree.read(take_str(r)) { return json_values.of_tree(tree) }
	pairs.stop("invalid JSON in match snapshot")
	return json_values.new_json()
}

fn bytes_of(a: [long]) -> [u8] {
	let out: [u8] = []
	for x in a { push(out, int(x)) }
	return out
}

fn halves_of(a: [long]) -> [u32] {
	let out: [u32] = []
	for x in a { push(out, x) }
	return out
}

fn take_pool[T](r: Row, p: pools.Pool[T], one: fn(Row) -> T) {
	let n = int(next(r))
	p.owner = []
	p.data = []
	p.slot = []
	p.neutral = []
	for i in 0..n {
		let e = take_entity(r)
		push(p.owner, e)
		while len(p.slot)<=e.index { push(p.slot, -1) }
		p.slot[int(e.index)] = i
		push(p.data, one(r))
	}
	if next(r)!=0 { push(p.neutral, one(r)) }
}

fn fill_list_long_u32(r: Row, x: [u32]) {
	let n = int(next(r))
	while len(x)>n { pop(x) }
	for i in 0..len(x) { x[i] = next(r) }
	while len(x)<n { push(x, next(r)) }
}

fn put_at[T](x: [T], i: int, v: T) { x[i] = v }

fn fill_bytes(r: Row, x: [u8]) {
	let n = int(next(r))
	while len(x)>n { pop(x) }
	for i in 0..len(x) { x[i] = int(next(r)) }
	while len(x)<n { push(x, int(next(r))) }
}

fn fill_pool[T](r: Row, p: pools.Pool[T], one: fn(Row) -> T, same: fn(Row, [T], int)) {
	let n = int(next(r))
	assert n>=0
	for i in 0..n {
		let e = take_entity(r)
		if i<len(p.owner)&&p.owner[i]==e {
			same(r, p.data, i)
			continue
		}
		// The unfinished suffix still owns every displaced component.
		// Reuse a row by index, but reuse its value only for the same generation.
		while len(p.slot)<=e.index { push(p.slot, -1) }
		let was = p.slot[int(e.index)]
		if was<0 {
			if i==len(p.owner) {
				push(p.owner, e)
				push(p.data, one(r))
			} else {
				let displaced = p.owner[i]
				let value = p.data[i]
				p.slot[int(displaced.index)] = len(p.owner)
				push(p.owner, displaced)
				push(p.data, value)
				p.owner[i] = e
				p.data[i] = one(r)
			}
		} else {
			let reuse = p.owner[was].gen==e.gen
			if was!=i {
				let value = p.data[was]
				p.owner[was] = p.owner[i]
				p.slot[int(p.owner[was].index)] = was
				p.data[was] = p.data[i]
				p.data[i] = value
			}
			p.owner[i] = e
			if reuse { same(r, p.data, i) }
			else { p.data[i] = one(r) }
		}
		p.slot[int(e.index)] = i
	}
	while len(p.owner)>n {
		p.slot[int(p.owner[len(p.owner)-1].index)] = -1
		pop(p.owner)
		pop(p.data)
	}
	if next(r)==0 { while len(p.neutral)>0 { pop(p.neutral) } }
	else if len(p.neutral)>0 { same(r, p.neutral, 0) }
	else { push(p.neutral, one(r)) }
}

fn give_pool[T](o: [long], p: pools.Pool[T], one: fn([long], T)) {
	push(o, len(p.owner))
	for i in 0..len(p.owner) {
		give_entity(o, p.owner[i])
		one(o, p.data[i])
	}
	push(o, len(p.neutral))
	if len(p.neutral)>0 { one(o, p.neutral[0]) }
}

'''
        return head+"\n".join(body)+"\nfn load(g: game.Game, r: Row) {\n"+"\n".join(L)+"\n}\n\n// The same into a match that is at work: who holds an object of it still holds the right one.\nfn refresh(g: game.Game, r: Row) {\n"+"\n".join(F)+"\n}\n\nfn save(g: game.Game, o: [long], cuts: [long]) {\n"+"\n".join(S)+"\n}\n"
SKIPF={("game::GameState","visionToken"),("nemi::game::GameState","visionToken"),("game::MapGrid","search_"),("nemi::MapGrid","search_"),("nemi::game::MapGrid","search_"),("MapGrid","search_")}
SKIPP={"game::VisionCache","game::CoreScratch","CoreScratch"}
CORE={"ai_kind":"aiKind_","compute":"compute_","generic_separation":"genericSeparation_"}
def header(g):
    s=g.s;H=[];D=[];bad=[];TD=[];TH=[]
    def cpp(r):
        q=r.get("q","");f=s.t.file(r)
        return None if f.endswith((".cpp",".inc")) else "nemi::"+re.sub(r"(?<![\w:])MapPath(Key|Job)\b",r"nemi::game::MapPath\1",re.sub(r"(?<![\w:])vector<","std::vector<",q))
    for r,fs in g.types:
        n=cpp(r)
        if n is None: bad.append(r["q"]);continue
        D.append(f"inline void give(Out& o, const {n}& x);")
        H.append(f"inline void give(Out& o, const {n}& x) {{\n"+"".join(f'    field(o, "{f}", x.{f});\n' for f in fs)+"}")
        TD.append(f"inline void take(In& i, {n}& x);")
        TH.append(f"inline void take(In& i, {n}& x) {{\n"+"".join(f'    get(i, x.{f});\n' for f in fs)+"}")
    P=["inline void state(Out& o, nemi::Simulation& sim) {","    nemi::World& w = sim.world();","    o.cut(); living(o, w);","    nemi::World none_cast; const auto* casts_ = w.resourceConst<nemi::game::EncounterCasts>();","    const nemi::World& cw = casts_ ? casts_->world : none_cast;","    o.cut(); living(o, cw);","    o.cut(); head(o, sim);"]
    Q=["inline void takeState(In& i, nemi::Simulation& sim) {","    nemi::World& w = sim.world();","    if (i.changed()) takeLiving(i, w);","    nemi::World none_cast; auto* casts_ = w.resource<nemi::game::EncounterCasts>();","    nemi::World& cw = casts_ ? casts_->world : none_cast;","    if (i.changed()) takeLiving(i, cw);","    if (i.changed()) takeHead(i, sim);"]
    for n,q in g.pools:
        r=s.t.records.get(q) or s.T.rec(q);c=cpp(r)
        Q.append(f'    if (i.changed()) takePool<{c}>(i, {"cw" if n=="enc_cast" else "w"});' if c else "    i.changed();")
        P.append(f'    o.cut(); pool<{c}>(o, "{n}", {"cw" if n=="enc_cast" else "w"});' if c else f'    o.cut(); none(o, 2); // {q}')
    for n,q in g.res:
        r=s.t.records.get(q) or s.T.rec(q);c=cpp(r)
        Q.append(f"    if (i.changed()) takeSingle<{c}>(i, w);" if c else "    i.changed();")
        P.append(f'    o.cut(); single<{c}>(o, "{n}", w);' if c else f'    o.cut(); none(o, 1); // {q}')
    for k in g.core: P.append(f'    o.cut(); core_{k}(o, sim);');Q.append(f"    if (i.changed()) takeCore_{k}(i, sim);")
    P.append("}");Q.append("}")
    inc=sorted({s.t.file(r).split("AIVERSE/")[-1] for r,_ in g.types if cpp(r)})
    return '#include "engine/game/GameCore.h"\n'+"\n".join(f'#include "{i}"' for i in inc if i.startswith("engine/"))+'\n#include "crossing_base.h"\n'+"\n".join(D)+'\n#include "crossing_core.h"\n'+"\n".join(H)+"\n"+"\n".join(P)+"\n#include \"crossing_take_base.h\"\n"+"\n".join(TD)+"\n#include \"crossing_take.h\"\n"+"\n".join(TH)+"\n"+"\n".join(Q)+"\n",bad
