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


def check_copy(template, folder, runner, native):
    # Exercise an installed project directly. Neither its directory nor
    # manifest ID matches the example or the Skirmish template.
    project = folder / "Library Copy"
    stage(template, project)
    manifest = project / "game.json"
    game = read_json(manifest)
    game["id"] = "com.aiverse.librarycopy"
    manifest.write_text(json.dumps(game), encoding="utf-8")
    source = ROOT / "examples/native/libraries"
    factory = project / "native"
    assert not factory.is_symlink() and (factory / "project_native.fdg").is_file()
    for path in source.rglob("*"):
        if path.is_file():
            assert path.read_bytes() == (factory / path.relative_to(source)).read_bytes()
    assert "ID library_demo VERSION 8 ENTRY createLibraryDemo" in (
        factory / "CMakeLists.txt").read_text(encoding="utf-8")

    def record(program, name):
        result = subprocess.run([program, "--project", project.name, "--quiet", "--seed", "3",
                                 "--workers", "0", "--max-seconds", "12",
                                 "--checksum-log", name], cwd=folder, text=True,
                                capture_output=True, timeout=120)
        assert result.returncode == 0, (result.returncode, result.stderr[-400:])
        assert any(line.startswith("Checksum: ") for line in result.stdout.splitlines())
        return (folder / name).read_bytes()

    baseline = (folder / "demo.log").read_bytes()
    assert baseline and record(runner, "copy.log") == baseline
    if native:
        assert record(native, "copy-native.log") == baseline

    # Load settings from the project's module config, including a non-default
    # locomotion field. The checked-in systems-settings.json is a sample,
    # never an implicit override of this explicitly configured module.
    rules_path = project / "rules.json"
    rules = read_json(rules_path)
    rules["nativeModules"][0]["config"] = {
        "schemaVersion": 1, "abilities": {"castTicks": 3, "cooldownTicks": 2},
        "aimSolver": {"maxIterations": 12}, "locomotion": {"coyoteTicks": 7}}
    rules_path.write_text(json.dumps(rules), encoding="utf-8")
    tuned = record(runner, "config.log")
    assert tuned and tuned != baseline
    if native:
        assert record(native, "config-native.log") == tuned
    print("Copied library_demo v8, default and configured checkpoints verified", flush=True)
    return project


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
        copied = check_copy(args.skirmish, folder, args.runner.resolve(),
                            args.native.resolve() if args.native else None)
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
            copied_artifacts = folder / "copied-artifacts"
            copied_artifacts.mkdir()
            compare(args.native.resolve(), args.runner.resolve(), copied, copied_artifacts, args.mode)
            assert (tuned / "native.log").read_bytes() != (copied_artifacts / "native.log").read_bytes()
