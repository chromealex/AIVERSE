"""Compare the staged library_demo v8 against the complete C++ example."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.libraries.gameplay import read_json
from fledge_headless_interop import compare


def stage(template, dest):
    shutil.copytree(template, dest, ignore=shutil.ignore_patterns("native"))
    shutil.copytree(ROOT / "examples/native/libraries", dest / "native")
    rules = read_json(dest / "rules.json")
    rules["nativeModules"] = [{"id": "library_demo", "config": {}}]
    (dest / "rules.json").write_text(json.dumps(rules), encoding="utf-8")


def check(program, root, floating):
    def run(*options):
        result = subprocess.run([program, "--project", "skirmish", "--quiet", "--seed", "3",
                                 "--workers", "0", "--max-seconds", "12", *options], cwd=root,
                                timeout=120, text=True, capture_output=True)
        assert result.returncode == 0, (options, result.stderr[-400:])
        return result.stdout.splitlines()

    lines = run("--record", "demo.rpl", "--save", "demo.sav", "--save-at", "5",
                "--checksum-log", "demo.log")
    log = (root / "demo.log").read_text(encoding="ascii")
    if floating:
        from fledge_headless_float_catalog import checkpoints
        rate, rows = checkpoints(log)
        assert rate == 20 and rows[-1][0] == 240
        final = "Checksum: " + rows[-1][1]
    else:
        assert hashlib.sha256(log.encode("ascii")).hexdigest() == (
            "09920862aad79cfd324ba1b62f3b190e5e2ca9d8e5e130af9d2b1f4b2011fd66"), log
        final = "Checksum: 4fb75e29a24d3f31"
    assert final in lines and final in run("--load", "demo.sav")
    assert "Replay OK: 240 ticks, 18 commands, 12 checkpoints" in run("--replay", "demo.rpl")
    restored = run("--verify-restore-at", "4", "--verify-restore-ticks", "40", "--cow-snapshots")
    assert sum(line.startswith("Restore OK") for line in restored) == 3, restored
    print("Library v8, seed 3, 240 ticks, save and replay OK", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("skirmish", type=Path)
    parser.add_argument("mode", choices=["deterministic", "float"])
    parser.add_argument("--native", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        stage(args.skirmish, folder / "skirmish")
        check(args.runner.resolve(), folder, args.mode == "float")
        if args.native:
            compare(args.native.resolve(), args.runner.resolve(), folder / "skirmish", folder, args.mode)
            tuned = folder / "tuned"
            tuned.mkdir()
            config = {"schemaVersion": 1, "abilities": {"castTicks": 3, "cooldownTicks": 2},
                      "aimSolver": {"maxIterations": 12}}
            rules_path = folder / "skirmish" / "rules.json"
            rules = read_json(rules_path)
            rules["nativeModules"][0]["config"] = config
            rules_path.write_text(json.dumps(rules), encoding="utf-8")
            compare(args.native.resolve(), args.runner.resolve(), folder / "skirmish", tuned, args.mode)
            assert (folder / "native.log").read_bytes() != (tuned / "native.log").read_bytes()
