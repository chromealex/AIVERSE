#!/usr/bin/env python3
"""How much of the engine is in Fledge: python3 tools/fledge/progress.py [REVISION]

Counts the lines of C, C++, Objective-C and Lua that are left, against the same files of `6.0.0` without the port, at the
commit that REVISION (HEAD) last took from there. Shaders in GLSL and MSL stand in raw strings and files of their own
and are counted apart. Not counted: tests, third_party, generated files, docs, blank lines. The C++ that still calls
Fledge counts as not moved."""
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


def count(rev):
    names = [n for n in subprocess.check_output(["git", "ls-tree", "-r", "--name-only", rev], text=True).split("\n")
             if CODE.search(n) and not SKIP.search(n)]
    data = subprocess.run(["git", "cat-file", "--batch"], input="".join(f"{rev}:{n}\n" for n in names).encode(),
                          stdout=subprocess.PIPE, check=True).stdout
    code, shaders, at = {}, 0, 0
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
    return code, shaders


def main():
    rev = sys.argv[1] if len(sys.argv) > 1 else "HEAD"
    base = subprocess.check_output(["git", "merge-base", rev, "origin/6.0.0"], text=True).strip()
    (old, old_shaders), (new, new_shaders) = count(base), count(rev)

    def row(name, before, after):
        print(f"{name:8} {before:9} {after:9} {100 * (before - after) / before:6.1f} %")
    print(f"{'':8} {'before':>9} {'left':>9}  moved")
    for a in ("core", "render", "gfx", "view", "sim", "world", "media", "apps", "clients"):
        row(a, old.get(a, 0), new.get(a, 0))
    print(f"{'calls':8} {0:9} {new.get('calls', 0):9}")
    row("code", sum(old.values()), sum(new.values()))
    row("shaders", old_shaders, new_shaders)
    row("all", sum(old.values()) + old_shaders, sum(new.values()) + new_shaders)


if __name__ == "__main__":
    main()
