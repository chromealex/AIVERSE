"""Generate a playable Wizard project directly from a plain game and run both maps."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import statistics
import struct
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.wizard_generate import generate

BASE = "maps/base.json"
LESSON = "maps/wiz_tutorial.json"
META = "scripts/wizard/meta_config.json"
STEPS = "scripts/wizard/tutorial_steps.json"


def snapshot(folder):
    return {f.relative_to(folder): f.read_bytes() for f in folder.rglob("*") if f.is_file()}


def lua_project(folder, source, spec):
    # Run the same editor pipeline with its original Lua output switch.
    # Dereference the source links, never edit the editor checkout.
    editor = folder / "editor"
    shutil.copytree(ROOT / "apps/editor/fledge", editor, copy_function=shutil.copyfile,
                    ignore=lambda _, names: [n for n in names if n not in ("game", "fledge.toml", "fledge.lock")
                                            and not n.endswith(".fdg")])
    entry = editor / "wizard_standalone.fdg"
    code = entry.read_bytes()
    marker = b"'standaloneFledge':true"
    assert code.count(marker) == 1
    entry.write_bytes(code.replace(marker, b"'standaloneFledge':false"))
    project = folder / "original"
    shutil.copytree(source, project)
    options = folder / "answers.json"
    options.write_text(json.dumps(spec), encoding="utf-8")
    compiler = os.environ.get("FLEDGE", "fledge")
    subprocess.run([compiler, "fetch", "--locked"], cwd=editor, check=True, capture_output=True, timeout=120)
    subprocess.run([compiler, "run", "--interpret", entry.name, project, ROOT / "tools/wizard/kit", options],
                   cwd=editor, check=True, capture_output=True, timeout=120)
    assert (project / META).with_suffix(".lua").is_file()
    assert (project / STEPS).with_suffix(".lua").is_file()
    assert not (project / META).exists() and not (project / STEPS).exists()
    return project


def prepare(folder, compare=False):
    source, project = folder / "plain game", folder / "wizard game"
    (source / "maps").mkdir(parents=True)
    spec = {"title": "Gold Town", "tutorial": "both", "tutorialDim": True,
            "currencies": ["gold", "gems"], "upgrades": True, "levels": 0,
            "languages": ["en"], "keepTemplateMaps": True}
    game = {"id": "test.wizard.direct", "maps": [{"file": BASE}]}
    # Keep worker training above the starting budget so the bot cannot spend the bonus.
    rules = {
        "resources": {"gold": {"kind": "stock", "start": 7}},
        "types": {
            "town": {"name": "Town", "health": {"max": 500}, "structure": {"footprint": [3, 3]},
                     "produces": ["worker"], "supply": 4},
            "worker": {"name": "Worker", "health": {"max": 100}, "move": {"speed": 3},
                       "gather": {"gold": {"carry": 10, "time": 10}}, "builds": ["hall"],
                       "cost": {"gold": 500, "time": 3, "supply": 1}},
            "hall": {"name": "Hall", "health": {"max": 300}, "structure": {"footprint": [3, 3]},
                     "produces": ["knight"], "cost": {"gold": 120}},
            "knight": {"name": "Knight", "health": {"max": 120}, "move": {"speed": 3},
                       "weapons": [], "cost": {"gold": 60, "supply": 2}},
            "mine": {"name": "Mine", "resourceNode": {"resource": "gold", "amount": 1000},
                     "invulnerable": True}},
        "victory": {"mode": "survive", "seconds": 600}}
    scene = {"size": [32, 32], "initialVars": {"wiz_up_start": 2, "wiz_up_hp": 1},
             "players": [{"team": i, "controller": "human"} for i in [1, 2]],
             "entities": [{"type": "town", "pos": [5, 5], "owner": 1},
                          {"type": "worker", "pos": [8, 5], "owner": 1},
                          {"type": "mine", "pos": [12, 5], "owner": 0},
                          {"type": "town", "pos": [25, 25], "owner": 2}]}
    for path, obj in (("game.json", game), ("rules.json", rules), (BASE, scene)):
        (source / path).write_text(json.dumps(obj), encoding="utf-8")
    before = snapshot(source)
    def refused(options):
        try:
            generate(source, project, options)
        except ValueError:
            assert not project.exists()
            return
        raise AssertionError("invalid template or spec accepted")

    refused(dict(spec, languages=["../../other"]))
    manifest = source / "game.json"
    manifest.write_text('{"rules":"../bad.json","rules":"rules.json","maps":[{"file":"maps/base.json"}]}')
    refused(spec)
    manifest.write_bytes(before[Path("game.json")])
    generate(source, project, spec)
    assert snapshot(source) == before
    assert not list(project.rglob("*.lua"))

    def read(name):
        return json.loads((project / name).read_text(encoding="utf-8"))

    assert read("game.json")["name"] == spec["title"]
    assert read("game.json")["sourceLanguage"] == "en"
    assert {BASE, LESSON} <= {m["file"] for m in read("game.json")["maps"]}
    assert read("rules.json")["wizardData"] == [META]
    assert read(LESSON)["wizardData"] == [STEPS] and not read(BASE).get("wizardData")
    assert read(LESSON)["entities"] == scene["entities"]
    upgrades = {u["id"]: u for u in read(META)["upgrades"]}
    assert upgrades["start"]["resource"] == "gold" and upgrades["start"]["amount"] == 50
    steps = read(STEPS)["steps"]
    assert steps[0]["id"] == "intro" and steps[0]["done"]["next"] is True
    assert any(step["id"] == "gather" and step["focus"]["type"] == "worker" for step in steps)
    assert any(step["id"] == "train" and step["focus"]["type"] == "hall" for step in steps)
    assert (project / "scripts/view/wizard/tutorial_view.fdg").is_file()
    existing = snapshot(project)
    try:
        generate(source, project, dict(spec, title="Replacement"))
    except ValueError:
        pass
    else:
        raise AssertionError("existing destination was overwritten")
    assert snapshot(project) == existing and snapshot(source) == before
    return project, lua_project(folder, source, spec) if compare else None


def run(runner, project, scene):
    def play(*options):
        result = subprocess.run([runner, "--project", project.name, "--map", scene, "--seed", "7",
                                 "--max-seconds", "3", *options], cwd=project.parent,
                                capture_output=True, text=True, timeout=60)
        assert result.returncode == 0, (scene, result.stderr[-300:])
        return result.stdout

    name = project.name + "-" + Path(scene).stem
    save = name + ".sav"
    replay = name + ".rpl"
    out = play("--checksum-log", name + ".log", "--save-at", "1", "--save", save, "--record", replay,
               "--verify-restore-at", "1", "--verify-restore-ticks", "20")
    for method in ("snapshot", "serialized", "fresh serialized"):
        assert f"Restore OK ({method}): 20 per-tick checks, from tick 20" in out, out
    # Both maps start with seven gold. Only seat 1 has two starting upgrades.
    assert re.findall(r" gold=(\d+)", out) == ["107", "7"], out
    checksum, = re.findall(r"^Checksum: ([a-f0-9]{16})$", out, re.M)
    loaded = play("--load", save)
    assert "Checksum: " + checksum in loaded
    assert re.findall(r" gold=(\d+)", loaded) == ["107", "7"], loaded
    assert "Replay OK: 60 ticks" in play("--replay", replay)

    # game/tables.fdg serializes each string key with an eight-byte length.
    def key(text):
        return b"s" + struct.pack("<Q", len(text)) + text

    state = (project.parent / save).read_bytes()
    assert key(b"wiz_meta") + b"t" in state
    assert (key(b"wiz_tut") + b"{" in state) == (scene == LESSON)
    if scene == LESSON:
        assert key(b"i") + b"i" + struct.pack("<q", 1) in state
    print(scene, checksum, "bonus, restore, save/load and replay passed", flush=True)
    checkpoints = (project.parent / (name + ".log")).read_text().splitlines()[1:]
    assert checkpoints
    return checksum, checkpoints, state


def compare(hosts, scene):
    times = [[], []]
    expected = None
    for k in range(12):
        for i in (k % 2, 1 - k % 2):
            runner, project = hosts[i]
            start = time.perf_counter_ns()
            result = subprocess.run([runner, "--project", project.name, "--map", scene, "--seed", "7",
                                     "--quiet", "--workers", "0", "--max-seconds", "240"],
                                    cwd=project.parent, capture_output=True, text=True, timeout=60)
            elapsed = (time.perf_counter_ns() - start) / 1e6
            assert result.returncode == 0, (scene, i, result.stderr[-300:])
            checksum, = re.findall(r"^Checksum: ([a-f0-9]{16})$", result.stdout, re.M)
            if expected is None:
                expected = checksum
            assert checksum == expected, (scene, i, checksum, expected)
            if k:
                times[i].append(elapsed)
    print(scene, expected, "11 paired medians ms (native, Fledge)", list(map(statistics.median, times)),
          flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("--compare", metavar="NATIVE", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        project, original = prepare(Path(work).resolve(), bool(args.compare))
        current = args.runner.resolve(strict=True), project
        for scene in (BASE, LESSON):
            trace = run(*current, scene)
            if args.compare:
                native = args.compare.resolve(strict=True), original
                old = run(*native, scene)
                assert old[:2] == trace[:2], (scene, old[:2], trace[:2])
                assert old[2] == trace[2], (scene, "save bytes differ")
                compare((native, current), scene)
