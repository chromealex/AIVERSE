#!/usr/bin/env python3
"""Per-translation-unit compiler memory and time for AIVERSE builds.

Subcommands (Python 3.8+, macOS / Linux):

  launch --log FILE -- <compiler> <args...>
      CMake compiler launcher. Runs the compiler, then appends one JSON line with the
      object file, peak resident memory (bytes), wall and CPU seconds to FILE. Exit code
      and output are the compiler's. Configure with, for example:
        -DCMAKE_CXX_COMPILER_LAUNCHER="python3;<repo>/tools/buildmem/tu_memory.py;launch;--log;<file>;--"
      (same for CMAKE_C/OBJC/OBJCXX_COMPILER_LAUNCHER). AIVERSE_COMPILER_CACHE is then skipped.

  report LOG [--top N] [--root DIR]
      Top N translation units by peak memory, totals and the distribution.

  trace --compile-commands JSON --log LOG [--top N] [--out DIR] [--jobs N]
      Recompiles the top N units of LOG (by peak memory) with clang -ftime-trace into DIR
      (the build tree is not touched) and summarises where the time goes: front end
      (parsing, headers, template instantiation) or back end (optimisation, code generation),
      the heaviest headers and the preprocessed size.

  variants --compile-commands JSON --log LOG --variant NAME:REMOVE:ADD [...] [--top N] [--out DIR]
      Recompiles the top N units of LOG once per variant into DIR and prints peak memory and
      CPU time of each. REMOVE is a comma list of flags dropped from the command, ADD a
      space-separated list appended (e.g. "lines:-g:-gline-tables-only"). "base::" is the
      unchanged command. Units run one at a time per variant so the numbers are comparable.

  sample --out FILE [--interval S] -- <command...>
      Runs a command (a build) and records the summed resident memory of all compiler
      processes every S seconds; prints the peak and how many compilers ran at that moment.
"""
import argparse
import json
import os
import shlex
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

IS_MAC = sys.platform == "darwin"


def maxrss_bytes(ru):
    # ru_maxrss: bytes on macOS, KiB on Linux.
    return int(ru.ru_maxrss) if IS_MAC else int(ru.ru_maxrss) * 1024


def object_of(args):
    for i, a in enumerate(args):
        if a == "-o" and i + 1 < len(args):
            return args[i + 1]
        if a.startswith("-o") and len(a) > 2 and not a.startswith("-object"):
            return a[2:]
    return ""


def source_of(args):
    for a in reversed(args):
        if a.endswith((".cpp", ".cc", ".cxx", ".c", ".mm", ".m")) and not a.startswith("-"):
            return a
    return ""


def cmd_launch(argv):
    log = None
    if len(argv) >= 2 and argv[0] == "--log":
        log, argv = argv[1], argv[2:]
    if argv and argv[0] == "--":
        argv = argv[1:]
    if not argv:
        print("tu_memory launch: no compiler command", file=sys.stderr)
        return 2
    t0 = time.time()
    proc = subprocess.Popen(argv)
    _, status, ru = os.wait4(proc.pid, 0)
    wall = time.time() - t0
    rc = os.waitstatus_to_exitcode(status) if hasattr(os, "waitstatus_to_exitcode") else (status >> 8)
    if log:
        rec = {
            "obj": object_of(argv),
            "src": source_of(argv),
            "rss": maxrss_bytes(ru),
            "wall": round(wall, 3),
            "cpu": round(ru.ru_utime + ru.ru_stime, 3),
            "rc": rc,
            "cwd": os.getcwd(),
        }
        line = json.dumps(rec) + "\n"
        fd = os.open(log, os.O_WRONLY | os.O_APPEND | os.O_CREAT, 0o644)
        try:
            os.write(fd, line.encode())
        finally:
            os.close(fd)
    return rc


def load(log):
    recs = []
    with open(log) as f:
        for line in f:
            line = line.strip()
            if line:
                try:
                    recs.append(json.loads(line))
                except ValueError:
                    pass
    return recs


def rel(path, root):
    if root and path.startswith(root.rstrip("/") + "/"):
        return path[len(root.rstrip("/")) + 1:]
    return path


def gib(b):
    return b / (1024.0 ** 3)


def cmd_report(a):
    recs = load(a.log)
    if not recs:
        print("no records")
        return 1
    recs.sort(key=lambda r: -r["rss"])
    rss = [r["rss"] for r in recs]
    print("units: %d  total CPU: %.0f s  sum of wall: %.0f s" % (len(recs), sum(r["cpu"] for r in recs), sum(r["wall"] for r in recs)))
    srt = sorted(rss)
    def pct(p):
        return srt[min(len(srt) - 1, int(p * len(srt)))]
    print("peak RSS GiB: max %.2f  p99 %.2f  p90 %.2f  median %.2f  mean %.2f" % (
        gib(srt[-1]), gib(pct(0.99)), gib(pct(0.90)), gib(pct(0.5)), gib(sum(rss) / len(rss))))
    buckets = [0.25, 0.5, 0.75, 1.0, 1.5, 2.0, 3.0, 4.0, 1e9]
    lo = 0.0
    for hi in buckets:
        n = sum(1 for b in rss if lo <= gib(b) < hi)
        print("  %5.2f-%-5s GiB: %d" % (lo, ("%.2f" % hi) if hi < 1e8 else "inf", n))
        lo = hi
    print("\nTop %d by peak RSS:" % a.top)
    print("%8s %8s %8s  %s" % ("RSS GiB", "wall s", "cpu s", "source (object)"))
    for r in recs[: a.top]:
        print("%8.2f %8.1f %8.1f  %s  (%s)" % (gib(r["rss"]), r["wall"], r["cpu"], rel(r["src"], a.root), os.path.basename(os.path.dirname(r["obj"]))))
    dup = {}
    for r in recs:
        dup.setdefault(rel(r["src"], a.root), []).append(r)
    multi = sorted(((k, v) for k, v in dup.items() if len(v) > 1), key=lambda kv: -sum(x["cpu"] for x in kv[1][1:]))
    if multi:
        extra = sum(sum(x["cpu"] for x in v[1:]) for _, v in multi)
        print("\nSources compiled more than once: %d (extra CPU %.0f s)" % (len(multi), extra))
        for k, v in multi[:20]:
            print("  x%d %6.0f s  %s" % (len(v), sum(x["cpu"] for x in v), k))
    if a.json:
        with open(a.json, "w") as f:
            json.dump(recs, f)
    return 0


# ---------------------------------------------------------------- time trace

def summarize_trace(path, root):
    with open(path) as f:
        data = json.load(f)
    ev = data.get("traceEvents", data if isinstance(data, list) else [])
    tot = {}
    sources = {}
    inst = {}
    # Clang 17+ writes "Source" as async begin/end pairs ("b" / "e"), older clang as complete events.
    open_src = {}
    for e in ev:
        if e.get("ph") in ("b", "e") and e.get("name") == "Source":
            key = (e.get("id"), e.get("tid"))
            if e["ph"] == "b":
                open_src.setdefault(key, []).append((e.get("ts", 0), e.get("args", {}).get("detail", "")))
            elif open_src.get(key):
                ts, d = open_src[key].pop()
                sources[d] = max(sources.get(d, 0), (e.get("ts", 0) - ts) / 1e6)
            continue
        if e.get("ph") != "X":
            continue
        name = e.get("name", "")
        dur = e.get("dur", 0) / 1e6
        if name.startswith("Total "):
            tot[name[6:]] = tot.get(name[6:], 0) + dur
        elif name == "Source":
            d = e.get("args", {}).get("detail", "")
            sources[d] = max(sources.get(d, 0), dur)
        elif name in ("InstantiateFunction", "InstantiateClass"):
            d = e.get("args", {}).get("detail", "")
            key = d.split("<")[0]
            inst[key] = inst.get(key, 0) + dur
    return tot, sources, inst


def cmd_trace(a):
    recs = load(a.log)
    recs.sort(key=lambda r: -r["rss"])
    cc = json.load(open(a.compile_commands))
    by_obj = {}
    for e in cc:
        args = e.get("arguments") or shlex.split(e["command"])
        obj = object_of(args)
        full = obj if os.path.isabs(obj) else os.path.normpath(os.path.join(e["directory"], obj))
        by_obj[full] = (e, args)
    os.makedirs(a.out, exist_ok=True)
    jobs = []
    seen = set()
    for r in recs:
        obj = r["obj"] if os.path.isabs(r["obj"]) else os.path.normpath(os.path.join(r["cwd"], r["obj"]))
        if obj not in by_obj or r["src"] in seen:
            continue
        seen.add(r["src"])
        jobs.append((r, by_obj[obj]))
        if len(jobs) >= a.top:
            break

    def run(item):
        idx, (r, (e, args)) = item
        args = list(args)
        # Drop any launcher in front of the compiler (ccache / this script).
        while args and not os.path.basename(args[0]).startswith(("clang", "c++", "cc", "g++", "gcc")):
            if "--" in args:
                args = args[args.index("--") + 1:]
                break
            args = args[1:]
        stem = os.path.join(a.out, "%02d_%s" % (idx, os.path.basename(r["src"])))
        out = list(args)
        i = out.index("-o")
        out[i + 1] = stem + ".o"
        out += ["-ftime-trace", "-ftime-trace-granularity=%d" % a.granularity]
        t0 = time.time()
        p = subprocess.run(out, cwd=e["directory"], stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
        wall = time.time() - t0
        pp = list(args)
        j = pp.index("-o")
        del pp[j:j + 2]
        pp = [x for x in pp if x != "-c"] + ["-E", "-P", "-o", "-"]
        q = subprocess.run(pp, cwd=e["directory"], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
        objsize = os.path.getsize(stem + ".o") if os.path.exists(stem + ".o") else 0
        trace = stem + ".json"
        if not os.path.exists(trace):
            # clang names the trace after the object file.
            cand = os.path.splitext(stem + ".o")[0] + ".json"
            trace = cand if os.path.exists(cand) else ""
        return r, p.returncode, wall, len(q.stdout), objsize, trace

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        results = list(ex.map(run, enumerate(jobs)))
    for r, rc, wall, ppsize, objsize, trace in results:
        print("\n=== %s  peak %.2f GiB, build wall %.1f s; trace wall %.1f s, preprocessed %.1f MB, object %.1f MB%s" % (
            rel(r["src"], a.root), gib(r["rss"]), r["wall"], wall, ppsize / 1e6, objsize / 1e6, "" if rc == 0 else " (rc %d)" % rc))
        if not trace:
            print("  (no -ftime-trace output)")
            continue
        tot, sources, inst = summarize_trace(trace, a.root)
        keys = ["ExecuteCompiler", "Frontend", "Backend", "Source", "ParseClass", "InstantiateFunction", "InstantiateClass",
                "PerformPendingInstantiations", "CodeGen Function", "OptModule", "CodeGenPasses", "DebugType", "DebugFunction"]
        print("  " + "  ".join("%s %.1f" % (k, tot[k]) for k in keys if k in tot))
        top_src = sorted(sources.items(), key=lambda kv: -kv[1])
        print("  heaviest includes (inclusive s): " + "; ".join("%s %.2f" % (os.path.basename(k), v) for k, v in top_src[:8]))
        if a.root:
            own = [(k, v) for k, v in top_src if k.startswith(a.root.rstrip("/") + "/")][:10]
            print("  heaviest repository headers (inclusive s): " + "; ".join("%s %.2f" % (rel(k, a.root), v) for k, v in own))
        top_inst = sorted(inst.items(), key=lambda kv: -kv[1])[:6]
        print("  heaviest instantiations (s): " + "; ".join("%s %.2f" % (k[:80], v) for k, v in top_inst))
    return 0


def strip_launcher(args):
    while args and not os.path.basename(args[0]).startswith(("clang", "c++", "cc", "g++", "gcc")):
        if "--" in args:
            return args[args.index("--") + 1:]
        args = args[1:]
    return args


def top_units(a):
    recs = load(a.log)
    recs.sort(key=lambda r: -r["rss"])
    cc = json.load(open(a.compile_commands))
    by_obj = {}
    for e in cc:
        args = e.get("arguments") or shlex.split(e["command"])
        obj = object_of(args)
        full = obj if os.path.isabs(obj) else os.path.normpath(os.path.join(e["directory"], obj))
        by_obj[full] = (e, args)
    out, seen = [], set()
    for r in recs:
        obj = r["obj"] if os.path.isabs(r["obj"]) else os.path.normpath(os.path.join(r["cwd"], r["obj"]))
        if obj not in by_obj or r["src"] in seen:
            continue
        seen.add(r["src"])
        out.append((r, by_obj[obj]))
        if len(out) >= a.top:
            break
    return out


def run_measured(args, cwd):
    t0 = time.time()
    proc = subprocess.Popen(args, cwd=cwd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    _, status, ru = os.wait4(proc.pid, 0)
    return maxrss_bytes(ru), ru.ru_utime + ru.ru_stime, time.time() - t0, status


def cmd_variants(a):
    variants = []
    for v in a.variant:
        name, rem, add = (v.split(":", 2) + ["", ""])[:3]
        variants.append((name, [x for x in rem.split(",") if x], [x for x in add.split(" ") if x]))
    os.makedirs(a.out, exist_ok=True)
    units = top_units(a)
    sums = {n: [0, 0.0, 0] for n, _, _ in variants}

    def one(item):
        idx, (r, (e, args)) = item
        args = strip_launcher(list(args))
        row = []
        for name, rem, add in variants:
            cmd = [x for x in args if x not in rem] + add
            i = cmd.index("-o")
            cmd[i + 1] = os.path.join(a.out, "%02d_%s.%s.o" % (idx, os.path.basename(r["src"]), name))
            rss, cpu, wall, st = run_measured(cmd, e["directory"])
            size = os.path.getsize(cmd[i + 1]) if os.path.exists(cmd[i + 1]) else 0
            row.append((name, rss, cpu, size, st))
        return r, row

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        results = list(ex.map(one, enumerate(units)))
    print("%-48s " % "unit" + " ".join("%22s" % n for n, _, _ in variants))
    print("%-48s " % "" + " ".join("%22s" % "GiB / cpu s / obj MB" for _ in variants))
    for r, row in results:
        cells = []
        for name, rss, cpu, size, st in row:
            cells.append("%22s" % ("%.2f / %.0f / %.0f%s" % (gib(rss), cpu, size / 1e6, "" if st == 0 else " !")))
            if st == 0:
                sums[name][0] += rss
                sums[name][1] += cpu
                sums[name][2] += size
        print("%-48s " % rel(r["src"], a.root)[-48:] + " ".join(cells))
    print("%-48s " % "SUM" + " ".join("%22s" % ("%.1f / %.0f / %.0f" % (gib(sums[n][0]), sums[n][1], sums[n][2] / 1e6)) for n, _, _ in variants))
    return 0


# ---------------------------------------------------------------- sampler

COMPILERS = ("clang", "clang++", "cc1plus", "cc1", "c++", "g++", "gcc", "cc")


def sample_once():
    out = subprocess.run(["ps", "-A", "-o", "rss=,comm="], stdout=subprocess.PIPE, universal_newlines=True).stdout
    total = 0
    n = 0
    for line in out.splitlines():
        parts = line.strip().split(None, 1)
        if len(parts) != 2:
            continue
        comm = os.path.basename(parts[1].strip())
        if comm in COMPILERS:
            total += int(parts[0]) * 1024
            n += 1
    return total, n


def cmd_sample(a, cmd):
    if cmd and cmd[0] == "--":
        cmd = cmd[1:]
    t0 = time.time()
    proc = subprocess.Popen(cmd)
    peak = (0, 0, 0.0)
    with open(a.out, "w") as f:
        while proc.poll() is None:
            total, n = sample_once()
            t = time.time() - t0
            f.write("%.1f %d %d\n" % (t, total, n))
            if total > peak[0]:
                peak = (total, n, t)
            time.sleep(a.interval)
    print("SAMPLE: wall %.0f s, peak compiler RSS %.2f GiB with %d compilers at %.0f s" % (time.time() - t0, gib(peak[0]), peak[1], peak[2]))
    return proc.returncode


def main():
    if len(sys.argv) >= 2 and sys.argv[1] == "launch":
        return cmd_launch(sys.argv[2:])
    if len(sys.argv) >= 2 and sys.argv[1] == "sample":
        sp = argparse.ArgumentParser(prog="tu_memory.py sample")
        sp.add_argument("--out", required=True)
        sp.add_argument("--interval", type=float, default=2.0)
        rest = sys.argv[2:]
        split = rest.index("--") if "--" in rest else len(rest)
        a = sp.parse_args(rest[:split])
        return cmd_sample(a, rest[split:])
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd")
    r = sub.add_parser("report")
    r.add_argument("log")
    r.add_argument("--top", type=int, default=30)
    r.add_argument("--root", default="")
    r.add_argument("--json", default="")
    t = sub.add_parser("trace")
    t.add_argument("--compile-commands", required=True)
    t.add_argument("--log", required=True)
    t.add_argument("--top", type=int, default=10)
    t.add_argument("--out", required=True)
    t.add_argument("--jobs", type=int, default=4)
    t.add_argument("--granularity", type=int, default=2000)
    t.add_argument("--root", default="")
    v = sub.add_parser("variants")
    v.add_argument("--compile-commands", required=True)
    v.add_argument("--log", required=True)
    v.add_argument("--variant", action="append", required=True)
    v.add_argument("--top", type=int, default=20)
    v.add_argument("--out", required=True)
    v.add_argument("--jobs", type=int, default=4)
    v.add_argument("--root", default="")
    a = p.parse_args()
    if a.cmd == "variants":
        return cmd_variants(a)
    if a.cmd == "report":
        return cmd_report(a)
    if a.cmd == "trace":
        return cmd_trace(a)
    p.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main())
