"""Check the staged strategy_demo project against Strategy.cpp and its saved games."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

from fledge_headless_interop import compare

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.libraries.gameplay import read_json


def project(template, dest):
    # tests/libraries/strategy_native.py stages the same project-owned factory.
    shutil.copytree(template, dest, ignore=shutil.ignore_patterns("native"))
    shutil.copytree(ROOT / "examples/native/strategy", dest / "native")
    rules = read_json(dest / "rules.json")
    rules["nativeModules"] = [{"id": "strategy_demo", "command": 32768, "config": {"rate": 1}}]
    (dest / "rules.json").write_text(json.dumps(rules), encoding="utf-8")


def check(program, root, floating):
    def run(*options):
        result = subprocess.run([program, "--project", "skirmish", "--quiet", "--seed", "3",
                                 "--max-seconds", "12", *options], cwd=root,
                                timeout=120, text=True, capture_output=True)
        assert result.returncode == 0, (options, result.stderr[-400:])
        return result.stdout.splitlines()

    lines = run("--record", "strategy.rpl", "--save", "strategy.sav", "--save-at", "5",
                "--checksum-log", "strategy.log")
    log = (root / "strategy.log").read_text(encoding="ascii")
    if floating:
        from fledge_headless_float_catalog import checkpoints
        rate, rows = checkpoints(log)
        assert rate == 20 and rows[-1][0] == 240
        final = "Checksum: " + rows[-1][1]
    else:
        assert log.splitlines()[5] == "100 7b44b8fb7e67385f"
        assert hashlib.sha256(log.encode("ascii")).hexdigest() == (
            "c1a248f32a3637ab7fc668af48cd0f8a5e10f0711af14a37ed27e6ccae34c819")
        final = "Checksum: 4897042b5c5d3b07"
    assert final in lines and final in run("--load", "strategy.sav")
    assert "Replay OK: 240 ticks, 18 commands, 12 checkpoints" in run("--replay", "strategy.rpl")
    print("Strategy v4, seed 3, 240 ticks, replay and save OK", flush=True)


def check_copy(runner, native, root, floating):
    """Run a renamed project with its own Strategy v4 factory and non-default rate."""
    source = root / "skirmish"
    dest = root / "user projects" / "Мой остров"
    shutil.copytree(source, dest)
    definitions = dest / "native"
    for path in (ROOT / "examples/native/strategy").iterdir():
        if path.is_file():
            assert path.read_bytes() == (definitions / path.name).read_bytes(), path.name
    rules = read_json(dest / "rules.json")
    module, = rules["nativeModules"]
    assert module["id"] == "strategy_demo" and module["command"] == 32768
    module["config"]["rate"] = 37
    rules_path = dest / "rules.json"
    rules_path.write_text(json.dumps(rules), encoding="utf-8")
    programs = {"copy": runner}
    if native:
        programs["original"] = native

    def invoke(program, *options, status=0):
        p = subprocess.run([program, "--project", dest.relative_to(root), "--quiet", "--seed", "3",
                            "--max-seconds", "12", *options], cwd=root,
                           timeout=120, text=True, capture_output=True)
        assert p.returncode == status, (options, p.returncode, p.stdout[-240:], p.stderr[-240:])
        return p.stdout + p.stderr

    reference = None
    for name, program in programs.items():
        result = invoke(program, "--record", name + ".rpl", "--save", name + ".sav",
                        "--save-at", "5", "--checksum-log", name + ".log")
        final, = (s for s in result.splitlines() if s.startswith("Checksum: "))
        if not floating:
            assert final == "Checksum: 928f3394db1eca64", final
        assert (root / (name + ".log")).read_bytes() != (root / "strategy.log").read_bytes()
        assert "Replay OK: 240 ticks, 18 commands, 12 checkpoints" in invoke(
            program, "--replay", name + ".rpl")
        assert final in invoke(program, "--load", name + ".sav")
        if reference is None:
            reference = final
        else:
            assert final == reference
            for ext in (".log", ".sav", ".sav.ai"):
                contents = (root / (name + ext)).read_bytes()
                assert contents and contents == (root / ("copy" + ext)).read_bytes(), ext
            assert final in invoke(program, "--load", "copy.sav")
            assert final in invoke(runner, "--load", name + ".sav")

    module["config"]["rate"] = 1001
    rules_path.write_text(json.dumps(rules), encoding="utf-8")
    for program in programs.values():
        assert "strategy_demo.rate: expected 1..1000" in invoke(program, status=2)
    print("Copied Strategy v4, seed 3, rate 37, replay, save and invalid rate OK", reference, flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("skirmish", type=Path)
    parser.add_argument("--native", type=Path)
    parser.add_argument("--float", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        project(args.skirmish, folder / "skirmish")
        check(args.runner.resolve(), folder, args.float)
        check_copy(args.runner.resolve(), args.native.resolve() if args.native else None, folder, args.float)
        if args.native and args.float:
            from fledge_headless_float_catalog import compare as compare_float
            print("Strategy float", compare_float(args.native.resolve(), args.runner.resolve(),
                                                   folder / "skirmish", folder))
        elif args.native:
            compare(args.native.resolve(), args.runner.resolve(), folder / "skirmish", folder)
