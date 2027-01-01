#!/usr/bin/env python3
"""Compare progression and raid reports from the two headless executables."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

TESTS = Path(__file__).resolve().parents[1]
RECEIPT = "Raid receipt: "


def fixture(root, name, source, variable, entities):
    # Reuse the native tests' JSON and their flat 32 x 16 map layout.
    text = (TESTS / source).read_text(encoding="utf-8")
    rules = text.split(variable + ' = R"J(', 1)[1].split(')J";', 1)[0]
    folder = root / name
    folder.mkdir()
    level = {"size": [32, 16], "players": [{"name": "A", "team": 1}, {"name": "B", "team": 2}],
             "terrain": {"rows": ["." * 32] * 16},
             "entities": [{"type": kind, "owner": slot, "pos": [x, z]} for kind, slot, x, z in entities]}
    manifest = {"name": name, "module": "game", "rules": "rules.json", "maps": [{"file": "map.json"}]}
    for path, obj in (("game.json", manifest), ("map.json", level), ("rules.json", json.loads(rules))):
        (folder / path).write_text(json.dumps(obj), encoding="utf-8")


def template(root, source, name):
    # The generic executable has no project-specific rule binding. Keep the
    # source packages intact and give both runners the same script-free data.
    folder = root / name
    folder.mkdir()
    shutil.copyfile(source / name / "game.json", folder / "game.json")
    shutil.copytree(source / name / "maps", folder / "maps")
    text = (source / name / "rules.json").read_text(encoding="utf-8")
    text = re.sub(r'("(?:scripts|viewScripts)"\s*:\s*)\[[^]]*]', r'\1[]', text)
    text = re.sub(r'"(?:fn|hook)"\s*:\s*"(?:on_robot_freed|on_burning_hits)"\s*,', "", text)
    (folder / "rules.json").write_text(text, encoding="utf-8")


def compare(native, fledge, root, project, level, seed, seconds, save=False):
    def run(program, runner):
        base = f"{runner}-{project}-{seed}"
        cmd = [program, "--project", project, "--map", level, "--quiet", "--seed", str(seed),
               "--max-seconds", str(seconds), "--checksum-log", base + ".log"]
        if save:
            cmd += ["--save", base + ".sav", "--save-at", "32"]
        result = subprocess.run(cmd, cwd=root, text=True, capture_output=True, timeout=180)
        assert result.returncode == 0 and not result.stderr, (project, level, result.stderr)
        rows = [line.split("  sim=")[0] for line in result.stdout.splitlines()
                if line.startswith(("Result:", "Player:", "Events:", "Progression:", RECEIPT, "Checksum:"))]
        assert rows[0].startswith("Result:") and rows[-1].startswith("Checksum:")
        return rows, (root / (base + ".log")).read_bytes()

    expected, checkpoints = run(native, "native")
    actual, log = run(fledge, "fledge")
    assert expected == actual, (expected, actual)
    assert checkpoints and checkpoints == log, (project, level, seed)
    if save:
        for ext in (f"-{project}-{seed}.sav", f"-{project}-{seed}.sav.ai"):
            baseline = (root / ("native" + ext)).read_bytes()
            assert baseline and (root / ("fledge" + ext)).read_bytes() == baseline, (project, level, ext)
    print(project, level, seed, seconds, actual[-1], flush=True)
    return ([json.loads(line[len(RECEIPT):]) for line in actual if line.startswith(RECEIPT)],
            [line for line in actual if line.startswith("Progression:")])


def check(native, fledge, root, templates, standard):
    fixture(root, "progression", "tests_progression.inc", "kProgRules",
            [("core", 1, 1.5, 14.5), ("core", 2, 30.5, 1.5), ("drone", 1, 4.5, 8.5),
             ("mob", 2, 6.5, 8.5), ("mob", 2, 6.5, 9.5)])
    fixture(root, "raid", "UnitTestsRaid.h", "kRaidRules",
            [("runner", 1, 19.5, 8.5), ("runner", 2, 4.5, 4.5)])
    runners = native, fledge, root
    _, progress = compare(*runners, "progression", "map.json", 5, 4)
    assert progress == ["Progression: player=1 level=1 xp=1 kills=2 perks=[] recruits=1 orbs=0"], progress
    interim, _ = compare(*runners, "raid", "map.json", 3, 1)
    assert [r["player"] for r in interim] == [1, 2]
    assert all(not r["final"] and r["outcome"] == "in_raid" for r in interim)

    other, _ = compare(*runners, "raid", "map.json", 4, 1)
    assert other[0]["id"] != interim[0]["id"] and other[0]["match"] != interim[0]["match"]

    if templates is None:
        return
    for name in ("perk_arena", "extraction"):
        if standard:
            (root / name).symlink_to((templates / name).resolve(), target_is_directory=True)
        else:
            template(root, templates, name)
    _, arena = compare(*runners, "perk_arena", "maps/arena.json", 5, 60, save=standard)
    assert len(arena) == 1 and "perks=[]" not in arena[0] and "recruits=0 " not in arena[0], arena
    (pve,), _ = compare(*runners, "extraction", "maps/salvage.json", 3, 320, save=standard)
    assert pve["final"] and pve["winner"] and pve["completed"] and pve["outcome"] == "extracted"
    assert pve["objectives"]["rescue"]["done"] and pve["secured"]["data_core"] == 1
    assert pve["reward"]["robot_parts"] == pve["reward"]["data_core"] == 1 and pve["reward"]["coins"] >= 50
    assert pve["id"] == "raid-" + pve["match"] + "-p1" and pve["value"] > 0
    if standard:
        # The robot action awards an extra medkit only through the rule script.
        assert pve["secured"]["medkit"] == pve["reward"]["medkit"] == 1
        assert "burning_hits" in arena[0]
    pvp, _ = compare(*runners, "extraction", "maps/crossfire.json", 2, 260, save=standard)
    assert [r["player"] for r in pvp] == [1, 2] and all(r["final"] for r in pvp)
    assert any(r["outcome"] == "extracted" for r in pvp)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("--templates", type=Path)
    parser.add_argument("--standard", action="store_true", help="Run unmodified templates with built-in rules")
    args = parser.parse_args()
    if args.standard and not args.templates:
        parser.error("--standard needs --templates")
    with tempfile.TemporaryDirectory(dir=args.fledge.resolve().parent) as temp:
        check(args.native.resolve(), args.fledge.resolve(), Path(temp), args.templates, args.standard)
