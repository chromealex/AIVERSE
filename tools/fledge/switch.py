#!/usr/bin/env python3
"""What the switch from C++ to Fledge waits for: python3 tools/fledge/switch.py [free | blockers | programs | file PATH...]

Reads the lists "Ready, waits for its callers" of docs/fledge and the includes of all C++ and tells

- free: C++ that is written in Fledge and that no C++ needs any more, except tests and other such files. It can go now.
- blockers (default): files that are not in Fledge yet, by the number of ready lines that wait for them.
- programs: each program with the C++ under it, how much of that is not written in Fledge, and what only this program needs;
- file PATH: who holds this file, and through which names.

A .cpp belongs to the header of the same name; one without such a header belongs to the headers that declare what it defines.
An include of a file whose names neither the includer nor who gets it through the includer uses is no hold: `stale` in the output. It is a reading of text, not a
compiler: build before you push."""
import collections
import fnmatch
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progress

ROOTS = ("", "engine/", "libraries/include/")
CODE = re.compile(r"\.(cpp|cc|c|h|hpp|inl|mm|m)$")
OUT = re.compile(r"(^|/)(third_party|generated|docs|site|skills)/")
TEST = re.compile(r"(^|/)tests?/")
INCLUDE = re.compile(r'^[ \t]*#[ \t]*(?:include|import)[ \t]*["<]([^">]+)[">]', re.M)
NOISE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', re.S)
NAMES = (
    re.compile(r"\b(?:struct|class|union|enum(?:\s+(?:class|struct))?|concept)\s+(?:alignas\([^)]*\)\s*|\[\[[^\]]*\]\]\s*)?(\w+)\s*(?:final\s*)?(?:[:{]|=)"),
    re.compile(r"\busing\s+(\w+)\s*="),
    re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)", re.M),
    re.compile(r"^(?:\t| {0,4})?(?:template\s*<[^;{]*>\s*)?(?:(?:inline|constexpr|static|extern|const|consteval|friend|\[\[\w+\]\])\s+)*[\w:<>,*& \[\]]+?[\s*&](\w+)\s*\([^;{}]*\)[^;{}]*[;{]", re.M),
    re.compile(r"\b(?:constexpr|inline|extern|const)\s[^;(){}=]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*[={;]"),
)
MEMBER = re.compile(r"^[\w:<>,*& \[\]]*?\b(\w+)::~?(\w+)\s*\(", re.M)
FREE = re.compile(r"^(?!return|else|static|namespace)[\w:<>,*& ]+?[\s*&](\w+)\s*\([^;{}]*\)[^;{}]*\{", re.M)
COMMON = set("if for while switch return operator main sizeof decltype static_assert catch assert get set size begin end data".split())


class Map:
    def __init__(self):
        names = subprocess.check_output(["git", "ls-files"], text=True).split("\n")
        self.files = [n for n in names if CODE.search(n) and not OUT.search(n)]
        known = set(self.files)
        self.text, self.words, self.uses = {}, {}, {}
        for f in self.files:
            with open(f, encoding="utf-8", errors="replace") as h:
                raw = h.read()
            self.uses[f] = set()
            for inc in INCLUDE.findall(raw):
                for base in (os.path.dirname(f) + "/",) + ROOTS:
                    p = os.path.normpath(base + inc)
                    if p in known:
                        self.uses[f].add(p)
                        break
            t = NOISE.sub(" ", raw)
            self.text[f], self.words[f] = t, set(re.findall(r"[A-Za-z_]\w+", t))
        self.used_by = collections.defaultdict(set)
        for f, to in self.uses.items():
            for x in to:
                self.used_by[x].add(f)
        self.lines = {f: progress.lines(open(f, encoding="utf-8", errors="replace").read()) for f in self.files}
        self.defined = {f: self._names(f) for f in self.files}
        self.places = collections.Counter(n for ns in self.defined.values() for n in ns)
        self.held = {}
        self.owners = {f: self._owners(f) for f in self.files if not f.endswith((".h", ".hpp", ".inl"))}
        self.bodies = collections.defaultdict(set)
        for f, hs in self.owners.items():
            for h in hs:
                self.bodies[h].add(f)
        listed = progress.ready_names("HEAD")
        self.ready = {f for f in self.files if not TEST.search(f) and
                      ("/fledge/" in f and not f.startswith("engine/fledge/") or any(fnmatch.fnmatch(f, x) for x in listed))}

    def _names(self, f):
        t = self.text[f]
        return {m for r in NAMES for m in r.findall(t)} - COMMON

    def _owners(self, f):
        """Headers through which others reach this .cpp"""
        stem = os.path.splitext(f)[0]
        out = {h for h in (stem + ".h", stem + ".hpp") if h in self.text}
        if out:
            return out
        t = self.text[f]
        types = {a for a, _ in MEMBER.findall(t)}
        frees = set(FREE.findall(t)) - COMMON
        reach, todo = set(), list(self.uses[f])
        while todo:   # what it includes, two steps deep
            h = todo.pop()
            if h not in reach:
                reach.add(h)
                if h in self.uses[f]:
                    todo += self.uses[h]
        for h in reach:
            if types & self.defined[h] or any(re.search(rf"\b{n}\s*\([^;{{}}]*\)[^;{{}}]*;", self.text[h]) for n in frees & self.defined[h]):
                out.add(h)
        return out

    def needs(self, user, f):
        """Names of f (a header) that user has in its text"""
        return self.defined[f] & self.words[user]

    def holders(self, f):
        """Files that need f: name -> names. A header is held by its includers, a .cpp by those of its headers that stay."""
        if f in self.owners:
            return {h: {"(body)"} for h in self.owners[f]}
        if f not in self.held:
            out, seen, todo = {u: self.needs(u, f) for u in self.used_by[f]}, {f}, [f]
            own = {n for n in self.defined[f] if self.places[n] == 1}
            while todo:   # who gets it through other headers: only by names that nothing else has
                for u in self.used_by[todo.pop()]:
                    if u not in seen:
                        seen.add(u)
                        todo.append(u)
                        if u not in out and own & self.words[u]:
                            out[u] = own & self.words[u]
            self.held[f] = out
        return self.held[f]

    def free(self):
        """The largest set of ready files that nobody outside of it needs"""
        gone = set(self.ready)
        while True:
            keep = {f for f in gone if any(u not in gone and not TEST.search(u) and names for u, names in self.holders(f).items())
                    or (f in self.owners and not self.owners[f])}
            if not keep:
                return gone
            gone -= keep

    def waiting(self):
        """For each file that is not ready: ready files that it holds, straight or through other ready ones"""
        free = self.free()
        held = collections.defaultdict(set)
        for f in self.ready - free:
            seen, todo = {f}, [f]
            while todo:
                for u, names in self.holders(todo.pop()).items():
                    if u in seen or TEST.search(u) or not names:
                        continue
                    seen.add(u)
                    if u in self.ready:
                        todo.append(u)
                    else:
                        held[u].add(f)
        return held

    def under(self, root):
        seen, todo = {root}, [root]
        while todo:
            f = todo.pop()
            for x in self.uses[f] | self.bodies.get(f, set()):
                if x not in seen and not TEST.search(x):
                    seen.add(x)
                    todo.append(x)
        return seen


MAIN = re.compile(r"^\s*(?:extern\s+\"C\"\s+)?(?:int|void)\s+(?:main|wmain|WinMain|wWinMain|android_main|NemiMain)\s*\(", re.M)


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else "blockers"
    m = Map()
    size = lambda fs: sum(m.lines[f] for f in fs)
    if what == "file":
        for f in sys.argv[2:]:
            print(f"{f}: {m.lines[f]} lines, {'ready' if f in m.ready else 'not in Fledge'}")
            for u, names in sorted(m.holders(f).items()):
                state = "test" if TEST.search(u) else "ready" if u in m.ready else "HOLDS"
                print(f"  {state:6} {u}: {', '.join(sorted(names)[:8]) or 'stale'}")
        return
    free = m.free()
    if what == "free":
        for f in sorted(free):
            tests = sorted(u for u in m.used_by[f] if TEST.search(u))
            stale = sorted(u for u in m.used_by[f] if u not in free and not TEST.search(u))
            print(f"{m.lines[f]:6} {f}" + (f"  tests: {' '.join(tests)}" if tests else "") + (f"  stale: {' '.join(stale)}" if stale else ""))
        print(f"{size(free)} lines in {len(free)} files can go; {size(m.ready - free)} lines in {len(m.ready - free)} files wait")
        return
    if what == "programs":
        under = {f: m.under(f) for f in m.files if not TEST.search(f) and MAIN.search(m.text[f])}
        count = collections.Counter(f for fs in under.values() for f in fs)
        print(" under  not in Fledge  alone  program")
        for r, fs in sorted(under.items(), key=lambda x: size(x[1] - m.ready)):
            print(f"{size(fs):6} {size(fs - m.ready):8} {size(f for f in fs if count[f] == 1):6}  {r}")
        rest = [f for f in m.files if not TEST.search(f) and not count[f]]
        print(f"{size(rest)} lines in {len(rest)} files are under no program")
        return
    held = m.waiting()
    only = collections.Counter()
    owner = collections.defaultdict(set)
    for u, fs in held.items():
        for f in fs:
            owner[f].add(u)
    for f, us in owner.items():
        if len(us) == 1:
            only[next(iter(us))] += m.lines[f]
    print(" holds  alone  own  file")
    for u in sorted(held, key=lambda u: -size(held[u]))[:int(sys.argv[2]) if len(sys.argv) > 2 else 60]:
        print(f"{size(held[u]):6} {only[u]:6} {m.lines[u]:4}  {u}")
    print(f"{size(free)} lines can go now, {size(m.ready - free)} wait")


if __name__ == "__main__":
    main()
