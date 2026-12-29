#!/usr/bin/env python3
"""The mock of api.c: every message goes to `dispatch` with its arguments as cells."""
import re
from pathlib import Path
src = (Path(__file__).resolve().parents[5] / "engine/gfx/metal/fledge/messages.txt").read_text()
STR = {"S": 3, "O": 3, "R": 6, "N": 2, "C": 4, "V": 6, "K": 4, "Z": 2}
DBL = set("CVZ")
CT = {"o": "void*", "p": "void*", "l": "int64_t", "b": "bool", "c": "int64_t", "f": "float", "d": "double"}
RT = {"new": "void*", "get": "void*", "raw": "void*", "p": "void*", "l": "int64_t", "b": "bool", "d": "double", "-": "void"}
out = ['#include "mock.h"', 'extern "C" {']
for line in src.splitlines():
    m = re.match(r"(\w+) = (class \w+ )?(\S+)(?: ([a-zA-Z]+))?(?: -> (\w+))?$", line)
    if not m or line.startswith("const"): continue
    name, cls, sel, args, res = m.groups()
    if cls: raise SystemExit(line)
    args, res = args or "", res or "-"
    ps, vs, types = [], [], ""
    for a in args:
        for _ in range(STR.get(a, 1)):
            i = len(ps)
            t = CT[a] if a in CT else ("double" if a in DBL else "int64_t")
            ps.append(f"{t} a{i}")
            vs.append(f"V(a{i})")
            types += {"void*": "o" if a == "o" else "p", "int64_t": "l", "bool": "l", "float": "d", "double": "d"}[t]
    call = f'dispatch(o, "{sel}", "{types}", {{{", ".join(vs)}}}, "{res}")'
    ret = {"void": "", "void*": "return (void*)", "int64_t": "return ", "bool": "return 0 != ", "double": "return D"}[RT[res]]
    body = f"{ret}({call})" if RT[res] == "double" else f"{ret}{call}"
    out.append(f'{RT[res]} nemi_mtl_{name}({", ".join(["void* o"] + ps)}) {{ {body}; }}')
out.append("}")
Path("messages.gen.cpp").write_text("\n".join(out) + "\n")
