#!/usr/bin/env python3
"""How much of the engine is in Fledge: python3 tools/fledge/progress.py [REVISION]
python3 tools/fledge/progress.py --left [REVISION]: which files have neither moved nor a Fledge module that waits for the switch.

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


def files(rev):
    names = [n for n in subprocess.check_output(["git", "ls-tree", "-r", "--name-only", rev], text=True).split("\n")
             if CODE.search(n) and not SKIP.search(n)]
    data = subprocess.run(["git", "cat-file", "--batch"], input="".join(f"{rev}:{n}\n" for n in names).encode(),
                          stdout=subprocess.PIPE, check=True).stdout
    at, out = 0, []
    for name in names:
        end = data.index(b"\n", at)
        size = int(data[at:end].split()[-1])
        out.append((name, data[end + 1:end + 1 + size].decode("utf-8", "replace")))
        at = end + size + 2
    return out


def shader_lines(name, text):
    if re.search(r"\.(glsl|metal|vert|frag|comp)$", name):
        return lines(text)
    return sum(lines(m[2]) for m in RAW.finditer(text) if SHADER.search(m[2]))


def waits(name, marked):
    return "/fledge/" in name or any(fnmatch.fnmatch(name, x) for x in marked)


def count(rev, marked=()):
    all_files = files(rev)
    code, shaders, ready = {}, 0, 0
    for pattern in marked:
        if not fnmatch.filter([n for n, _ in all_files], pattern):
            print(f"{pattern}: no such file any more, take it off the list", file=sys.stderr)
    for name, text in all_files:
        total, glsl = lines(text), shader_lines(name, text)
        shaders += glsl
        a = area(name)
        code[a] = code.get(a, 0) + total - glsl
        if waits(name, marked):
            ready += total - glsl
    return code, shaders, ready


def left(rev):
    """The C, C++ and Lua that nobody has written in Fledge yet, by area and folder. Glue that goes with its callers stands here too."""
    marked = ready_names(rev)
    folders = {}
    for name, text in files(rev):
        if not waits(name, marked):
            folder, _, short = name.rpartition("/")
            folders.setdefault((area(name), folder), []).append((lines(text) - shader_lines(name, text), short))
    for (a, folder), found in sorted(folders.items()):
        print(f"{a:8} {folder} ({sum(x for x, _ in found)})")
        print("         " + ", ".join(f"{n} {x}" for x, n in sorted(found, reverse=True)))


# Last release tip before the port joined 6.0.0. A moving remote would
# compare every published revision with itself.
UNPORTED = "dc60b7a993bb333af4788739247ddb0ecffa360f"


def baseline(rev):
    return subprocess.check_output(["git", "merge-base", rev, UNPORTED], text=True).strip()


def main():
    if sys.argv[1:2] == ["--left"]:
        return left(sys.argv[2] if len(sys.argv) > 2 else "HEAD")
    rev = sys.argv[1] if len(sys.argv) > 1 else "HEAD"
    base = baseline(rev)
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
