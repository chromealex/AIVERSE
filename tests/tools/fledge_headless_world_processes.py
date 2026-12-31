"""Verify direct world_processes registration on a flat Skirmish map."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile

from fledge_headless_interop import compare

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.libraries.gameplay import read_json

SCHEMAS = ("echo.portal", "fracture.member", "aether.gas_cell", "morph.node", "crowd.agent",
           "imprint.cell", "circuit.node", "granular.field", "evolve.region", "society.person")


def populate(level):
    # Seven suites from the shipping sample plus mapWithProcesses in
    # tests/world_processes_gamecore_native_test.cpp, on actual placed entities.
    rows = read_json(ROOT / "examples/native/world_processes/authoring-examples.json")["entities"]
    rows += [
        {"id": "world_zone_a", "components": {
            "EchoZone": {"enabled": True}, "FractureMember": {"anchored": True},
            "EchoEmitter": {"zone": "world_zone_a", "intensity": 100, "enabled": True}}},
        {"id": "world_zone_b", "components": {
            "EchoZone": {"enabled": True},
            "AetherGasCell": {"smoke": 250, "toxin": 50, "oxygen": 500, "enabled": True},
            "EchoPortal": {"from": "world_zone_a", "to": "world_zone_b", "loss": 25,
                           "bidirectional": True, "enabled": True},
            "EchoReceiver": {"zone": "world_zone_b", "threshold": 30, "enabled": True}}},
    ]
    for index, row in enumerate(rows):
        level["entities"][index].update(row)


def copied_project(source, root):
    project = root / "World Processes Copy"
    shutil.copytree(source, project, ignore=shutil.ignore_patterns("native"))
    factory = ROOT / "examples/native/world_processes"
    native = project / "native"
    native.mkdir()
    for name in ("CMakeLists.txt", "WorldProcessesModule.cpp"):
        shutil.copyfile(factory / name, native / name)
    return project


def check(program, project, floating):
    root = project.parent
    rules_path = project / "rules.json"
    rules = read_json(rules_path)
    level_path = project / "maps/valley.json"
    level = read_json(level_path)

    def enable(config):
        rules["nativeModules"] = [{"id": "world_processes", "config": config}]
        rules_path.write_text(json.dumps(rules), encoding="utf-8")

    def run(*options, error=None):
        result = subprocess.run([program, "--project", project.name, "--quiet", "--seed", "7",
                                 "--max-seconds", "6", *options], cwd=root,
                                timeout=120, text=True, capture_output=True)
        if error is not None:
            assert result.returncode != 0 and error in result.stderr, (error, result.stderr[-250:])
            return
        assert result.returncode == 0, (options, result.stderr[-400:])
        return result.stdout.splitlines()

    for config, message in [
            ({"crowdGravitySupport": True}, "CROWD gravity support requires planetary Surface"),
            ({"planetForestPhysics": True}, "planetForestPhysics requires a linked single-authority native host"),
            ({"morph": 1}, "World Processes suite flag must be Boolean: morph"),
            ({"electricity": True}, "Unknown World Processes suite flag: electricity")]:
        enable(config)
        run(error=message)

    def schemas(name):
        save = (root / name).read_bytes()
        magic, version = struct.unpack_from("<4sI", save)
        assert magic == b"AVS5" and version == (15 if floating else 9 if name == "empty.sav" else 10)
        return [s for s in SCHEMAS if (struct.pack("<I", len(s)) + s.encode("ascii") +
                                       struct.pack("<BI", 1, 1)) in save]

    enable({})
    run("--save", "empty.sav", "--save-at", "2")
    assert schemas("empty.sav") == []
    enable({"circuit": True})
    run("--save", "flag.sav", "--save-at", "2")
    assert schemas("flag.sav") == ["circuit.node"]
    enable({})
    populate(level)
    level_path.write_text(json.dumps(level), encoding="utf-8")
    lines = run("--save", "full.sav", "--save-at", "2", "--record", "full.rpl", "--checksum-log", "full.log")
    assert schemas("full.sav") == list(SCHEMAS), schemas("full.sav")
    final, = [line for line in lines if line.startswith("Checksum:")]
    log = (root / "full.log").read_bytes()
    if not floating:
        # Seed 7, direct createWorldProcessesModule() factory with the same map.
        assert final == "Checksum: 97b5b67e9de83d9d", final
        assert hashlib.sha256(log).hexdigest() == (
            "3b4e23911e38af9bcc8d4d9198bb2e3e2b6c3ea4e194866f39c4a391016cbc06")
    print("Flat world_processes, ten schemas, 120 ticks,", final, flush=True)
    assert final in run("--load", "full.sav")
    assert run("--replay", "full.rpl")[-1].startswith("Replay OK: 120 ticks,")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("skirmish", type=Path)
    parser.add_argument("--native", type=Path)
    parser.add_argument("--float", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        project = copied_project(args.skirmish, folder)
        check(args.runner.resolve(), project, args.float)
        if args.native:
            with tempfile.TemporaryDirectory(dir=folder) as reference:
                check(args.native.resolve(), copied_project(args.skirmish, Path(reference)), args.float)
            compare(args.native.resolve(), args.runner.resolve(), project, folder,
                    "float" if args.float else "deterministic")
