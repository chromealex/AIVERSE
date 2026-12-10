#!/usr/bin/env python3
"""Front-end cost of headers and of a precompiled header, measured with a real unit's flags.

  header_cost.py --compile-commands JSON --unit SOURCE --header H [--pch] [--out DIR] [--jobs N]

Takes the compile command of SOURCE (a path ending, e.g. apps/client/ClientUi.cpp) and
  1. compiles a stub "#include <H>" and one stub per direct #include of H (-fsyntax-only), printing
     peak memory and CPU of each: what every unit including H pays for that include;
  2. with --pch, builds H as a clang precompiled header with the same flags and compiles SOURCE
     with and without -include-pch, printing peak memory and CPU of both.
The build tree is not modified; everything goes to DIR.
"""
import argparse, json, os, re, shlex, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tu_memory as tm


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--compile-commands", required=True)
    p.add_argument("--unit", required=True)
    p.add_argument("--header", required=True)
    p.add_argument("--root", required=True, help="source root (include base of HEADER)")
    p.add_argument("--pch", action="store_true")
    p.add_argument("--out", required=True)
    p.add_argument("--jobs", type=int, default=4)
    a = p.parse_args()
    cc = json.load(open(a.compile_commands))
    ent = [e for e in cc if e["file"].endswith(a.unit)]
    if not ent:
        print("unit not found"); return 2
    e = ent[0]
    args = tm.strip_launcher(e.get("arguments") or shlex.split(e["command"]))
    i = args.index("-o")
    base = args[:i] + args[i + 2:]
    base = [x for x in base if x != "-c" and x != e["file"] and not x.endswith(a.unit)]
    os.makedirs(a.out, exist_ok=True)
    hdr = os.path.join(a.root, a.header)
    incs = [a.header] + re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', open(hdr).read(), re.M)

    def stub(item):
        idx, inc = item
        path = os.path.join(a.out, "stub_%03d.cpp" % idx)
        with open(path, "w") as f:
            f.write('#include "%s"\n' % inc if not inc.startswith("<") else "#include %s\n" % inc)
        # Includes relative to the header's own directory (#include "X.h" next to it).
        cmd = base + ["-I" + os.path.dirname(hdr), "-fsyntax-only", path]
        rss, cpu, wall, st = tm.run_measured(cmd, e["directory"])
        return inc, rss, cpu, st

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows = list(ex.map(stub, enumerate(incs)))
    print("Header cost (-fsyntax-only stub, flags of %s):" % a.unit)
    first = rows[0]
    print("  %-70s %6.2f GiB %6.1f s%s" % ("[all] " + first[0], tm.gib(first[1]), first[2], "" if first[3] == 0 else " !"))
    for inc, rss, cpu, st in sorted(rows[1:], key=lambda r: -r[2]):
        print("  %-70s %6.2f GiB %6.1f s%s" % (inc, tm.gib(rss), cpu, "" if st == 0 else " !"))

    if a.pch:
        pch = os.path.join(a.out, "header.pch")
        mk = base + ["-I" + os.path.dirname(hdr), "-x", "c++-header", "-fpch-instantiate-templates", hdr, "-o", pch]
        rss, cpu, wall, st = tm.run_measured(mk, e["directory"])
        print("PCH build: %.2f GiB %.1f s rc %d, %.0f MB" % (tm.gib(rss), cpu, st, os.path.getsize(pch) / 1e6 if os.path.exists(pch) else 0))
        for name, extra in (("no pch", []), ("pch", ["-include-pch", pch])):
            cmd = base + extra + ["-c", e["file"], "-o", os.path.join(a.out, "unit_%s.o" % name.replace(" ", "_"))]
            rss, cpu, wall, st = tm.run_measured(cmd, e["directory"])
            print("  %-8s %s: %.2f GiB %.1f s rc %d" % (name, a.unit, tm.gib(rss), cpu, st))
    return 0


if __name__ == "__main__":
    sys.exit(main())
