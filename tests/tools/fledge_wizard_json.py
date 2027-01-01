"""Export Wizard projects and compare running state against the original C++/Lua host."""
import argparse
import json
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.wizard_export import export


def prepare(folder):
    project = folder / "original"
    scripts = project / "scripts/wizard"
    shutil.copytree(ROOT / "tools/wizard/kit/scripts/wizard", scripts)
    (scripts / "meta_config.lua").write_text(
        '-- Upgrades\nreturn {player=1,upgrades={{id="start",resource="gold",amount=50}}}\n')
    (scripts / "tutorial_steps.lua").write_bytes(
        b'-- Tutorial steps\r\n-- Texts: wiz.tut.hello\r\n'
        b'return {player=1,mode="hard",skippable=true,dim=true,always={"stop"},'
        b'steps={{id="hello",text="tut.hello",done={next=true}}}}\r\n')
    (scripts / "hints.json").write_text('{"hints":[]}')
    view = Path("scripts/view/wizard/tutorial_view.fdg")
    (project / view).parent.mkdir(parents=True)
    shutil.copyfile(ROOT / "tools/wizard/kit" / view, project / view)
    rules = {"resources": {"gold": {"kind": "stock", "start": 7}},
             "types": {"pawn": {"health": {"max": 100}}},
             "victory": {"mode": "survive", "seconds": 600},
             "scripts": ["scripts/wizard/meta_bonus.lua"]}
    scene = {"size": [12, 12], "players": [{"team": 1}, {"team": 2}],
             "initialVars": {"wiz_up_start": 2},
             "entities": [{"type": "pawn", "owner": i, "pos": [i*3, i*3]} for i in [1, 2]]}
    game = {"id": "test.wizard", "maps": [{"file": "bonus.json"}, {"file": "tutorial.json"}]}
    for name, doc in (("game", game), ("rules", rules), ("bonus", scene),
                      ("tutorial", dict(scene, scripts=["scripts/wizard/tutorial.lua"], viewScripts=[view.as_posix()]))):
        (project / (name + ".json")).write_text(json.dumps(doc))
    output = folder / "export"
    before = {p: p.read_bytes() for p in project.rglob("*") if p.is_file()}
    export(project, output)
    assert all(p.read_bytes() == text for p, text in before.items())
    assert not list(output.rglob("*.lua"))
    assert (output / view).read_bytes() == (project / view).read_bytes()
    assert (output / "scripts/wizard/hints.json").read_bytes() == (scripts / "hints.json").read_bytes()
    assert json.loads((output / "rules.json").read_text())["wizardData"] == ["scripts/wizard/meta_config.json"]
    assert json.loads((output / "tutorial.json").read_text())["wizardData"] == ["scripts/wizard/tutorial_steps.json"]
    assert (output / "bonus.json").read_bytes() == (project / "bonus.json").read_bytes()
    handler = scripts / "tutorial.lua"
    handler.write_bytes(before[handler] + b"\n-- edited")
    try:
        export(project, folder / "invalid")
    except ValueError as error:
        assert "cannot convert" in str(error)
    else:
        raise AssertionError("accepted a modified Wizard handler")
    finally:
        handler.write_bytes(before[handler])
    assert not (folder / "invalid").exists()
    # The editor copies both kit handlers even without a tutorial map.
    partial = folder / "partial"
    shutil.copytree(project, partial)
    (partial / "game.json").write_text(json.dumps(dict(game, maps=game["maps"][:1])))
    (partial / "tutorial.json").unlink()
    (partial / "scripts/wizard/tutorial_steps.lua").unlink()
    export(partial, folder / "bonus-only")
    assert not list((folder / "bonus-only").rglob("*.lua"))
    (partial / "scripts/wizard/tutorial.lua").write_bytes(b"custom")
    try:
        export(partial, folder / "unused")
    except ValueError as error:
        assert "custom unused" in str(error)
    else:
        raise AssertionError("silently dropped an unused custom handler")
    print("Wizard export, two header lines, immutable input and edited-handler rejection passed.", flush=True)


def compare(folder, original, runner):
    for case in ("bonus", "tutorial"):
        def run(index, *extra, seconds=3):
            cmd = [(original, runner)[index], "--project", ("original", "export")[index],
                   "--map", case + ".json", "--quiet", "--seed", "7", "--max-seconds", str(seconds), *extra]
            start = time.perf_counter_ns()
            p = subprocess.run(cmd, cwd=folder, capture_output=True, text=True, timeout=60)
            elapsed = (time.perf_counter_ns() - start) / 1e6
            assert p.returncode == 0, (case, index, p.stderr[-250:])
            return elapsed, p.stdout

        traces = []
        for i in (0, 1):
            save, replay = f"{i}.sav", f"{i}.rpl"
            _, out = run(i, "--save", save, "--save-at", "1", "--record", replay,
                         "--checksum-log", f"{i}.log", "--verify-restore-at", "1", "--verify-restore-ticks", "20")
            digest = re.findall(r"^Checksum: ([a-f0-9]{16})$", out, re.M)[0]
            assert "Checksum: " + digest in run(i, "--load", save)[1]
            assert "Replay OK: 60 ticks" in run(i, "--replay", replay)[1]
            traces.append((digest, (folder / f"{i}.log").read_text().splitlines()[1:]))
        assert traces[0] == traces[1], traces
        results = [[], []]
        for k in range(12):
            for i in (k % 2, 1 - k % 2):
                elapsed, out = run(i, "--workers", "0", seconds=240)
                digest = re.findall(r"^Checksum: ([a-f0-9]{16})$", out, re.M)[0]
                if not k and not i:
                    expected = digest
                assert digest == expected, (case, digest, expected)
                if k:
                    results[i].append(elapsed)
        print(case, traces[0][0], expected, "11 paired medians ms", list(map(statistics.median, results)))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compare", type=Path, nargs=2)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        prepare(Path(work))
        if args.compare:
            compare(Path(work), *(p.resolve(strict=True) for p in args.compare))
