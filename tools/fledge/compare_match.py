#!/usr/bin/env python3
"""Compares matches of the game in Fledge with those of the C++ engine of before the move.

    python3 tools/fledge/compare_match.py GAME MAP SEED SECONDS [RULES]     checksums of every 20th step
    python3 tools/fledge/compare_match.py --parts GAME MAP SEED TICK        each part of the state at a step, against a save of the old engine
    python3 tools/fledge/compare_match.py --all FOLDER [SECONDS]            the first map of each game in a folder
    python3 tools/fledge/compare_match.py --playtest GAME MAP SEED SECONDS  the reports of playtests

GAME is a folder with rules.json and maps/MAP.json. RULES names the rules in Fledge that stand for the game's scripts in Lua: a name of
tests/fledge/rules/template_rules.fdg, or `lab`. FLEDGE is the compiler (the commit in engine/fledge/generated/VERSION), NEMI_OLD_HEADLESS the nemi_headless of the
old engine: check out 2f0b06df1c, configure with CMAKE_BUILD_TYPE=Release, build the target nemi_headless, copy it. Its current folder is that checkout, NEMI_OLD.
"""
import json
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
RULES = ROOT / "tests/fledge/rules"


def need(name):
    if name not in os.environ:
        sys.exit(f"{name} is not set; see the top of this file")
    return os.environ[name]


def old(game, map_, seed, seconds, *more):
    call = [need("NEMI_OLD_HEADLESS"), "--project", str(game), "--map", f"maps/{map_}.json", "--seed", str(seed), "--max-seconds", str(seconds), "--quiet", *more]
    return subprocess.run(call, cwd=need("NEMI_OLD"), capture_output=True, text=True)


def new(program, game, map_, *more):
    call = [sys.executable, str(ROOT / "tools/fledge/run.py"), str(RULES / program), str(game / "rules.json"), str(game / f"maps/{map_}.json"), *map(str, more)]
    done = subprocess.run(call, cwd=ROOT, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    return done.stdout + done.stderr


def sums(text):
    rows = [line.split() for line in text.splitlines()]
    return {r[0]: r[1] for r in rows if len(r) == 2 and r[0].isdigit()}


def match(game, map_, seed, seconds, rules="-"):
    with tempfile.TemporaryDirectory() as folder:
        log = Path(folder) / "log"
        said = old(game, map_, seed, seconds, "--checksum-log", str(log))
        if not log.exists():
            return "the old engine wrote no log: " + (said.stdout + said.stderr).strip()[:300]
        mine_text = new("rule_lab.fdg", game, map_, seed, seconds, rules)
        theirs, mine = sums(log.read_text()), sums(mine_text)
    both = [t for t in theirs if t in mine]
    for t in both:
        if theirs[t] != mine[t]:
            return f"DIFFERENT from step {t}"
    return f"{len(both)} checksums the same" if both else "nothing to compare: " + mine_text.strip()[:300]


def parts(game, map_, seed, tick):
    with tempfile.TemporaryDirectory() as folder:
        save = Path(folder) / "save"
        old(game, map_, seed, tick // 20 + 1, "--save", str(save), "--save-at", str(tick / 20))
        return new("rule_lab.fdg", game, map_, seed, tick // 20 + 1, "-", tick, save)


def whole_folder(folder, seconds):
    games = [g for g in sorted(folder.iterdir()) if (g / "rules.json").exists() and list((g / "maps").glob("*.json"))]

    def one(g):
        name = sorted((g / "maps").glob("*.json"))[0].stem
        lua = " (its rules in Lua are left out)" if (g / "scripts").exists() else ""
        return f"{g.name} {name}: {match(g, name, 1, seconds)}{lua}"
    with ThreadPoolExecutor(3) as pool:
        for line in pool.map(one, games):
            print(line, flush=True)


def differences(a, b, at=""):
    if type(a) is not type(b):
        yield f"{at}: {a} {b}"
    elif isinstance(a, dict):
        for k in sorted(set(a) | set(b)):
            if k in a and k in b:
                yield from differences(a[k], b[k], f"{at}.{k}")
            else:
                yield f"{at}.{k}: only {'old' if k in a else 'new'}"
    elif isinstance(a, list):
        if len(a) != len(b):
            yield f"{at}: {len(a)} and {len(b)} entries"
        for i, (x, y) in enumerate(zip(a, b)):
            yield from differences(x, y, f"{at}.{i}")
    elif a != b:
        yield f"{at}: {a} {b}"


def playtest(game, map_, seed, seconds):
    with tempfile.TemporaryDirectory() as folder:
        theirs, mine = Path(folder) / "old", Path(folder) / "new"
        theirs.mkdir()
        mine.mkdir()
        limits = ("30", "180", "240", "90")
        flags = ("--stuck-seconds", "--dead-end-seconds", "--idle-seconds", "--frozen-seconds")
        old(game, map_, seed, seconds, "--playtest", str(theirs), *[x for pair in zip(flags, limits) for x in pair])
        said = new("playtest_lab.fdg", game, map_, seed, seconds, mine, *limits)
        if not (mine / "run.json").exists():
            return said[:1000]
        a = json.loads(next((theirs / "runs").glob("*.json")).read_text())
        b = json.loads((mine / "run.json").read_text())
        return "\n".join(differences(a, b)) or "the same"


def main():
    a = sys.argv[1:]
    if a[:1] == ["--all"] and len(a) > 1:
        whole_folder(Path(a[1]).resolve(), int(a[2]) if len(a) > 2 else 20)
    elif a[:1] == ["--parts"] and len(a) == 5:
        print(parts(Path(a[1]).resolve(), a[2], a[3], int(a[4])))
    elif a[:1] == ["--playtest"] and len(a) == 5:
        print(playtest(Path(a[1]).resolve(), a[2], a[3], int(a[4])))
    elif len(a) in (4, 5) and not a[0].startswith("-"):
        print(match(Path(a[0]).resolve(), a[1], a[2], int(a[3]), *a[4:]))
    else:
        sys.exit(__doc__)


main()
