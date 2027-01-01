#!/usr/bin/env python3
"""Turns plain C++ (algorithms, structs, vectors) into Fledge, from clang's syntax tree. What it does not know becomes `TODO(...)`.
translate.py CONFIG.json: {"source": header, "include": [dirs], "filter": namespace, "out": file, "take": [names], "skip": [], "rename": {}, "types": {}, "uses": [], "uint": "int", "extern": {name: fledge name}}"""
import json, re, struct, subprocess, sys, tempfile
sys.setrecursionlimit(200000)
KEY = set("as assert break const continue defer else enum extern false fn for if impl in interface let map match none parallel return spawn str struct test true type unchecked use value var while int long f32 f64 bool u8 u16 u32 u64 i8 i16 len push pop insert remove array slice chr split join find contains replace trim upper lower abs min max sum sqrt floor range sort reverse unique copy hash args print filter any all count get has keys fail float double ok".split())
MATH = {"sin", "cos", "tan", "asin", "acos", "atan", "atan2", "pow", "ceil", "exp", "log", "hypot", "tanh", "cbrt"}
SKIPC = {"ImplicitCastExpr", "ExprWithCleanups", "MaterializeTemporaryExpr", "CXXBindTemporaryExpr", "ConstantExpr", "ParenExpr", "SubstNonTypeTemplateParmExpr"}

def snake(s):
    s = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", s)
    s = re.sub(r"([A-Z]+)([A-Z][a-z])", r"\1_\2", s).lower().strip("_") or "x"
    return s + "_" if s in KEY else s
def kids(n): return [c for c in n.get("inner", []) if c and c.get("kind")]
def strip(n):
    while n and n["kind"] in SKIPC and kids(n): n = kids(n)[0]
    return n
def walk(n):
    yield n
    for c in n.get("inner", []):
        if c: yield from walk(c)
def split_args(s):
    out, d, cur = [], 0, ""
    for ch in s:
        if ch in "<(": d += 1
        if ch in ">)": d -= 1
        if ch == "," and d == 0: out.append(cur.strip()); cur = ""
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out

class Tr:
    def __init__(self, cfg):
        self.cfg = cfg; self.decls = {}; self.records = {}; self.enums = {}; self.funcs = {}; self.btypes = {}; self.nullable = set(); self.aliases = {}; self.methods = {}; self.out = []; self.todo = 0
        self.need_copy = set(); self.need_same = set(); self.need_new = set(); self.owner = {}; self.file_of = {}; self.pending = []; self.names = {}; self.lifted = set(); self.used_structs = []; self.lambda_of = {}; self.src = {}
        self.uint = cfg.get("uint", "int"); self.u64 = cfg.get("u64", "int"); self.boxed = set(); self.subst = {}; self.lams = {}; self.math = False; self.parent = {}; self.used_names = {}; self.ref_scalar = {}
        self.load()
    def load(self):
        c = self.cfg
        tmp = tempfile.mkdtemp(); main = tmp + "/in.cpp"; open(main, "w").write("".join(f'#include "{s}"\n' for s in ([c["source"]] if isinstance(c["source"], str) else c["source"])))
        cmd = ["clang++", "-std=c++20", "-fsyntax-only", "-w"] + ["-I" + i for i in c["include"]] + ["-Xclang", "-ast-dump=json", "-Xclang", "-ast-dump-filter=" + c["filter"], main]
        text = subprocess.run(cmd, capture_output=True, text=True).stdout
        d = json.JSONDecoder(); i = 0; self.tops = []
        while i < len(text):
            while i < len(text) and text[i].isspace(): i += 1
            if i >= len(text): break
            o, i = d.raw_decode(text, i); self.tops.append(o)
        self.cur_file = None
        for t in self.tops: self.index(t, None, "")
    def index(self, n, parent, scope):
        loc = n.get("loc", {}); loc = loc.get("expansionLoc", loc)
        for l in (loc, n.get("range", {}).get("begin", {})):
            if "file" in l: self.cur_file = l["file"]
        k = n.get("kind")
        if "id" in n and k and k.endswith("Decl"):
            self.decls.setdefault(n["id"], n); self.file_of[n["id"]] = self.cur_file; self.parent[n["id"]] = parent
        if k == "CXXRecordDecl" and n.get("completeDefinition") and n.get("name"):
            q = scope + n["name"]; n["q"] = q
            self.records.setdefault(n["name"], n); self.records.setdefault(q, n)
        if k == "EnumDecl" and n.get("name"): n["q"] = scope + n["name"]; self.enums.setdefault(n["name"], n); self.enums.setdefault(scope + n["name"], n)
        if k == "EnumConstantDecl": n["enum"] = parent
        if k in ("TypeAliasDecl", "TypedefDecl") and n.get("name"): self.aliases.setdefault(n["name"], n["type"].get("desugaredQualType") or n["type"]["qualType"])
        if k in ("FunctionDecl", "CXXMethodDecl", "CXXConstructorDecl", "CXXConversionDecl") and any(c.get("kind") == "CompoundStmt" for c in kids(n)):
            n["scope"] = scope; self.funcs.setdefault(n.get("name"), []).append(n)
        s2 = scope + n["name"] + "::" if k == "CXXRecordDecl" and n.get("name") else scope
        for c in n.get("inner", []):
            if c: self.index(c, n, s2)
    # ---- types
    def cty(self, t):
        if isinstance(t, dict): t = t.get("desugaredQualType") or t["qualType"]
        t = t.replace("nemi::lib::systems::", "").replace("buildingStyleDetail::", "")
        for a, b in self.cfg.get("strip", {}).items(): t = t.replace(a, b)
        t = re.sub(r"\b(const|struct|class|enum|volatile|typename|inline)\b ?", "", t).strip()
        while t.endswith("&") or t.endswith("*"): t = t[:-1].strip()
        return t
    def ty(self, t):
        q = t if isinstance(t, str) else t.get("desugaredQualType") or t["qualType"]
        if re.fullmatch(r"(const )?char ?\*( ?const)?&?", q.strip()): return "str"
        t = self.cty(t)
        if re.match(r"(std::)?(__cxx11::)?basic_string<char\b", t): return "str"
        if t in self.cfg.get("types", {}): return self.cfg["types"][t]
        if t.split("::")[-1] in self.cfg.get("types", {}): return self.cfg["types"][t.split("::")[-1]]
        b = {"float": "f32", "double": "f64", "int": "int", "bool": "bool", "short": "int", "long": "long", "long long": "long", "unsigned long": self.u64, "unsigned long long": self.u64, "unsigned int": self.uint, "unsigned char": "int", "unsigned short": "int", "signed char": "int", "char": "int", "int32_t": "int", "uint32_t": self.uint, "int64_t": "long", "uint64_t": "u64", "size_t": "int", "std::size_t": "int", "uint8_t": "int", "uint16_t": "int", "int8_t": "int", "int16_t": "int", "std::string": "str", "std::string_view": "str", "std::basic_string<char>": "str", "std::basic_string<char, std::char_traits<char>, std::allocator<char>>": "str", "std::basic_string_view<char>": "str", "std::uint32_t": self.uint, "std::int32_t": "int", "std::uint64_t": "u64", "std::int64_t": "long", "std::uint8_t": "int", "void": ""}
        if t in b: return b[t]
        m = re.match(r"(?:std::)?(\w+)<(.*)>$", t)
        if m:
            a = split_args(m[2]); k = m[1]
            if k in ("vector", "span", "initializer_list", "deque", "__vector_base"): return "[" + self.item(a[0]) + "]"
            if k == "array":
                e = self.ty(a[0]); n = re.match(r"\d+", a[1])[0]
                if e == "f32" and n in "234": return "vec" + n
                return "[" + self.item(a[0]) + "]"
            if k == "pair":
                x, y = self.ty(a[0]), self.ty(a[1])
                if x == y == "f32": return "vec2"
                return self.pair(x, y)
            if k == "optional": return self.ty(a[0]) + "?"
            if k in ("map", "unordered_map"): return "{" + self.ty(a[0]) + ": " + self.ty(a[1]) + "}"
            if k in ("set", "unordered_set"): return "{" + self.ty(a[0]) + ": bool}"
            if k in ("unique_ptr", "shared_ptr"): return self.ty(a[0])
        m = re.match(r"(.*?) ?\[(\d+)\]$", t)
        if m: return "vec" + m[2] if m[1] == "float" and m[2] in ("2", "3", "4") else "[" + self.item(m[1]) + "]"
        n = t.split("::")[-1]
        for q in (t, n):
            if q in self.records: return self.sname(self.records[q])
            if q in self.enums: return self.ename(self.enums[q])
        if n in self.aliases and self.aliases[n] != t: return self.ty(self.aliases[n])
        if t in self.lambda_of: return self.lambda_of[t]
        if "lambda" in t: return "LAMBDA"
        self.todo += 1; return "TODO_" + re.sub(r"\W+", "_", t)
    def pair(self, x, y):
        name = "Pair" + "".join(re.sub(r"\W", "", p).capitalize() for p in (x, y)); self.pairs = getattr(self, "pairs", {}); self.pairs[name] = (x, y); return name
    def item(self, t):
        if self.ty_quiet(t) == "str": return "str"
        c = self.cty(t)
        return {"unsigned int": "u32", "uint32_t": "u32", "unsigned char": "u8", "uint8_t": "u8", "unsigned short": "u16", "uint16_t": "u16", "short": "i16", "signed char": "i8"}.get(c) or self.ty(t)
    def sname(self, r):
        n = self.cfg.get("rename", {}).get(r["q"], self.cfg.get("rename", {}).get(r["name"], r["name"]))
        if r not in self.used_structs and r["name"] not in self.cfg.get("given", []) and n not in self.cfg.get("given", []): self.used_structs.append(r)
        return n
    def fields(self, r):
        out = []
        for b in r.get("bases", []):
            q = self.cty(b["type"])
            if q in self.records: out += self.fields(self.records[q])
        return out + [f for f in kids(r) if f["kind"] == "FieldDecl"]
    def is_value(self, f):
        if f in ("f32", "f64", "int", "long", "u64", "bool", "vec2", "vec3", "vec4", "str", "u32", "u8") or f.startswith("Pair"): return True
        if f.startswith("[") or f.startswith("{") or f.endswith("?"): return False
        if f in self.enum_names(): return True
        for r in self.records.values():
            if self.cfg.get("rename", {}).get(r["name"], r["name"]) == f: return self.rec_value(r)
        return f in self.cfg.get("values", [])
    def ename(self, e):
        rn = self.cfg.get("rename", {}); return rn.get(e["q"]) or rn.get(e["name"]) or (e["name"] if len({x["q"] for x in self.enums.values() if x["name"] == e["name"]}) == 1 else e["q"].replace("::", ""))
    def enum_names(self): return {self.ename(e) for e in self.enums.values()}
    def rec_value(self, r):
        if "val" in r: return r["val"]
        r["val"] = True
        fs = self.fields(r); size = 0
        for f in fs:
            t = self.ty_quiet(f["type"])
            if t == "str" or not self.is_value(t): r["val"] = False; return False
            size += {"vec3": 3, "vec4": 4, "vec2": 2}.get(t, 1)
        r["val"] = size <= self.cfg.get("value_size", 14) and r["name"] not in self.cfg.get("heap", []); return r["val"]
    def ty_quiet(self, t):
        u, td = list(self.used_structs), self.todo; x = self.ty(t); self.used_structs, self.todo = u, td; return x
    def zero_of(self, q):
        t = self.ty(q); c = self.cty(q); m = re.match(r"(?:std::)?array<(.*), (\d+)>$", c) or re.match(r"(.*?) ?\[(\d+)\]$", c)
        if not m or not t.startswith("["): return self.zero(t)
        i = self.zero_of({"qualType": m[1]}); return f"array({m[2]}, {i})" if self.is_value(t[1:-1]) or t[1:-1] in ("u8", "u16", "u32") else "[" + ", ".join([i] * int(m[2])) + "]"
    def zero(self, t):
        if t in ("f32", "f64"): return "0.0"
        if t in ("int", "long", "u64", "u32", "u8"): return "0"
        if t == "bool": return "false"
        if t == "str": return '""'
        if t.startswith("["): return "[]"
        if t.startswith("{"): return "{}"
        if t.endswith("?"): return "none"
        if t.startswith("vec"): return t + "(" + ", ".join(["0.0"] * int(t[3])) + ")"
        if t in self.enum_names():
            e = next(e for q, e in self.enums.items() if self.ename(e) == t); return t + "." + next(c["name"] for c in kids(e) if c["kind"] == "EnumConstantDecl")
        if t.startswith("Pair"): x, y = self.pairs[t]; return f"{t} {{ a: {self.zero(x)}, b: {self.zero(y)} }}"
        self.need_new.add(t); return "new_" + snake(t) + "()"
    # ---- names
    def nm(self, d):
        i = d["id"]
        if i in self.subst: return self.subst[i]
        if i not in self.names: self.names[i] = self.free(snake(d.get("name", "x")))
        return self.names[i]
    def free(self, n):
        bad = self.cfg.get("avoid", [])
        while n in bad or n in self.fn_names: n += "_"
        return n
    def ref(self, n):
        d = n["referencedDecl"]; i = d["id"]
        if d["kind"] == "EnumConstantDecl":
            e = self.decls.get(i, {}).get("enum") ; t = self.cty(d["type"]).split("::")[-1]
            return (self.ename(e) if e else self.cfg.get("rename", {}).get(t, t)) + "." + d["name"]
        if i in self.lams: return self.lam_value(i)
        if d["kind"] in ("FunctionDecl", "CXXMethodDecl"): return self.fname(self.decls.get(i, d))
        dd = self.decls.get(i, d)
        if d["kind"] == "VarDecl" and i not in self.local and i in self.decls: return self.glob(dd)
        s = self.nm(dd)
        return s + "[0]" if i in self.boxed else s
    def glob(self, d):
        n = snake(d["name"]).upper()
        if n not in self.globals:
            self.globals[n] = ""; b = (dict(self.names), self.boxed); init = [c for c in kids(d)]
            t = self.ty(d["type"]); e = self.ex(init[-1]) if init else self.zero(t)
            self.globals[n] = f"const {n}: {t} = {e}" if not t.startswith(("[", "vec")) else f"let {n}: {t} = {e}"
        return n
    def fname(self, d):
        n = d.get("name", "?"); r = self.cfg.get("extern", {}); own = self.parent.get(d["id"]); cls = own["name"] if own and own.get("kind") == "CXXRecordDecl" and own.get("name") else None
        for q in ([cls + "::" + n] if cls else []) + [n]:
            if q in r: return r[q]
        if d["id"] in self.fids: return self.fids[d["id"]]
        base = snake(n)
        if cls and (base in self.fn_names or base in KEY or n in self.funcs and len({f.get("previousDecl", f["id"]) for f in self.funcs[n]}) > 1): base = snake(cls) + "_" + snake(n).rstrip("_")
        k = base; c = 2
        while k in self.fn_names: k = f"{base}{c}"; c += 1
        self.fn_names.add(k); self.fids[d["id"]] = k; return k
    # ---- expressions
    def bad(self, why, n=None):
        self.todo += 1; return f"TODO({why})"
    def lit(self, n):
        n = strip(n); k = n["kind"]
        if k in ("FloatingLiteral", "IntegerLiteral"): return True
        if k in ("UnaryOperator", "BinaryOperator"): return all(self.lit(c) for c in kids(n))
        if k == "ConditionalOperator": return self.lit(kids(n)[1]) and self.lit(kids(n)[2])
        if k == "CXXDefaultArgExpr": return True
        if k == "CallExpr" and self.std_name(n) in ("max", "min", "clamp"): return all(self.lit(c) for c in kids(n)[1:])
        return False
    def fl(self, v):
        v = str(v).rstrip("fFlL")
        x = float(v); s = repr(x)
        return s if "." in s or "e" in s or "inf" in s else s + ".0"
    def srctext(self, n):
        r = n["range"]; b, e = r["begin"], r["end"]; b = b.get("spellingLoc", b); e = e.get("spellingLoc", e)
        t = self.text; return t[b["offset"]:e["offset"] + e.get("tokLen", 0)].decode(errors="replace")
    def ex(self, n):
        n0 = n; k = n["kind"]; f = getattr(self, "x_" + k, None)
        if f: return f(n)
        c = kids(n)
        if k == "CXXStdInitializerListExpr" and c:
            i = strip(c[0]); m = re.match(r"float ?\[(\d)\]$", self.cty(i["type"]))
            if i["kind"] == "InitListExpr" and m and m[1] in "234":
                e = [self.ex(x) for x in kids(i)]
                if len(kids(i)) and self.lit(kids(i)[0]) and not e[0].startswith("f32("): e[0] = f"f32({e[0]})"
                return "[" + ", ".join(e) + "]"
        if k in SKIPC or k in ("CXXStdInitializerListExpr", "OpaqueValueExpr", "CXXRewrittenBinaryOperator"): return self.ex(c[0]) if c else self.bad(k)
        return self.bad(k)
    def x_CXXRewrittenBinaryOperator(self, n): return self.ex(kids(n)[0])
    def x_ParenExpr(self, n):
        s = self.ex(kids(n)[0]); i = strip(kids(n)[0])
        return s if i["kind"] in ("DeclRefExpr", "MemberExpr", "CallExpr", "CXXMemberCallExpr", "FloatingLiteral", "IntegerLiteral") else "(" + s + ")"
    def x_ImplicitCastExpr(self, n):
        c = kids(n)[0]; k = n.get("castKind"); s = strip(c)
        if k in ("IntegralToFloating", "FloatingCast", "FloatingToIntegral", "IntegralCast"):
            t = self.ty(n["type"]); u = self.ty(c["type"])
            if s["kind"] in ("IntegerLiteral", "FloatingLiteral") and t in ("f32", "f64"):
                v = float(str(s["value"]).rstrip("fF"));
                return self.fl(self.short(s) if s["kind"] == "FloatingLiteral" else s["value"])
            e = self.ex(c)
            if t == u or t in ("u8",): return e
            if self.lit(c) and t in ("int", "long", "u64") and u in ("int", "long", "u64"): return e
            if s["kind"] == "CharacterLiteral": return e
            if u in self.enum_names(): return self.ordinal(u, e)
            return f"{t}({e})"
        if k == "IntegralToBoolean" or k == "FloatingToBoolean": return self.wrap(self.ex(c)) + ("!=0" if k[0] == "I" else "!=0.0")
        if k == "PointerToBoolean": return self.wrap(self.ex(c)) + "!=none"
        return self.ex(c)
    def ordinal(self, u, e): return f"{self.enum_mod()}ordinal_{snake(u)}({e})"
    def enum_mod(self): return ""
    def wrap(self, s): return s if re.match(r"^[\w.\[\]]+$", s) or re.match(r"^\w[\w.]*\([^()]*\)$", s) else "(" + s + ")"
    def cast(self, n):
        c = kids(n)[-1]; t = self.ty(n["type"]); inner = c
        if n.get("castKind") in ("NoOp", "ConstructorConversion", "UserDefinedConversion") or t == "": return self.ex(c)
        s = strip(c); u = self.ty(s["type"]) if "type" in s else t
        if s["kind"] in ("IntegerLiteral", "FloatingLiteral") and t in ("f32", "f64"): return f"{t}({self.fl(self.short(s) if s['kind'] == 'FloatingLiteral' else s['value'])})"
        e = self.ex(s if s["kind"] != "ParenExpr" else c)
        if t in self.enum_names(): return f"{snake(t)}_of({e})"
        if u in self.enum_names(): return self.ordinal(u, e) if t == "int" else f"{t}({self.ordinal(u, e)})"
        if t == u: return e
        return f"{t}({e})"
    def closed(self, n):
        e = self.cast(n); q = kids(n)
        if q and strip(q[-1])["kind"] in ("BinaryOperator", "ConditionalOperator", "CXXOperatorCallExpr") and e == self.ex(q[-1]) and not (e.startswith("(") and e.endswith(")")) and re.search(r"[^\w.\[\]]", e): return f"({e})"
        return e
    x_CXXFunctionalCastExpr = x_CXXStaticCastExpr = x_CStyleCastExpr = closed
    def short(self, n):
        try:
            v = float(n["value"])
            try: t2 = self.srctext(n).replace("'", "").rstrip("fFlL"); w = float(t2)
            except ValueError: t2 = n["value"]; w = v
            if abs(w-v) > 1e-6*abs(v): t2 = n["value"]
            v = float(t2)
            if self.cty(n["type"]) == "float" and len(re.sub(r"\D", "", t2)) > 7:
                w = struct.unpack("f", struct.pack("f", v))[0]
                for d in range(6, 10):
                    q = f"{w:.{d}g}"
                    if struct.unpack("f", struct.pack("f", float(q)))[0] == w: return q
            return t2
        except Exception: return n["value"]
    def x_FloatingLiteral(self, n): return self.fl(self.short(n))
    def x_IntegerLiteral(self, n):
        try:
            t = self.srctext(n)
            if t.startswith("0x"): return re.sub(r"[uUlL']+", "", t)
        except Exception: pass
        return n["value"]
    def x_CharacterLiteral(self, n):
        v = n["value"]; return "'" + chr(v) + "'" if 32 <= v < 127 and v not in (39, 92) else str(v)
    def x_CXXBoolLiteralExpr(self, n): return "true" if n["value"] else "false"
    def x_StringLiteral(self, n): return n["value"]
    def x_CXXNullPtrLiteralExpr(self, n): return "none"
    def x_DeclRefExpr(self, n): return self.ref(n)
    def x_CXXThisExpr(self, n): return "self"
    def null(self, b): return b["kind"] == "DeclRefExpr" and b["referencedDecl"]["id"] in self.nullable
    def x_MemberExpr(self, n):
        q = strip(kids(n)[0])
        if self.null(q): return self.ex(q) + "!." + snake(n["name"].lstrip("->."))
        c = kids(n)[0]; b = strip(c); name = n["name"].lstrip("->.") if n.get("name") else "?"
        bt = self.ty(b["type"])
        if bt == "vec2" and name in ("first", "second"): return self.wrap(self.ex(c)) + (".x" if name == "first" else ".y")
        if bt.startswith("Pair"): return self.wrap(self.ex(c)) + (".a" if name == "first" else ".b")
        return self.wrap(self.ex(c)) + "." + snake(name)
    def x_ArraySubscriptExpr(self, n): a, b = kids(n)[:2]; return self.at(a, b)
    def at(self, a, b):
        t = self.ty(strip(a)["type"]); i = strip(b); s = self.wrap(self.ex(a))
        while i["kind"] in ("CXXFunctionalCastExpr", "CXXStaticCastExpr") : i = strip(kids(i)[-1])
        if t.startswith("vec") and i["kind"] == "IntegerLiteral": return s + "." + "xyzw"[int(i["value"])]
        j = self.ex(b)
        m = re.match(r"^(int|u64)\((.*)\)$", j)
        return f"{s}[{j}]"
    def x_UnaryOperator(self, n):
        o = n["opcode"]; c = kids(n)[0]
        if o == "*" and self.null(strip(c)): return self.ex(c) + "!"
        if o in ("*", "&"): return self.ex(c)
        if o in ("++", "--"): return self.bad("inc in expression")
        if o == "!":
            s = strip(c); e = self.ex(c)
            if e.endswith("!=none"): return e[:-6] + "==none"
            if s["kind"] in ("BinaryOperator",) or " " in e or "&&" in e or "||" in e or "==" in e or "<" in e or ">" in e or "!=" in e: return "!" + (e if e.startswith("(") and e.endswith(")") else f"({e})")
            return "!" + e
        if o == "+": return self.ex(c)
        return o + (self.ex(c) if strip(c)["kind"] != "BinaryOperator" or c["kind"] == "ParenExpr" else "(" + self.ex(c) + ")")
    def x_BinaryOperator(self, n):
        a, b = kids(n); o = n["opcode"]
        if o == "=" or o == ",": return self.bad("assign in expression")
        l, r = self.ex(a), self.ex(b)
        if " ? " in l and not l.startswith("(") and strip(a)["kind"] == "ConditionalOperator": l = "(" + l + ")"
        if o == "||" and strip(a).get("opcode") == "&&" and False: l = l
        if self.lit(a) and self.lit(b) and o in ("+", "-", "*", "/") and self.ty(n["type"]) == "f32": return f"f32({l}){o}{r}"
        if r.startswith("-") and o in "+-": r = "(" + r + ")"
        return l + o + r
    def x_ConditionalOperator(self, n):
        c, a, b = kids(n); t = self.ty(n["type"]); x, y = self.ex(a), self.ex(b)
        if t == "f32" and self.lit(a) and self.lit(b) and not x.startswith("f32("): x = f"f32({x})"
        q = self.ex(c)
        if " ? " in q and not q.startswith("("): q = "(" + q + ")"
        if " ? " in x and not (x.startswith("(") ): x = "(" + x + ")"
        return f"{q} ? {x} : {y}"
    def std_name(self, n):
        f = strip(kids(n)[0])
        if f["kind"] == "DeclRefExpr" and f["referencedDecl"]["id"] not in self.decls: return f["referencedDecl"].get("name")
        return None
    def args(self, n, params=None):
        out = []
        for i, a in enumerate(n):
            if a["kind"] == "CXXDefaultArgExpr":
                p = params[i] if params and i < len(params) else None
                if p and kids(p): out.append(self.ex(kids(p)[-1]))
                else: out.append(self.bad("default argument"))
                continue
            if params and i < len(params) and params[i]["id"] in self.ref_params: out.append(self.boxarg(a)); continue
            out.append(self.ex(a))
        return out
    def boxarg(self, a):
        s = strip(a)
        if s["kind"] == "DeclRefExpr" and s["referencedDecl"]["id"] in self.boxed: return self.nm(self.decls[s["referencedDecl"]["id"]])
        return self.bad("reference to " + self.ex(a))
    def lams_of(self, a):
        a = strip(a)
        if a["kind"] == "LambdaExpr": return a
        if a["kind"] == "CXXConstructExpr" and kids(a): return self.lams_of(kids(a)[0])
        if a["kind"] == "DeclRefExpr" and a["referencedDecl"]["id"] in self.lams: return self.lams[a["referencedDecl"]["id"]]["node"]
        return None
    def inline(self, l, names=None):
        """A lambda of one expression as an inline function, else a call of a lifted one."""
        op = self.lam_op(l); ps = [p for p in kids(op) if p["kind"] == "ParmVarDecl"]; body = [c for c in kids(op) if c["kind"] == "CompoundStmt"][-1]
        for p in ps: self.local.add(p["id"])
        st = kids(body); names_ = [self.nm(p) for p in ps]; head = names_[0] if len(ps) == 1 else "(" + ", ".join(names_) + ")"
        if len(st) == 1 and st[0]["kind"] == "ReturnStmt": return f"{head} => {self.ex(kids(st[0])[0])}"
        info = self.lift(l, "step"); return f"{head} => {info['name']}({', '.join(self.cap_args(info) + names_)})"
    def x_LambdaExpr(self, n): return self.inline(n)
    def lam_value(self, i):
        info = self.lams[i]; op = self.lam_op(info["node"]); ps = [self.nm(p) for p in kids(op) if p["kind"] == "ParmVarDecl"]
        return ("" if len(ps) == 1 else "(") + ", ".join(ps) + ("" if len(ps) == 1 else ")") + f" => {info['name']}({', '.join(self.cap_args(info) + ps)})"
    def x_CallExpr(self, n):
        c = kids(n); f = strip(c[0]); a = c[1:]; s = self.std_name(n)
        if f["kind"] == "DeclRefExpr" and s is None:
            d = self.decls[f["referencedDecl"]["id"]]
            if d["kind"] in ("FunctionDecl", "CXXMethodDecl"):
                ps = [p for p in kids(d) if p["kind"] == "ParmVarDecl"]; r = self.fname(d); self.want(d); return f"{r}({', '.join(self.args(a, ps))})"
            return f"{self.ref(f)}({', '.join(self.args(a))})"
        if s in self.cfg.get("extern", {}): return f"{self.cfg['extern'][s]}({', '.join(self.args(a))})"
        if s in ("move", "forward", "as_const", "ref", "cref"): return self.ex(a[0])
        if s in ("max", "min"):
            i = strip(a[0])
            if i["kind"] in ("CXXStdInitializerListExpr", "InitListExpr") or len(a) == 1:
                while i["kind"] != "InitListExpr": i = strip(kids(i)[0])
                q = kids(i); q = [x for x in q if not self.lit(x)] + [x for x in q if self.lit(x)]; xs = [self.ex(x) for x in q]; e = xs[0]
                for x in xs[1:]: e = f"{s}({e}, {x})"
                return e
            x, y = self.ex(a[0]), self.ex(a[1])
            if self.lit(a[0]) and self.lit(a[1]): x = f"{self.ty(n['type'])}({x})"
            elif self.lit(a[0]): x, y = y, x
            return f"{s}({x}, {y})"
        if s == "clamp":
            x, l, h = (self.ex(q) for q in a[:3])
            if self.lit(a[0]) and self.lit(a[1]): x = f"{self.ty(n['type'])}({x})"
            return f"min(max({x}, {l}), {h})"
        if s in ("abs", "fabs", "fabsf"): return f"abs({self.ex(a[0])})"
        if s in ("sqrt", "sqrtf", "floor"): return f"{s.rstrip('f') if s == 'sqrtf' else s}({self.ex(a[0])})"
        if s in MATH or (s or "").rstrip("f") in MATH: self.math = True; q = s if s in MATH else s[:-1]; return f"math.{q}{'f' if self.ty(n['type']) == 'f32' else ''}({', '.join(self.ex(x) for x in a)})"
        if s == "round": self.math = True; return f"math.round({self.ex(a[0])})"
        if s == "trunc": self.math = True; return f"math.trunc({self.ex(a[0])})"
        if s in ("lround", "llround"): self.math = True; return f"{'int' if self.ty(n['type']) == 'int' else 'long'}(math.round({self.ex(a[0])}))"
        if s == "isfinite": return f"abs({self.ex(a[0])})<=3.4028235e38" if self.ty(strip(a[0])["type"]) == "f32" else f"abs({self.ex(a[0])})<=1.7976931348623157e308"
        if s == "fmod": return f"{self.wrap(self.ex(a[0]))}%{self.wrap(self.ex(a[1]))}"
        if s == "to_string": return f"str({self.ex(a[0])})"
        if s == "get": return self.bad("std::get")
        if s == "make_pair":
            t = self.ty(n["type"]); return self.make(t, [self.ex(x) for x in a])
        if s in ("any_of", "all_of", "none_of", "find_if", "count_if") and len(a) == 3:
            v = self.whole(a[0]); l = self.lams_of(a[2])
            if v and l: g = self.inline(l); return {"any_of": f"any({v}, {g})", "all_of": f"all({v}, {g})", "none_of": f"!any({v}, {g})", "count_if": f"count({v}, {g})"}.get(s) or self.bad("find_if")
        if s in ("sort", "stable_sort", "reverse", "swap"): return self.bad(s + " in expression")
        return self.bad(f"call of {s or f['kind']}")
    def whole(self, a):
        a = strip(a)
        while a["kind"] == "CXXConstructExpr" and kids(a): a = strip(kids(a)[0])
        if a["kind"] == "CXXMemberCallExpr":
            m = strip(kids(a)[0])
            if m.get("name", "").lstrip(".->") in ("begin", "end", "cbegin", "rbegin"): return self.ex(kids(m)[0])
        if a["kind"] == "CallExpr" and self.std_name(a) in ("begin", "end"): return self.ex(kids(a)[1])
        return None
    def x_CXXMemberCallExpr(self, n):
        c = kids(n); m = strip(c[0]); a = c[1:]
        if m["kind"] != "MemberExpr": return self.bad("member call")
        o = kids(m)[0]; name = m["name"].lstrip("->.") if m.get("name") else "?"; d = self.decls.get(m.get("referencedMemberDecl"))
        t = self.ty(strip(o)["type"])
        if d is not None:
            ps = [p for p in kids(d) if p["kind"] == "ParmVarDecl"]; self.want(d)
            return f"{self.fname(d)}({', '.join([self.ex(o)] + self.args(a, ps))})"
        x = self.ex(o); w = self.wrap(x)
        q = self.cty(strip(o)["type"]).split("::")[-1] + "::" + name
        q = next((v + "::" + name for k, v in self.cfg.get("class", {}).items() if self.cty(strip(o)["type"]).split("::")[-1].startswith(k)), q)
        if q in self.cfg.get("as_is", []): return x
        if q in self.cfg.get("extern", {}): return f"{self.cfg['extern'][q]}({', '.join([x] + self.args(a))})"
        if t.startswith("[") or t == "str":
            if name in ("size", "length"): return f"len({x})"
            if name == "empty": return f"len({x})==0"
            if name == "back": return f"{w}[len({x})-1]"
            if name == "front": return f"{w}[0]"
            if name in ("push_back", "emplace_back"):
                if len(a) == 1 and name == "push_back": return f"push({x}, {self.ex(a[0])})"
                e = t[1:-1]; return f"push({x}, {self.make(e, [self.ex(q) for q in a]) if len(a) != 1 or e not in ('int', 'f32', 'str') else self.ex(a[0])})"
            if name == "pop_back": return f"pop({x})"
            if name == "at": return f"{w}[{self.ex(a[0])}]"
            if name == "substr": i = self.ex(a[0]); return f"{w}[{i}..{'' if len(a) < 2 or a[1]['kind'] == 'CXXDefaultArgExpr' else i + '+' + self.ex(a[1])}]"
            if name in ("reserve", "shrink_to_fit"): return ""
            if name == "clear": return f"{x} = []" if t != "str" else f'{x} = ""'
            if name == "assign" and len(a) == 2: return f"{x} = array({self.ex(a[0])}, {self.ex(a[1])})"
            if name == "resize": return f"resize({x}, {self.ex(a[0])})" if len(a) < 2 else f"resize({x}, {self.ex(a[0])}, {self.ex(a[1])})"
            if name == "find" and t == "str": return f"find({x}, {self.ex(a[0])})"
            if name in ("c_str", "data", "str"): return x
        if t.endswith("?"):
            if name == "has_value": return f"{w}!=none"
            if name == "value": return f"{w}!"
            if name == "value_or": return f"({w}??{self.ex(a[0])})"
            if name == "reset": return f"{x} = none"
        if t.startswith("{"):
            if name in ("contains", "count"): return f"has({x}, {self.ex(a[0])})" + ("" if name == "contains" else " ? 1 : 0")
            if name == "at": return f"{w}[{self.ex(a[0])}]"
            if name == "size": return f"len({x})"
            if name == "empty": return f"len({x})==0"
            if name == "erase": return f"remove({x}, {self.ex(a[0])})"
            if name == "insert": return f"{w}[{self.ex(a[0])}] = true"
            if name == "clear": return f"{x} = {{}}"
        return self.bad(f"{q}")
    def x_CXXOperatorCallExpr(self, n):
        c = kids(n); f = strip(c[0]); op = f.get("referencedDecl", {}).get("name", "?").replace("operator", ""); a = c[1:]
        if op == "()":
            i = strip(a[0]); r = i.get("referencedDecl", {}).get("id")
            if r in self.lams:
                info = self.lams[r]; ps = [p for p in kids(self.lam_op(info["node"])) if p["kind"] == "ParmVarDecl"]; return f"{info['name']}({', '.join(self.cap_args(info) + self.args(a[1:], ps))})"
            if i["kind"] == "LambdaExpr": info = self.lift(i, "part"); return f"{info['name']}({', '.join(self.cap_args(info) + self.args(a[1:]))})"
            return f"{self.ex(a[0])}({', '.join(self.args(a[1:]))})"
        if op == "[]": return self.at(a[0], a[1])
        if op == "->" or (op == "*" and len(a) == 1):
            e = self.ex(a[0]); return e + "!" if self.ty(strip(a[0])["type"]).endswith("?") else e
        if op in ("=", "+=", "-=", "*=", "/="): return self.bad("assign in expression")
        d = self.decls.get(f.get("referencedDecl", {}).get("id"))
        if len(a) == 2:
            l, r = self.ex(a[0]), self.ex(a[1]); t = self.ty(strip(a[0])["type"]);
            if (self.ty(n["type"]) == "bool" and op in ("==", "!=")) and t.startswith("[") : return ("!" if op == "!=" else "") + self.same(t, l, r)
            if op in ("==", "!=") and not self.is_value(t): return ("!" if op == "!=" else "") + self.same(t, l, r)
            return l + op + r
        if len(a) == 1: return op + self.wrap(self.ex(a[0]))
        return self.bad("operator" + op)
    def make(self, t, xs):
        xs = [f"f32({x})" if " ? " in x and t.startswith("vec") and not x.startswith("f32(") else x for x in xs]
        if len(xs) == 1 and xs[0].startswith(t + "(") and t.startswith("vec"): return xs[0]
        if t.startswith("vec"): return t + "(" + ", ".join(xs + ["0.0"] * (int(t[3]) - len(xs))) + ")"
        if t.startswith("["): return "[" + ", ".join(xs) + "]"
        if t.startswith("Pair"): return f"{t} {{ a: {xs[0]}, b: {xs[1]} }}" if xs else self.zero(t)
        for r in self.records.values():
            if self.cfg.get("rename", {}).get(r["name"], r["name"]) == t:
                fs = self.fields(r); vals = xs + [self.default(f) for f in fs[len(xs):]]
                return f"{t} {{ " + ", ".join(f"{snake(f['name'])}: {v}" for f, v in zip(fs, vals)) + " }"
        return xs[0] if len(xs) == 1 else self.zero(t) if not xs else self.bad("make " + t)
    def default(self, f):
        i = [c for c in kids(f) if "Attr" not in c["kind"]]; t = self.ty(f["type"])
        if not i: return self.zero_of(f["type"])
        old = self.text; self.text = self.read(self.file_of.get(f["id"])) or old
        e = self.ex(i[-1]); self.text = old
        return e
    def x_InitListExpr(self, n):
        t = self.ty(n["type"]); c = kids(n)
        if t.endswith("?") or t in ("f32", "int", "bool", "str", "f64", "long", "u64"): return self.ex(c[0]) if c else self.zero(t)
        if t.startswith("vec") or t.startswith("["):
            if len(c) == 1 and strip(c[0])["kind"] in ("InitListExpr", "ImplicitValueInitExpr") and re.match(r"(std::)?array<", self.cty(n["type"])) and re.search(r"\[\d+\]$", self.cty(c[0]["type"])): c = kids(strip(c[0]))
            e = [self.ex(x) for x in c]
            m = re.search(r", (\d+)>$|\[(\d+)\]$", self.cty(n["type"]))
            if t.startswith("[") and m and len(e) < int(m[1] or m[2]):
                z = self.zero(t[1:-1].replace("u32", "int")); return f"array({m[1] or m[2]}, {z})" if not e else "[" + ", ".join(e + [z] * (int(m[1] or m[2]) - len(e))) + "]"
            return self.make(t, e)
        r = next((r for r in self.records.values() if self.cfg.get("rename", {}).get(r["name"], r["name"]) == t), None)
        if r:
            fs = self.fields(r); v = []
            for i, f in enumerate(fs): v.append(self.ex(c[i]) if i < len(c) and c[i]["kind"] != "CXXDefaultInitExpr" and c[i]["kind"] != "ImplicitValueInitExpr" else self.default(f))
            if not c or all(x["kind"] in ("CXXDefaultInitExpr", "ImplicitValueInitExpr") for x in c): return self.zero(t)
            return f"{t} {{ " + ", ".join(f"{snake(f['name'])}: {x}" for f, x in zip(fs, v)) + " }"
        return self.make(t, [self.ex(x) for x in c])
    def x_CXXDefaultInitExpr(self, n): return self.zero_of(n["type"])
    def x_ImplicitValueInitExpr(self, n): return self.zero_of(n["type"])
    x_CXXScalarValueInitExpr = x_ImplicitValueInitExpr
    def x_CXXConstructExpr(self, n):
        c = [x for x in kids(n) if x["kind"] != "CXXDefaultArgExpr"]; t = self.ty(n["type"]); ct = n.get("ctorType", {}).get("qualType", "")
        if not c: return self.zero(t)
        if "LAMBDA" in t: return self.ex(c[0])
        if len(c) == 1:
            s = strip(c[0]); u = self.ty(s["type"])
            if u == t:
                e = self.ex(c[0])
                if "&&" in ct or self.is_value(t) or n.get("elidable"): return e
                return self.copy(t, e)
            if t.endswith("?"): return self.ex(c[0])
            if t == "str": return self.ex(c[0])
            if t.startswith("[") and ("initializer_list" in ct or s["kind"] == "CXXStdInitializerListExpr"): return self.ex(c[0])
            if t.startswith("[") and u in ("int", "u64"): return f"array({self.ex(c[0])}, {self.zero(t[1:-1].replace('u32', 'int'))})"
        if t.startswith("[") and len(c) == 2:
            v = self.whole(c[0])
            if v and self.whole(c[1]) == v: return f"copy({v})"
            if self.ty(strip(c[0])["type"]) in ("int", "u64"): return f"array({self.ex(c[0])}, {self.ex(c[1])})"
        if t == "str" and len(c) == 2 and self.ty(strip(c[1])["type"]) == "int": return self.bad("string of n")
        if t.startswith("vec") or t.startswith("Pair"): return self.make(t, [self.ex(x) for x in c])
        if t.startswith("["): return "[" + ", ".join(self.ex(x) for x in c) + "]"
        q = self.cty(n["type"]).split("::")[-1]
        if q in self.cfg.get("extern", {}): return f"{self.cfg['extern'][q]}({', '.join(self.ex(x) for x in c)})"
        return f"new_{snake(t)}({', '.join(self.ex(x) for x in c)})"
    x_CXXTemporaryObjectExpr = x_CXXConstructExpr
    def copy(self, t, e):
        if e.startswith(("[", "array(", "copy(", "new_", "map(")) or re.match(r"^\w+ \{", e): return e
        if t.startswith("["):
            i = t[1:-1]
            return f"copy({e})" if self.is_value(i) or i in ("u32", "u16", "i16", "i8") else f"map({e}, x => {self.copy(i, 'x')})"
        if t.startswith("{"): return f"copy({e})"
        if t.endswith("?") or t == "LAMBDA" or t.startswith("fn("): return e
        self.need_copy.add(t); return f"copy_{snake(t)}({e})"
    def same(self, t, a, b):
        if t.startswith("vec"): return "&&".join(f"{a}.{q}=={b}.{q}" for q in "xyzw"[:int(t[3])])
        if t.startswith("["): return f"same_list({a}, {b}, (x, y) => {self.same(t[1:-1], 'x', 'y')})"
        if t in self.enum_names() or t in ("f32", "f64", "int", "long", "u64", "bool", "str", "u32"): return f"{a}=={b}"
        self.need_same.add(t); return f"same_{snake(t)}({a}, {b})"
    # ---- lambdas
    def lam_op(self, l):
        r = next(c for c in kids(l) if c["kind"] == "CXXRecordDecl"); m = next((c for c in kids(r) if c["kind"] == "CXXMethodDecl" and c["name"] == "operator()"), None)
        if m: return m
        t = next(c for c in kids(r) if c["kind"] == "FunctionTemplateDecl"); ms = [c for c in kids(t) if c["kind"] == "CXXMethodDecl"]; return ms[-1]
    def frees(self, l):
        op = self.lam_op(l); inside = {x["id"] for x in walk(op) if x.get("kind", "") and x["kind"].endswith("Decl") and "id" in x}; out = []
        for x in walk(op):
            if x.get("kind") == "DeclRefExpr":
                d = x["referencedDecl"]; i = d["id"]
                if d["kind"] in ("VarDecl", "ParmVarDecl", "BindingDecl", "DecompositionDecl") and i not in inside and i in self.local:
                    if i in self.lams:
                        for j in self.lams[i]["caps"]:
                            if j not in out: out.append(j)
                    elif i in self.subst:
                        for j in self.subst_deps.get(i, []):
                            if j not in out: out.append(j)
                    elif i not in out: out.append(i)
            if x.get("kind") == "CXXThisExpr" and "self" not in out: out.append("self")
        return out
    def cap_args(self, info): return ["self" if i == "self" else self.subst.get(i) or self.nm(self.decls[i]) for i in info["caps"]]
    def lift(self, l, name, var=None):
        if id(l) in self.lam_done: return self.lam_done[id(l)]
        op = self.lam_op(l); info = {"node": l, "caps": self.frees(l)}
        base = "_" + snake(name).rstrip("_"); k = base
        if k in self.fn_names: k = base + "_" + snake(self.fn).strip("_");
        c = 2; b2 = k
        while k in self.fn_names: k = f"{b2}{c}"; c += 1
        self.fn_names.add(k); info["name"] = k; self.lam_done[id(l)] = info
        if var: self.lams[var] = info
        for x in walk(op):
            if x.get("kind") in ("VarDecl", "ParmVarDecl", "BindingDecl", "DecompositionDecl"): self.local.add(x["id"])
        ps = []
        for i in info["caps"]:
            if i == "self": ps.append(("self", self.self_type)); continue
            d = self.decls[i]; t = self.lty(d); ps.append((self.nm(d), "[" + t + "]" if i in self.boxed else t))
        pre = []
        for p in [p for p in kids(op) if p["kind"] == "ParmVarDecl"]:
            t = self.lty(p); n = self.nm(p); ps.append((n, "[" + t + "]" if p["id"] in self.ref_params else t))
            if p["id"] in self.mut and p["id"] not in self.boxed: pre.append((p, n))
        rt = self.ty(op["type"]["qualType"].split("(")[0].strip() if "->" not in op["type"]["qualType"] else op["type"]["qualType"].split("->")[-1])
        if rt.startswith("TODO_auto") or op["type"]["qualType"].startswith("auto (") and "->" not in op["type"]["qualType"]: rt = self.ret_type(op)
        save = self.lines, self.ind, self.last, self.ret; self.lines = []; self.ind = 1; self.ret = rt
        body = [c for c in kids(op) if c["kind"] == "CompoundStmt"][-1]; ps = self.muts(pre, ps); self.last = body["range"]["begin"].get("offset", 0)
        self.block(body); lines = self.lines; self.lines, self.ind, self.last, self.ret = save
        self.extra.append((k, ps, rt, lines)); return info
    def muts(self, pre, ps):
        for p, n in pre:
            m = "from_" + n if "from_" + n not in [a for a, _ in ps] else n + "_in"
            ps = [(m if a == n else a, t) for a, t in ps]; self.emit(f"var {n} = {m}")
        return ps
    def ret_type(self, op):
        def own(x):
            for q in kids(x):
                if q["kind"] != "LambdaExpr": yield q; yield from own(q)
        for x in own(op):
            if x.get("kind") == "ReturnStmt" and kids(x): return self.ty(strip(kids(x)[0])["type"])
        return ""
    def lty(self, d):
        if d["id"] in self.btypes: return self.btypes[d["id"]]
        if d.get("name") in self.cfg.get("named", {}): return self.cfg["named"][d["name"]]
        t = self.ty(d["type"])
        if t == "LAMBDA": return self.lam_type(d)
        return t
    def lam_type(self, d): return self.cfg.get("fn_types", {}).get(d.get("name"), "TODO_LAMBDA")
    # ---- statements
    def emit(self, s, n=None):
        if s != "": self.lines.append("\t" * self.ind + s)
    def comments(self, n):
        r = n.get("range", {}).get("begin", {}); r = r.get("expansionLoc", r)
        if "offset" not in r: return
        o = r["offset"]
        if self.last is not None and self.last < o:
            for m in re.finditer(rb"(?m)//[ ]?(.*)$", self.text[self.last:o]): self.emit("// " + m[1].decode(errors="replace").strip())
        self.last = max(self.last or 0, o)
    def block(self, n):
        for s in kids(n): self.st(s)
        e = n["range"]["end"]; e = e.get("expansionLoc", e)
        if "offset" in e:
            fake = {"range": {"begin": {"offset": e["offset"]}}}; self.comments(fake)
    def st(self, n):
        self.comments(n); k = n["kind"]; f = getattr(self, "s_" + k, None)
        if f: return f(n)
        self.expr_st(n)
    def expr_st(self, n):
        n = strip(n); k = n["kind"]
        if k in ("CStyleCastExpr", "CXXFunctionalCastExpr", "CXXStaticCastExpr") and self.cty(n["type"]) == "void": return
        if k == "UnaryOperator" and n["opcode"] in ("++", "--"): return self.emit(self.ex(kids(n)[0]) + n["opcode"])
        if k in ("BinaryOperator", "CompoundAssignOperator") and n["opcode"].endswith("=") and n["opcode"] not in ("==", "<=", ">=", "!="): return self.assign(n["opcode"], *kids(n), n)
        if k == "BinaryOperator" and n["opcode"] == ",":
            for c in kids(n): self.expr_st(c)
            return
        if k == "CXXOperatorCallExpr":
            c = kids(n); op = strip(c[0])["referencedDecl"]["name"].replace("operator", "")
            if op in ("=", "+=", "-=", "*=", "/=", "&=", "|="): return self.assign(op, c[1], c[2], n)
            if op in ("++", "--"): return self.emit(self.ex(c[1]) + op)
        if k == "CallExpr":
            s = self.std_name(n); a = kids(n)[1:]
            if s == "swap":
                x, y = self.ex(a[0]), self.ex(a[1]); self.emit(f"let kept = {x}"); self.emit(f"{x} = {y}"); return self.emit(f"{y} = kept")
            if s in ("sort", "stable_sort"):
                v = self.whole(a[0]); l = self.lams_of(a[2]) if len(a) > 2 else None
                if not v: return self.emit(self.bad("sort"))
                if l: return self.emit(f"sort_by({v}, {self.inline(l)})")
                t = self.cty(kids(strip(kids(strip(strip(a[0])))[0]))[0]["type"]) if False else ""
                if self.ty(strip(kids(strip(kids(strip(a[0]))[0]))[0])["type"]) == "[vec2]": self.emit(f"sort_by({v}, x => x.y)"); return self.emit(f"sort_by({v}, x => x.x)")
                return self.emit(f"sort({v})")
            if s == "reverse": return self.emit(f"reverse({self.whole(a[0])})")
        if k == "ConditionalOperator":
            c, a, b = kids(n); self.emit(f"if {self.ex(c)} {{"); self.sub(a); self.emit("} else {"); self.sub(b); return self.emit("}")
        if k == "CXXMemberCallExpr":
            m = strip(kids(n)[0]); nm = (m.get("name") or "").lstrip(".->"); t = self.ty(strip(kids(m)[0])["type"]) if kids(m) else ""
            if t.startswith("[") and nm == "insert":
                a = kids(n)[1:]; v = self.ex(kids(m)[0])
                if len(a) == 3:
                    w = self.whole(a[1])
                    if w: return self.emit(f"for x in {w} {{ push({v}, x) }}")
                return self.emit(self.bad("insert"))
        self.emit(self.ex(n))
    def sub(self, n): self.ind += 1; (self.block(n) if n["kind"] == "CompoundStmt" else self.st(n)); self.ind -= 1
    def assign(self, op, a, b, n):
        if op == "&=" and self.ty(strip(a)["type"]) == "bool":
            e = self.ex(strip(b)); x = self.ex(a); return self.emit(f"{x} = ({e})&&{x}")
        b0 = strip(b)
        if op == "=" and (b0["kind"] == "BinaryOperator" and b0["opcode"] == "="):
            self.assign("=", *kids(b0), b0); return self.emit(f"{self.ex(a)} = {self.ex(kids(b0)[0])}")
        t = self.ty(strip(a)["type"]); e = self.ex(b)
        if op in ("&=", "|=") and t == "bool" or op in ("&=", "|=") and self.ty(b["type"]) == "bool" :
            x = self.ex(a); e2 = e if re.match(r"^[\w.()\[\]!]+$", e) else f"({e})"; return self.emit(f"{x} = {x}{'&&' if op == '&=' else '||'}{e2}" if self.pure(b) else f"{x} = {e2}{'&&' if op == '&=' else '||'}{x}")
        if op == "=" and not self.is_value(t) and n["kind"] == "CXXOperatorCallExpr" and self.moved(b) is False: e = self.copy(t, e)
        if n["kind"] == "CompoundAssignOperator":
            u = self.ty(n.get("computeResultType", n["type"]));
            if u != t and t in ("f32", "int") and u in ("f64", "u64", "long", "f32"): return self.emit(f"{self.ex(a)} = {t}({u}({self.ex(a)}){op[0]}{self.wrap(e)})")
        self.emit(f"{self.ex(a)} {op} {e}")
    def pure(self, n): return not any(x.get("kind") in ("CXXOperatorCallExpr", "CallExpr") for x in walk(n))
    def moved(self, b):
        s = strip(b)
        if s["kind"] in ("DeclRefExpr", "MemberExpr", "ArraySubscriptExpr") or (s["kind"] == "CXXOperatorCallExpr" and b.get("valueCategory") == "lvalue"): return False
        return True
    def s_CompoundStmt(self, n): self.emit("if true {"); self.sub(n); self.emit("}")
    def s_NullStmt(self, n): pass
    def s_DeclStmt(self, n):
        for d in kids(n):
            k = d["kind"]
            if k == "VarDecl": self.var(d)
            elif k == "DecompositionDecl": self.decomp(d)
            elif k in ("UsingDirectiveDecl", "UsingDecl", "TypeAliasDecl", "UsingShadowDecl", "StaticAssertDecl", "TypedefDecl", "CXXRecordDecl", "EnumDecl"): pass
            else: self.emit(self.bad(k))
    def var(self, d):
        i = d["id"]; c = [x for x in kids(d) if "Attr" not in x["kind"]]; self.local.add(i)
        if c:
            l = strip(c[-1])
            if l["kind"] == "LambdaExpr" : self.lift(l, d["name"], i); return
        t = self.ty(d["type"]); q = d["type"]["qualType"]
        if d.get("storageClass") == "static" and not c: pass
        n = self.uniq(d); init = self.ex(c[-1]) if c else self.zero_of(d["type"])
        if init in ("[]", "") and t.startswith("["): init = self.zero_of(d["type"])
        if q.rstrip(" const").endswith("*") and c and (strip(c[-1])["kind"] in ("CallExpr", "CXXMemberCallExpr", "CXXNullPtrLiteralExpr")) and not self.is_value(t): self.nullable.add(i); self.btypes[i] = t + "?"
        if q.endswith("&") and c and i in self.refmut and self.is_value(t):   # a name for a place
            self.subst[i] = init; self.subst_deps[i] = [x["referencedDecl"]["id"] for x in walk(c[-1]) if x.get("kind") == "DeclRefExpr" and x["referencedDecl"]["id"] in self.local]; return
        if i in self.boxed: return self.emit(f"let {n}: [{t}] = [{init}]")
        w = "var" if i in self.mut else "let"; a = ""
        if not c or self.needs_type(c[-1], t, init): a = ": " + t
        self.emit(f"{w} {n}{a} = {init}")
    def needs_type(self, e, t, s):
        if s in ("[]", "{}", "none") or t.endswith("?") or re.match(r"\[+\]", s): return True
        if t in ("f32", "long", "u64") and self.lit(e): return True
        if t in ("[f32]", "[u32]", "[u8]", "[u16]", "[long]") and s.startswith("["): return True
        return " ? " in s and "TODO" not in t and "LAMBDA" not in t
    def uniq(self, d):
        n = self.free(snake(d["name"])); s = self.scope_names
        if n in s and s[n] != d["id"]:
            c = 2
            while f"{n}{c}" in s: c += 1
            n = f"{n}{c}"
        s[n] = d["id"]; self.names[d["id"]] = n; return n
    def decomp(self, d, base=None):
        c = kids(d); init = next(x for x in c if x["kind"] != "BindingDecl"); bs = [x for x in c if x["kind"] == "BindingDecl"]; t = self.ty(init["type"]) if base is None else self.row_type
        if base is None:
            s = strip(init)
            if s["kind"] in ("DeclRefExpr", "MemberExpr"): base = self.ex(init)
            else:
                base = "_".join([snake(b["name"]).strip("_") for b in bs][:3]) + "_"; base = base if len(base) < 24 else "parts"; q = base; k = 2
                while base in self.scope_names: base = f"{q}{k}"; k += 1
                self.scope_names[base] = d["id"]; self.names[d["id"]] = base; self.emit(f"let {base} = {self.ex(init)}")
        else: init = None
        r = None
        for j, b in enumerate(bs):
            self.local.add(b["id"]); self.decls[b["id"]] = b
            if t.startswith("vec"): e = base + "." + "xyzw"[j]
            elif t.startswith("Pair"): e = base + "." + "ab"[j]
            elif t.startswith("["): e = f"{base}[{j}]"
            else:
                r = next((r for r in self.records.values() if self.cfg.get("rename", {}).get(r["name"], r["name"]) == t), None); e = base + "." + snake(self.fields(r)[j]["name"]) if r else self.bad("binding of " + t)
            self.btypes[b["id"]] = "f32" if t.startswith("vec") else self.pairs[t][j] if t.startswith("Pair") else t[1:-1].replace("u32", "int") if t.startswith("[") else self.ty(self.fields(r)[j]["type"]) if r else "TODO"
            self.emit(f"{'var' if b['id'] in self.mut else 'let'} {self.uniq(b)} = {e}")
    def s_ReturnStmt(self, n):
        c = kids(n)
        if not c: return self.emit("return")
        s = strip(c[0]); e = self.ex(c[0])
        if s["kind"] == "ConditionalOperator" and self.ret == "": return self.expr_st(s)
        self.emit("return" + (" " + e if self.ret != "" else ""))
    def s_BreakStmt(self, n): self.emit("break")
    def s_ContinueStmt(self, n):
        for s in (self.loop_inc[-1] or []): self.expr_st(s)
        self.emit("continue")
    def s_IfStmt(self, n):
        c = kids(n); els = None
        if n.get("hasInit") or n.get("hasVar"):
            d = c.pop(0)
            if d["kind"] == "DeclStmt":
                self.s_DeclStmt(d)
        els = c[2] if n.get("hasElse") else None
        self.if_chain(c[0], c[1], els)
    def if_chain(self, c, a, b, lead="if "):
        self.emit(lead + self.ex(c) + " {"); self.sub(a)
        if b is None: return self.emit("}")
        if b["kind"] == "IfStmt" and not b.get("hasInit") and not b.get("hasVar"):
            q = kids(b); return self.if_chain(q[0], q[1], q[2] if b.get("hasElse") else None, "} else if ")
        self.emit("} else {"); self.sub(b); self.emit("}")
    def changes(self, n, ids):
        """Whether the statement assigns to, or calls something not const on, one of these."""
        for x in walk(n):
            k = x.get("kind")
            if k in ("BinaryOperator", "CompoundAssignOperator") and x["opcode"].endswith("=") and x["opcode"] not in ("==", "<=", ">=", "!=") or k == "UnaryOperator" and x["opcode"] in ("++", "--"):
                if self.root(kids(x)[0]) in ids: return True
            if k == "CXXOperatorCallExpr" and strip(kids(x)[0]).get("referencedDecl", {}).get("name") in ("operator=", "operator+=") and self.root(kids(x)[1]) in ids: return True
            if k == "CXXMemberCallExpr":
                m = strip(kids(x)[0])
                if (m.get("name") or "").lstrip(".->") in ("push_back", "emplace_back", "pop_back", "clear", "resize", "insert", "erase", "assign") and kids(m) and self.root(kids(m)[0]) in ids: return True
        return False
    def root(self, n):
        n = strip(n)
        while n["kind"] in ("MemberExpr", "ArraySubscriptExpr", "CXXOperatorCallExpr", "UnaryOperator") and kids(n): n = strip(kids(n)[1] if n["kind"] == "CXXOperatorCallExpr" and len(kids(n)) > 1 else kids(n)[0])
        return n.get("referencedDecl", {}).get("id")
    def s_ForStmt(self, n):
        i = n["inner"]; init, cond, inc, body = i[0], i[2], i[3], i[4]; init = init if init and init.get("kind") else None; cond = cond if cond and cond.get("kind") else None; inc = inc if inc and inc.get("kind") else None
        if init and init["kind"] == "DeclStmt" and len(kids(init)) == 1 and cond and inc:
            d = kids(init)[0]; u = strip(inc); c = strip(cond)
            if d["kind"] == "VarDecl" and u["kind"] == "UnaryOperator" and u["opcode"] == "++" and self.root(kids(u)[0]) == d["id"] and c["kind"] == "BinaryOperator" and c["opcode"] in ("<", "<=", "!=") and strip(kids(c)[0]).get("referencedDecl", {}).get("id") == d["id"] and self.ty(d["type"]) in ("int", "long", "u64"):
                b = kids(c)[1]; ids = {x["referencedDecl"]["id"] for x in walk(b) if x.get("kind") == "DeclRefExpr"}
                if not self.changes(body, {d["id"]} | ids):
                    self.local.add(d["id"]); self.names[d["id"]] = self.free(snake(d["name"])); t = self.ty(d["type"])
                    a = self.ex(kids(d)[-1]); e = self.ex(b) + ("+1" if c["opcode"] == "<=" else "")
                    if " ? " in e: e = "(" + e + ")"
                    if t == "u64": a = f"u64({a})"
                    self.emit(f"for {self.names[d['id']]} in {a}..{e} {{"); self.loop_inc.append(None); self.sub(body); self.loop_inc.pop(); return self.emit("}")
        if init: self.st(init)
        incs = []
        if inc:
            q = [strip(inc)]
            while q:
                x = q.pop(0)
                if x["kind"] == "BinaryOperator" and x["opcode"] == ",": q = [strip(y) for y in kids(x)] + q
                else: incs.append(x)
        self.emit(f"while {self.ex(cond) if cond else 'true'} {{"); self.loop_inc.append(incs); self.sub(body); self.ind += 1
        for x in incs: self.expr_st(x)
        self.ind -= 1; self.loop_inc.pop(); self.emit("}")
    def s_WhileStmt(self, n): c = kids(n); self.emit(f"while {self.ex(c[0])} {{"); self.loop_inc.append(None); self.sub(c[1]); self.loop_inc.pop(); self.emit("}")
    def s_DoStmt(self, n): c = kids(n); self.emit("while true {"); self.loop_inc.append(None); self.sub(c[0]); self.loop_inc.pop(); self.emit(f"\tif !({self.ex(c[1])}) {{ break }}"); self.emit("}")
    def s_CXXForRangeStmt(self, n):
        i = [x for x in n["inner"]]; rng = kids([x for x in i if x and x.get("kind") == "DeclStmt"][0])[0]; r = kids(rng)[-1]; var = kids(kids(n)[-2])[0]; body = kids(n)[-1]
        t = self.ty_quiet(var["type"]); src = self.ex(r); ref = var["type"]["qualType"].endswith("&") and "const" not in var["type"]["qualType"].split("&")[0]
        rt = self.ty(strip(r)["type"]); self.local.add(var["id"]); self.loop_inc.append(None)
        if t.startswith("TODO"): t = "f32" if rt.startswith("vec") else rt[1:-1].replace("u32", "int")
        if rt.startswith("{"): src = f"keys({src})" if strip(r) else src
        if var["kind"] == "DecompositionDecl":
            name = "row";
            if rt.startswith("{"):
                bs = [x for x in kids(var) if x["kind"] == "BindingDecl"]
                for b in bs: self.local.add(b["id"]); self.decls[b["id"]] = b
                self.names[bs[0]["id"]] = snake(bs[0]["name"]); self.emit(f"for {snake(bs[0]['name'])} in {src} {{"); self.ind += 1; self.emit(f"let {self.uniq(bs[1])} = {src[5:-1]}[{snake(bs[0]['name'])}]"); self.ind -= 1
            else:
                while name in self.scope_names: name += "_"
                self.scope_names[name] = var["id"]; self.names[var["id"]] = name; it = rt[1:-1] if rt.startswith("[") else t; v2 = dict(var); v2["type"] = var["type"]; self.row_type = it
                self.emit(f"for {name} in {src} {{"); self.ind += 1; self.decomp(v2, name); self.ind -= 1; del self.scope_names[name]
            self.sub(body); self.loop_inc.pop(); return self.emit("}")
        if ref and self.is_value(t) and self.changes(body, {var["id"]}) or ref and var["id"] in self.boxed:
            k = "at_" + snake(var["name"]); k = self.free(k); self.boxed.discard(var["id"]); self.subst[var["id"]] = f"{src}[{k}]"; self.subst_deps[var["id"]] = []
            self.emit(f"for {k} in 0..{'len(' + src + ')' if not rt.startswith('vec') else rt[3]} {{")
        else:
            nm = self.free(snake(var["name"])); self.names[var["id"]] = nm
            if rt.startswith("vec"): self.emit(f"for part in 0..{rt[3]} {{"); self.ind += 1; self.emit(f"let {nm} = {self.wrap(src)}[part]"); self.ind -= 1
            elif var["id"] in self.mut and self.is_value(t): self.names[var["id"]] = nm; self.emit(f"for from_{nm} in {src} {{"); self.ind += 1; self.emit(f"var {nm} = from_{nm}"); self.ind -= 1
            else: self.emit(f"for {nm} in {src} {{")
        self.sub(body); self.loop_inc.pop(); self.emit("}")
    def s_SwitchStmt(self, n):
        c = kids(n); x = self.ex(c[0]); s = strip(c[0]); body = c[-1]; groups = []
        if not re.match(r"^[\w.]+$", x): k = "kind_"; self.emit(f"let {k} = {x}"); x = k
        def unwrap(q, labels):
            if q["kind"] == "CaseStmt": labels.append(self.ex(kids(q)[0])); return unwrap(kids(q)[-1], labels) if len(kids(q)) > 1 else None
            if q["kind"] == "DefaultStmt": labels.append(None); return unwrap(kids(q)[-1], labels)
            return q
        for q in kids(body):
            if q["kind"] in ("CaseStmt", "DefaultStmt"):
                labels = []; st = unwrap(q, labels); groups.append((labels, [st] if st else []))
            else: groups[-1][1].append(q)
        lead = "if "; groups = [g for g in groups if None not in g[0]] + [g for g in groups if None in g[0]]
        for labels, sts in groups:
            if sts and sts[-1]["kind"] == "BreakStmt": sts = sts[:-1]
            elif sts and sts[-1]["kind"] == "CompoundStmt" and kids(sts[-1]) and kids(sts[-1])[-1]["kind"] == "BreakStmt": z = dict(sts[-1]); z["inner"] = sts[-1]["inner"][:-1]; sts = sts[:-1] + [z]
            if None in labels:
                if lead == "if ": self.ind -= 1; [self.st(q) for q in sts]; self.ind += 1; return
                self.emit("} else {")
            else: self.emit(lead + "||".join(f"{x}=={l}" for l in labels) + " {")
            lead = "} else if "; self.ind += 1
            for q in sts: (self.block(q) if q["kind"] == "CompoundStmt" else self.st(q))
            self.ind -= 1
        self.emit("}")
    # ---- functions
    def want(self, d):
        if d["id"] not in self.done and self.fname(d) in self.cfg.get("extern", {}).values(): return
        if d["id"] not in self.done and d["id"] not in [q["id"] for q in self.queue]:
            if not any(c["kind"] == "CompoundStmt" for c in kids(d)):
                for f in self.funcs.get(d["name"], []):
                    if f.get("previousDecl") == d["id"] or f.get("mangledName") == d.get("mangledName"): self.fids[f["id"]] = self.fname(d); return self.want(f)
                return
            if d.get("name") not in self.cfg.get("skip", []): self.queue.append(d)
    def read(self, f):
        if f and f not in self.src:
            try: self.src[f] = open(f, "rb").read()
            except OSError: self.src[f] = b""
        return self.src.get(f, b"")
    def analyse(self, d):
        self.mut = set(); self.refmut = set()
        def note(e, inside):
            i = self.root(e); s = strip(e)
            if i is None: return
            dd = self.decls.get(i); direct = s["kind"] == "DeclRefExpr"
            self.refmut.add(i)
            t = self.ty_quiet(dd["type"]) if dd and "type" in dd else ""
            if direct or self.is_value(t): self.mut.add(i)
            if (direct or self.is_value(t)) and inside and i not in inside: self.boxed.add(i)
        def go(n, inside):
            k = n.get("kind")
            if k == "LambdaExpr":
                op = self.lam_op(n); ins = {x["id"] for x in walk(op) if x.get("kind", "") and x["kind"].endswith("Decl") and "id" in x}
                for p in kids(op):
                    if p["kind"] == "ParmVarDecl" and self.scalar_ref(p): self.ref_params.add(p["id"]); self.boxed.add(p["id"])
                go(next(c for c in kids(op) if c["kind"] == "CompoundStmt"), ins); return
            if k in ("BinaryOperator", "CompoundAssignOperator") and n["opcode"].endswith("=") and n["opcode"] not in ("==", "<=", ">=", "!=") or k == "UnaryOperator" and n["opcode"] in ("++", "--"): note(kids(n)[0], inside)
            if k == "CXXOperatorCallExpr" and strip(kids(n)[0]).get("referencedDecl", {}).get("name") in ("operator=", "operator+=", "operator-=", "operator*=", "operator++", "operator/=", "operator|=", "operator&="): note(kids(n)[1], inside)
            if k == "CXXMemberCallExpr":
                m = strip(kids(n)[0])
                if (m.get("name") or "").lstrip(".->") in ("clear", "assign", "resize", "reset") and kids(m): note(kids(m)[0], inside)
            if k == "CallExpr" and self.std_name(n) == "swap":
                for a in kids(n)[1:]: note(a, inside)
            if k in ("CallExpr", "CXXMemberCallExpr"):
                f = strip(kids(n)[0]); q = self.decls.get(f.get("referencedDecl", {}).get("id") or f.get("referencedMemberDecl"))
                if q:
                    ps = [p for p in kids(q) if p["kind"] == "ParmVarDecl"]
                    for p, a in zip(ps, kids(n)[1:]):
                        if self.scalar_ref(p):
                            s = strip(a); i = s.get("referencedDecl", {}).get("id"); self.ref_params.add(p["id"])
                            if s["kind"] == "DeclRefExpr": self.boxed.add(i)
            if k == "CXXOperatorCallExpr" and strip(kids(n)[0]).get("referencedDecl", {}).get("name") == "operator()":
                l = strip(kids(n)[1]).get("referencedDecl", {}).get("id"); q = self.decls.get(l)
                if q and kids(q) and strip(kids(q)[-1])["kind"] == "LambdaExpr":
                    ps = [p for p in kids(self.lam_op(strip(kids(q)[-1]))) if p["kind"] == "ParmVarDecl"]
                    for p, a in zip(ps, kids(n)[2:]):
                        if self.scalar_ref(p) and strip(a)["kind"] == "DeclRefExpr": self.boxed.add(strip(a)["referencedDecl"]["id"])
            for c in kids(n): go(c, inside)
        go(next(c for c in kids(d) if c["kind"] == "CompoundStmt"), None)
    def scalar_ref(self, p):
        q = p["type"]["qualType"]
        return q.endswith("&") and not q.endswith("&&") and not q.startswith("const") and " const " not in q and self.is_value(self.ty_quiet(p["type"]))
    def function(self, d):
        self.done.add(d["id"]); f = self.file_of.get(d["id"]); self.text = self.read(f); self.fn = d["name"]; self.local = set(); self.subst = {}; self.subst_deps = {}; self.lams = {}; self.lam_done = {}; self.extra = []; self.loop_inc = [None]; self.scope_names = {}
        for x in walk(d):
            if x.get("kind") in ("VarDecl", "ParmVarDecl", "BindingDecl", "DecompositionDecl"): self.local.add(x["id"]); self.decls[x["id"]] = x
        ps = [p for p in kids(d) if p["kind"] == "ParmVarDecl"]
        for p in ps:
            if self.scalar_ref(p): self.ref_params.add(p["id"]); self.boxed.add(p["id"])
        self.analyse(d); own = self.parent.get(d["id"]); args = []; self.self_type = None
        if own and own.get("kind") == "CXXRecordDecl" and d.get("storageClass") != "static": self.self_type = self.sname(own); args.append(("self", self.self_type))
        self.lines = []; self.ind = 1; pre = []
        for p in ps:
            t = self.lty(p); n = self.uniq(p) if p.get("name") else "unused"; args.append((n, "[" + t + "]" if p["id"] in self.ref_params else t))
            if p["id"] in self.mut and p["id"] not in self.ref_params: pre.append((p, n))
        args = self.muts([x for x in pre if x[0]["id"] not in self.boxed], args)
        for p, n in pre:
            if p["id"] in self.boxed: args = [("from_" + n if a == n else a, t) for a, t in args]; self.emit(f"let {n} = [from_{n}]")
        rt = self.ty(d["type"]["qualType"].split("(")[0].strip()) if d["kind"] != "CXXConstructorDecl" else ""
        if d["type"]["qualType"].startswith("auto"): rt = self.ret_type(d)
        if d["type"]["qualType"].split("(")[0].strip().endswith("*") and rt[:1] not in "[" and rt != "str": rt += "?"
        self.ret = rt; body = next(c for c in kids(d) if c["kind"] == "CompoundStmt"); b = d["range"]["begin"]; o = b.get("expansionLoc", b).get("offset", 0)
        head = []; t = self.text[:o].decode(errors="replace").split("\n")
        if t and t[-1].strip() == "": t.pop()
        while t and t[-1].strip().startswith("//"): head.insert(0, t.pop().strip())
        self.last = body["range"]["begin"].get("offset", 0); self.block(body)
        for k, a, r, l in self.extra: self.out.append(self.fn_text(k, a, r, l))
        self.out.append("\n".join(head + [self.fn_text(self.fname(d), args, rt, self.lines)]))
    # ---- a row of numbers for each struct that crosses to C++
    def rows(self, byname, w):
        done = {}; out = []; cpp = []
        def rd(t):
            if t == "f32": return "_f32(r)"
            if t == "f64": return "_f64(r)"
            if t == "bool": return "_f64(r)!=0.0"
            if t in ("int", "u32", "u8", "u16"): return "_int(r)"
            if t == "long": return "_long(r)"
            if t == "str": return "_text(r)"
            if t.startswith("vec"): return t + "(" + ", ".join(["_f32(r)"] * int(t[3])) + ")"
            if t in self.enum_names(): return f"_{snake(t)}(r)"
            if t.startswith("["): return f"_list(r, r => {rd(t[1:-1])})"
            if t.startswith("{"): return f"_table(r, r => {rd(t.split(': ', 1)[1][:-1])})"
            need("read", t); return f"_read_{snake(t)}(r)"
        def wr(t, x):
            if t == "f32": return [f"push(o, f64({x}))"]
            if t == "f64": return [f"push(o, {x})"]
            if t == "bool": return [f"push(o, {x} ? 1.0 : 0.0)"]
            if t in ("int", "u32", "u8", "u16", "long"): return [f"push(o, f64({x}))"]
            if t == "str": return [f"_put_text(o, {x})"]
            if t.startswith("vec"): return [f"push(o, f64({x}.{q}))" for q in "xyzw"[:int(t[3])]]
            if t in self.enum_names(): return [f"push(o, f64(ordinal_{snake(t)}({x})))"]
            if t.startswith("["): return [f"push(o, f64(len({x})))", f"for x in {x} {{"] + ["\t" + q for q in wr(t[1:-1], "x")] + ["}"]
            need("write", t); return [f"_write_{snake(t)}(o, {x})"]
        todo = []
        def need(k, t):
            if (k, t) not in done: done[(k, t)] = 1; todo.append((k, t))
        for t in w.get("in", []): need("read", t)
        for t in w.get("out", []): need("write", t)
        seen = set()
        while todo:
            k, t = todo.pop(0); r = byname.get(t)
            if t.startswith("Pair"):
                a, b = self.pairs[t]
                if k == "write": out.append(f"fn _write_{snake(t)}(o: [f64], x: {t}) {{\n" + "\n".join("\t" + q for q in wr(a, "x.a") + wr(b, "x.b")) + "\n}")
                else: out.append(f"fn _read_{snake(t)}(r: Row) -> {t} {{\n\treturn {t} {{ a: {rd(a)}, b: {rd(b)} }}\n}}")
                continue
            if r is None: out.append(f"// TODO row of {t}"); continue
            fs = [f for f in self.fields(r) if f["name"] not in w.get("skip", {}).get(t, [])]
            if k == "read": out.append(f"fn _read_{snake(t)}(r: Row) -> {t} {{\n\treturn {t} {{ " + ", ".join(f"{snake(f['name'])}: " + ("long(_f64(r))" if self.fty(f) == "long" and "64" not in self.cty(f["type"]) and "long" not in self.cty(f["type"]) else rd(self.fty(f))) for f in fs) + " }\n}")
            else: out.append(f"fn _write_{snake(t)}(o: [f64], x: {t}) {{\n" + "\n".join("\t" + q for f in fs for q in wr(self.fty(f), "x." + snake(f["name"]))) + "\n}")
            if t not in seen: seen.add(t); cpp.append(f"template <class R> void fields(R& r, {w.get('const', '')}{r['q']}& x) {{\n\t" + " ".join(f"r(x.{f['name']});" for f in fs) + "\n}")
        for t in sorted(self.enum_names()):
            if any(f"_{snake(t)}(r)" in q for q in out):
                e = next(e for e in self.enums.values() if self.ename(e) == t); vs = [q["name"] for q in kids(e) if q["kind"] == "EnumConstantDecl"]
                out.append(f"fn _{snake(t)}(r: Row) -> {t} {{\n\treturn match _int(r) {{\n" + "\n".join(f"\t\t{i} => {t}.{v}" for i, v in list(enumerate(vs))[1:]) + f"\n\t\t_ => {t}.{vs[0]}\n\t}}\n}}")
        open(w["cpp"], "w").write("\n".join(cpp[::-1]) + "\n"); return out
    def fn_text(self, k, a, r, l):
        gs = []
        for n, t in a:
            if gs and gs[-1][1] == t: gs[-1][0].append(n)
            else: gs.append(([n], t))
        return f"fn {k}({', '.join(', '.join(n) + ': ' + t for n, t in gs)}){' -> ' + r if r else ''} {{\n" + "\n".join(l) + "\n}"
    def struct_text(self, r):
        n = self.cfg.get("rename", {}).get(r["name"], r["name"]); self.text = self.read(self.file_of.get(r["id"])); self.local = set(); fs = self.fields(r)
        body = "\n".join(f"\t{snake(f['name'])}: {self.fty(f)}" for f in fs); s = f"{'value ' if self.rec_value(r) else ''}struct {n} {{\n{body}\n}}"
        return s, n, fs
    def fty(self, f):
        if f["name"] in self.cfg.get("named", {}): return self.cfg["named"][f["name"]]
        t = self.ty(f["type"]); return self.item(f["type"]) if t == "int" and self.rec_value and False else t
    def run(self):
        c = self.cfg; self.fn_names = set(c.get("reserved", [])); self.fids = {}; self.done = set(); self.queue = []; self.globals = {}; self.ref_params = set(); self.text = b""; self.local = set()
        for n in c["take"]:
            cls, _, m = n.rpartition("::")
            for f in self.funcs.get(m, []):
                own = self.parent.get(f["id"]); on = own.get("name") if own else None
                if cls and on != cls: continue
                if not cls and own and own.get("kind") == "CXXRecordDecl": continue
                self.want(f)
        while self.queue: self.function(self.queue.pop(0))
        types = []; seen = set(); made = set(); byname = {}
        for r in self.records.values(): byname.setdefault(self.cfg.get("rename", {}).get(r["q"], self.cfg.get("rename", {}).get(r["name"], r["name"])), r)
        given = c.get("given", []); fns = []
        while True:
            left = [r for r in self.used_structs if r["q"] not in seen]
            if left:
                for r in left: seen.add(r["q"]); types.append(self.struct_text(r)[0])
                continue
            left = [("new", t) for t in self.need_new] + [("copy", t) for t in self.need_copy] + [("same", t) for t in self.need_same]
            left = sorted(x for x in left if x not in made)
            if not left: break
            for k, t in left:
                made.add((k, t)); r = byname.get(t)
                if not r or t in given: continue
                self.text = self.read(self.file_of.get(r["id"])); fs = self.fields(r)
                if k == "new": fns.append(f"fn new_{snake(t)}() -> {t} {{\n\treturn {t} {{ " + ", ".join(f"{snake(f['name'])}: {self.default(f)}" for f in fs) + " }\n}")
                if k == "copy": fns.append(f"fn copy_{snake(t)}(x: {t}) -> {t} {{\n\treturn {t} {{ " + ", ".join(f"{snake(f['name'])}: {self.copy(self.fty(f), 'x.' + snake(f['name'])) if not self.is_value(self.fty(f)) else 'x.' + snake(f['name'])}" for f in fs) + " }\n}")
                if k == "same": fns.append(f"fn same_{snake(t)}(a, b: {t}) -> bool {{\n\treturn " + "&&".join(self.same(self.fty(f), "a." + snake(f["name"]), "b." + snake(f["name"])) for f in fs) + "\n}")
        types += fns
        if c.get("rows"): types += self.rows(byname, c["rows"])
        if c.get("prelude"): types.insert(0, open(c["prelude"]).read())
        text = "\n\n".join(types + self.out)
        en = []
        for n, e in sorted({self.ename(x): x for x in self.enums.values() if re.search(r"\b" + self.ename(x) + r"\b", text)}.items()):
            vs = [q["name"] for q in kids(e) if q["kind"] == "EnumConstantDecl"]
            if n in c.get("given", []): continue
            en.append(f"enum {n} {{ {', '.join(vs)} }}")
            if f"ordinal_{snake(n)}(" in text: en.append(f"fn ordinal_{snake(n)}(x: {n}) -> int {{\n\treturn match x {{\n" + "\n".join(f"\t\t{n}.{v} => {i}" for i, v in enumerate(vs)) + "\n\t}\n}")
            if f"{snake(n)}_of(" in text: en.append(f"fn {snake(n)}_of(x: int) -> {n} {{\n\treturn match x {{\n" + "\n".join(f"\t\t{i} => {n}.{v}" for i, v in list(enumerate(vs))[1:]) + f"\n\t\t_ => {n}.{vs[0]}\n\t}}\n}}")
        for k, (x, y) in getattr(self, "pairs", {}).items(): en.append(f"value struct {k} {{\n\ta: {x}\n\tb: {y}\n}}")
        uses = sorted(set(c.get("uses", []) + (["math"] if self.math else [])))
        head = c.get("head", ""); text = "\n\n".join(([head + "\n" + "\n".join("use " + u for u in uses)] if uses or head else []) + (["\n".join(g for g in self.globals.values())] if self.globals else []) + en + [text]) + "\n"
        if c.get("fix"):
            for a, b in c["fix"]: text = text.replace(a, b)
        if c.get("hand"):   # functions written by hand stand for the translated ones of the same name
            h = open(c["hand"]).read()
            for k in re.findall(r"^fn (\w+)[(\[]", h, re.M) + c.get("drop", []): text = re.sub(r"(?:^//[^\n]*\n)*^fn " + k + r"[(\[].*?^\}\n\n?", "", text, flags=re.M | re.S)
            text += "\n" + h
        for a, b in c.get("swap", []):
            if a not in text: print("swap not found:", a[:60])
            text = text.replace(a, b)
        open(c["out"], "w").write(text); print(f"{len(self.done)} functions, {text.count(chr(10))} lines, {len(re.findall('TODO', text))} TODO")

t = Tr(json.load(open(sys.argv[1]))); t.run()
