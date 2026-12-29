#!/usr/bin/env python3
"""How much of the engine is in Fledge: python3 tools/fledge/progress.py [REVISION]

Counts the lines of C, C++, Objective-C and Lua that are left, against the same files of `6.0.0` without the port, at the
commit that REVISION (HEAD) last took from there. Shaders in GLSL and MSL stand in raw strings and files of their own
and are counted apart. Not counted: tests, third_party, generated files, docs, blank lines. The C++ that still calls
Fledge counts as not moved.

The last two rows show work that the count above does not see. `ready` is C++ whose code is in Fledge and that only waits
for its callers: the files in folders named `fledge`, and those that docs/fledge/AREA.md lists under READY, one in a line:
- `engine/core/Name.h`: `name.fdg`
`written` is `all` as it would be without them."""
import fnmatch
import re
import subprocess
import sys

AREAS = {
    "core": "nav spatial geometry core data pack bake i18n markup meta roads mods atlas assets pulse livepatch collab".split(),
    "render": "render compute".split(),
    "gfx": ["gfx"],
    "view": "view fx ui splash spine".split(),
    "world": "game world buildings actor character gameplay strategy bots".split(),
    "media": "audio voice video net platform xr grpc".split(),
    "apps": "services agent_bridge playtest".split(),
}
CODE = re.compile(r"\.(cpp|cc|c|h|hpp|inl|mm|m|lua|glsl|metal|vert|frag|comp)$")
SKIP = re.compile(r"(^|/)(third_party|tests?|generated|docs|site|skills)/|/(direct3d|media_foundation)/windows\.c$")  # the last: made by fledge bind
SHADER = re.compile(r"#version|void main|\bkernel\b|gl_|metal_stdlib|\bvec[234]\b|\bfloat[234]\b|\buniform\b|\blayout\s*\(")
READY = "## Ready, waits for its callers"
RAW = re.compile(r'R"(\w*)\((.*?)\)\1"', re.S)


def area(path):
    top, _, rest = path.partition("/")
    if top == "engine":
        part = rest.split("/")[0]
        if part == "fledge":
            return "calls"
        return next((a for a, parts in AREAS.items() if part in parts), "sim")
    if top in ("libraries", "plugins"):
        return "sim"
    if top in ("games", "examples") or path.startswith(("apps/client/", "apps/actor/")):
        return "clients"
    return "media" if top == "platform" else "apps"


def lines(text):
    return sum(1 for x in text.split("\n") if x.strip())


def ready_names(rev):
    docs = subprocess.check_output(["git", "ls-tree", "--name-only", rev, "docs/fledge/"], text=True).split()
    out = []
    for d in docs:
        # a merge of two threads can leave the list twice
        for part in subprocess.check_output(["git", "show", f"{rev}:{d}"], text=True).split("\n" + READY + "\n")[1:]:
            out += re.findall(r"^- `([^`]+)`", part.split("\n## ")[0], re.M)
    return out


def count(rev, marked=()):
    names = [n for n in subprocess.check_output(["git", "ls-tree", "-r", "--name-only", rev], text=True).split("\n")
             if CODE.search(n) and not SKIP.search(n)]
    data = subprocess.run(["git", "cat-file", "--batch"], input="".join(f"{rev}:{n}\n" for n in names).encode(),
                          stdout=subprocess.PIPE, check=True).stdout
    code, shaders, ready, at = {}, 0, 0, 0
    for pattern in marked:
        if not fnmatch.filter(names, pattern):
            print(f"{pattern}: no such file any more, take it off the list", file=sys.stderr)
    for name in names:
        end = data.index(b"\n", at)
        size = int(data[at:end].split()[-1])
        text = data[end + 1:end + 1 + size].decode("utf-8", "replace")
        at = end + size + 2
        total = lines(text)
        glsl = total if re.search(r"\.(glsl|metal|vert|frag|comp)$", name) else sum(
            lines(m[2]) for m in RAW.finditer(text) if SHADER.search(m[2]))
        shaders += glsl
        a = area(name)
        code[a] = code.get(a, 0) + total - glsl
        if "/fledge/" in name or any(fnmatch.fnmatch(name, x) for x in marked):
            ready += total - glsl
    return code, shaders, ready


def main():
    rev = sys.argv[1] if len(sys.argv) > 1 else "HEAD"
    base = subprocess.check_output(["git", "merge-base", rev, "origin/6.0.0"], text=True).strip()
    (old, old_shaders, _), (new, new_shaders, ready) = count(base), count(rev, ready_names(rev))

    def row(name, before, after):
        print(f"{name:8} {before:9} {after:9} {100 * (before - after) / before:6.1f} %")
    print(f"{'':8} {'before':>9} {'left':>9}  moved")
    for a in ("core", "render", "gfx", "view", "sim", "world", "media", "apps", "clients"):
        row(a, old.get(a, 0), new.get(a, 0))
    print(f"{'calls':8} {0:9} {new.get('calls', 0):9}")
    row("code", sum(old.values()), sum(new.values()))
    row("shaders", old_shaders, new_shaders)
    before, after = sum(old.values()) + old_shaders, sum(new.values()) + new_shaders
    row("all", before, after)
    print(f"{'ready':8} {'':9} {ready:9}")
    row("written", before, after - ready)


if __name__ == "__main__":
    main()
