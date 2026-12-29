#!/usr/bin/env python3
"""Plays the same random games with the old C++ of the renderer and with its Fledge, and compares every number.

    python3 tests/fledge/compare/render/run.py NAME [NAME ...]      names: the keys of GAMES, or `all`

It needs (set as variables of the environment):
    FLEDGE       the compiler of engine/fledge/generated/VERSION
    NEMI_OLD     a checkout of commit OLD, the last one with the C++ of LUMA: git worktree add "$NEMI_OLD" OLD
    NEMI_BUILD   a build directory of this tree with nemi_models, nemi_gfx_cpu, nemi_engine, nemi_fledge, nemi_materials built
    NEMI_OUT     a directory for objects, programs and what they print
Needs g++ and clang++ (CLANGXX). Both compile both sides: GCC and Clang take arguments in another order, so a difference between
the two old programs is a mistake of the game itself.

NAME.cpp makes the games: with the header NEW it calls the function of NAME.exports, else the old classes. It writes all that the game asks into one
script; x_*_game.fdg plays that script. Every line that is printed is a game with the hash of its answers and of the calls to the device.
How to write another one: docs/agent-handoffs/fledge-render-to-codex.md."""
import concurrent.futures
import os
import pathlib
import re
import shutil
import subprocess
import sys

OLD = "2e2043bbab"
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[3]
DOOR = "engine/compute/fledge/DeviceDoor.cpp"
LUMA = ["engine/render/fledge/LumaSend.cpp", "engine/render/LumaScreen.cpp", "engine/render/fledge/Shadows.cpp", "engine/render/fledge/LumaLights.cpp",
        "engine/render/fledge/ShadowAtlas.cpp"]
DOORS = [f"tests/fledge/compare/render/ao_doors/{x}.cpp" for x in ("frames", "trees", "hard", "mixed")]
AO = [f"engine/render/fledge/{x}.cpp" for x in ("AoFrames", "AoTrees", "AoHardware", "MixedRays", "AoPolicy")]
# new, old: sources beside the game and the libraries; asks: files whose functions of Fledge are built in too; more: such functions by name
VIEWS = ["lit_views"]
LIGHT = ["gi_good_sky", "gi_arrange"]  # they bring types that LitScene.h names
GAMES = {
    "ao_layer": {"new": DOORS + [AO[4], DOOR], "old": ["engine/render/Lights.cpp", "engine/render/RtDeform.cpp"], "asks": AO},
    "ao_host": {"new": DOORS + [AO[4], DOOR], "old": ["engine/render/Lights.cpp", "engine/render/RtDeform.cpp"], "asks": AO},
    "luma_layer": {"new": [DOOR, LUMA[0], LUMA[2], LUMA[3], LUMA[4], "engine/render/RtDeform.cpp"], "old": ["engine/render/Lights.cpp", "engine/render/RtDeform.cpp"],
                    "asks": LUMA + ["engine/render/RtDeform.cpp"], "more": VIEWS + LIGHT},
    "luma_host": {"new": [LUMA[4], DOOR, LUMA[0], "engine/render/fledge/SunSources.cpp"], "old": ["engine/render/Lights.cpp", "engine/render/LumaWeaveLights.cpp"], "asks": LUMA,
                  "more": VIEWS + ["same_numbers", "way_to_rays"] + [f"sun_{x}" for x in ("all_seen box_good envelope_inside envelope_whole envelope_with figure ground_box ground_height ground_level "
                                                                                           "level_there names_good piece").split()]},
    "probe_rooms": {"new": ["engine/render/fledge/ProbeGrids.cpp", DOOR], "asks": ["engine/render/fledge/ProbeGrids.cpp"], "more": VIEWS + LIGHT},
    "lighting": {},
    "cast": {"new": [DOOR], "more": VIEWS},
    "seen": {"new": [DOOR], "more": VIEWS},
    "kern": {"new": [DOOR]},
    "page": {"new": [DOOR]},
}
ALWAYS = ["macro_presets", "relief_sample", "relief_graph_compile"]  # what the libraries ask when a program starts
C = "-g1 -std=gnu11 -O3 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w".split()
CPP = "-std=c++20 -O1 -g1 -w -fno-access-control".split()


def need(name):
    if not os.environ.get(name):
        sys.exit(f"{name} is not set, see the top of this file")
    return os.environ[name]


def functions(files):
    text = "".join((ROOT / f).read_text() for f in files)
    return {x for x in re.findall(r"nemi_fdg_([a-z0-9_]+)", text) if not re.match(r"keep|thread_end|memory_", x)}


def part(name, game, out):
    """engine/fledge with the game, and of all exports only those it needs: one C file and its header"""
    d = out / "part"
    shutil.rmtree(d, ignore_errors=True)
    d.mkdir(parents=True)
    src = ROOT / "engine/fledge"
    for f in [*src.glob("*.fdg"), *src.glob("*.c"), src / "fledge.lock", src / "fledge.toml", *HERE.glob("x_*.fdg")]:
        shutil.copy(f, d)
    want = functions([DOOR, *game.get("asks", [])]) | set(game.get("more", [])) | set(ALWAYS)
    text = (src / "exports/render.fdg").read_text() + "\n"
    items = re.split(r"\n(?=@export|fn |//|struct |value |let |enum )", text)
    body = [i for i in items if (m := re.match(r"@export\(nemi_fdg_(\w+)\)", i)) and m[1] in want]
    helpers = {m[1]: i for i in items if (m := re.match(r"(?:fn|(?:value )?struct|enum) (\w+)", i))}
    added = {}
    while more := {n: h for n, h in helpers.items() if n not in added and re.search(rf"\b{n}\b", "\n".join([*body, *added.values()]))}:
        added.update(more)
    text = "\n".join([*added.values(), *body])
    uses = [u for u in dict.fromkeys(re.findall(r"^use (.+)$", (src / "exports/render.fdg").read_text(), re.M)) if re.search(rf"\b{u.split(' as ')[-1].split('/')[-1].strip()}\.", text)]
    own = (HERE / f"{name}.exports").read_text()
    own_uses = re.findall(r"^use (.+)$", own, re.M)
    uses = list(dict.fromkeys(own_uses + uses))
    (d / "part.fdg").write_text("\n".join("use " + u for u in uses) + "\n\n" + text + "\n" + re.sub(r"^use .+\n", "", own, flags=re.M))
    fledge = os.environ["FLEDGE"]
    subprocess.run([fledge, "fetch"], cwd=d, capture_output=True)
    r = subprocess.run([fledge, "build", "--release", "--lib", "static", "part.fdg", "-o", "libpart.a", "--emit-c", "part.c"], cwd=d, capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout[:2000])
    c = re.sub(r"\bpart_", "nemi_fdg_", (d / "part.c").read_text())
    (d / "part.c").write_text(re.sub(r"^static ((S_\w+|v4_[a-z0-9]+|[a-z0-9]*vec[234]) f_\w+\()", r"static inline \1", c, flags=re.M))
    head = out / "heads/engine/fledge"
    shutil.rmtree(out / "heads", ignore_errors=True)
    (head / "generated").mkdir(parents=True)
    for f in src.glob("*.h"):
        shutil.copy(f, head)
    (head / "generated/nemi_fdg.h").write_text(re.sub(r"\bpart_", "nemi_fdg_", (d / "part.h").read_text()))
    for f in HERE.glob("x_*.fdg"):  # by this file NAME.cpp knows that it is the new side
        shutil.copy(f, head)


def old_header(old, out):
    """The old layer lit nothing when it only drew dark corners, and said that it was not ready; the new one is compared with that corrected."""
    s = (old / "engine/render/LumaWeavePostProcess.h").read_text()
    a = "bool ready() const{return dev_ && producer_.ready() && pipeline_.valid();}"
    assert a in s, "NEMI_OLD is not commit " + OLD
    s = re.sub(r'#include "([A-Z]\w+\.h)"', r'#include "engine/render/\1"', s.replace(a, "bool ready() const{return dev_ && !aoOnly_;}"))
    (out / "shim/old").mkdir(parents=True, exist_ok=True)
    (out / "shim/old/LumaWeavePostProcess.h").write_text(s)


def compare(name):
    game, out = GAMES[name], pathlib.Path(need("NEMI_OUT")).resolve() / name
    old, build = pathlib.Path(need("NEMI_OLD")).resolve(), pathlib.Path(need("NEMI_BUILD")).resolve()
    need("FLEDGE")
    part(name, game, out)
    old_header(old, out)
    # Fledge asks the program for this one function
    (out / "offset.cpp").write_text('extern "C" void* fdg_c_offset(char* p, long n) { return p + n; }\n')
    libs = [f"{build}/lib{x}.a" for x in ("nemi_models", "nemi_gfx_cpu", "nemi_engine", "nemi_fledge", "nemi_materials")]
    link = ["-Wl,--start-group", *libs, "-Wl,--end-group", "-lm", "-lpthread", "-ldl", "-no-pie", "-Wl,--allow-multiple-definition", "-Wl,--unresolved-symbols=ignore-all"]
    clang = os.environ.get("CLANGXX", "clang++-18")
    jobs, programs = [], {}
    for cc, c in (("g++", "gcc"), (clang, clang.replace("clang++", "clang"))):
        for side in ("old", "new"):
            key = f"{'gcc' if cc == 'g++' else 'clang'}-{side}"
            inc = [f"-I{out}/shim", f"-I{old}"] if side == "old" else [f"-I{out}/heads", f"-I{ROOT}"]
            files = [HERE / f"{name}.cpp"]
            files += [old / f for f in game.get("old", [])] if side == "old" else [ROOT / f for f in game.get("new", [])] + [out / "offset.cpp"]
            cmds = [[cc, *CPP, "-isystem", f"{ROOT}/third_party", *inc, f"-I{ROOT}/tests/fledge", "-c", str(f)] for f in files]
            if side == "new":
                cmds += [[c, *C, "-c", str(f)] for f in (out / "part/part.c", ROOT / "engine/fledge/gpu.c")]
            objects = [out / f"{key}-{i}.o" for i in range(len(cmds))]
            jobs += [[*x, "-o", str(o)] for x, o in zip(cmds, objects)]
            programs[key] = [cc, *map(str, objects), *link, "-o", str(out / key)]

    def run(cmd):
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode:
            print("\n".join(x for x in r.stderr.split("\n") if "error" in x)[:3000])
        return r.returncode == 0

    with concurrent.futures.ThreadPoolExecutor(int(os.environ.get("NEMI_JOBS", "4"))) as pool:
        if not all(pool.map(run, jobs)) or not all(pool.map(run, programs.values())):
            return False

        def play(key):
            with open(out / f"{key}.txt", "w") as f, open(out / f"{key}.err", "w") as e:
                return key, subprocess.run([str(out / key)], stdout=f, stderr=e, cwd=out, timeout=1200).returncode
        codes = dict(pool.map(play, programs))
    lines = {k: (out / f"{k}.txt").read_text().split("\n") for k in programs}
    ok = True
    for cc in ("gcc", "clang"):
        a, b = lines[cc + "-old"], lines[cc + "-new"]
        n = sum(x != y for x, y in zip(a, b)) + abs(len(a) - len(b))
        ok = ok and n == 0 and len(a) > 1 and codes[cc + "-old"] == codes[cc + "-new"] == 0
        print(f"{name} {cc}: {n} of {len(a) - 1} lines differ, exit {codes[cc + '-old']} {codes[cc + '-new']}")
    return ok


if __name__ == "__main__":
    names = sys.argv[1:]
    if not names or any(n != "all" and n not in GAMES for n in names):
        sys.exit(__doc__)
    results = [compare(n) for n in (GAMES if "all" in names else names)]
    sys.exit(0 if all(results) else 1)
