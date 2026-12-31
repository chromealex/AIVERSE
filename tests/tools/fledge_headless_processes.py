#!/usr/bin/env python3
"""Compare two nemi_headless builds linked to the planet-demo native directory.

Use NEMI_NATIVE_DIR=examples/native/world_processes/planet-demo/native for both
builds. Supply the NEMI_FLEDGE_HEADLESS=ON runner first and the OFF runner
second. Both must use the same numeric mode. Set TMPDIR to the test volume.
"""
import argparse
import json
import re
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path


PROJECT = Path(__file__).resolve().parents[2] / "examples/native/world_processes/planet-demo"
CASES = ("demo", "banks", "forest", "grass")
HZ, SECONDS, SAVE_SECOND, VERIFY_TICKS = 20, 6, 2, 40
SEED = 1
END = HZ * SECONDS
SAVED = HZ * SAVE_SECOND
MODES = ("snapshot", "serialized", "fresh serialized")
COMPONENTS = ("echo.portal", "fracture.member", "aether.gas_cell", "morph.gravity_binding",
              "crowd.agent", "imprint.surface_history", "circuit.node", "granular.field",
              "evolve.surface_area", "society.person", "physis.gravity_field")


def project(case, root):
    """Use the exact demo, then the optional fixtures from world_processes_gamecore_native_test.cpp."""
    target = root / "planet-demo"
    (target / "maps").mkdir(parents=True)
    shutil.copytree(PROJECT / "native", target / "native")
    for name in ("game.json", "rules.json", "maps/planet.json"):
        shutil.copyfile(PROJECT / name, target / name)
    if case == "demo":
        return
    path = target / "rules.json"
    rules = json.loads(path.read_text(encoding="utf-8"))
    rules["terrain"] = {"model": "heightfield"}
    config = rules["nativeModules"][0]["config"]
    if case == "banks":
        planet = target / "maps/planet.json"
        data = json.loads(planet.read_text(encoding="utf-8"))
        data["world"]["bodies"][0].update(seaLevel=4, nereid={"current": 5, "conserveVolume": True})
        planet.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
        config["planetBanks"] = {"intervalTicks": 2, "banks": [{"entity": "local_slot", "soil": 0}],
                                 "foundations": ["station"]}
    elif case in ("forest", "grass"):
        plant = {"entity": "local_slot", "species": 1, "key": 1}
        if case == "grass":
            plant["habit"] = "grass"
        config["planetForest"] = {
            "growthInterval": 2, "decayInterval": 3, "nutrientInterval": 4,
            "species": [{"id": 1, "matureTicks": 2, "lifespanTicks": 20, "seedIntervalTicks": 2,
                         "inheritancePermille": 800, "variationPermille": 100}],
            "plants": [plant], "weather": [{"entity": "local_slot", "x": 0, "z": 0, "coverageMetres": 64}],
        }
    else:
        raise ValueError(case)
    path.write_text(json.dumps(rules, indent=2) + "\n", encoding="utf-8")


def equal(label, got, expected):
    if got != expected:
        raise AssertionError(f"{label}: got {got!r}, expected {expected!r}")


def checkpoints(path, lines, start):
    # apps/headless/main.cpp always appends endTick, even on an interval.
    ticks = [*range(start + HZ, END + 1, HZ), END]
    text = path.read_text(encoding="ascii")
    rows = text.splitlines()
    equal(path.name + " final newline", text.endswith("\n"), True)
    equal(path.name + " header", rows[:1], [f"# tickRate {HZ}"])
    equal(path.name + " row count", len(rows), len(ticks) + 1)
    sums = {}
    for tick, row in zip(ticks, rows[1:]):
        if not re.fullmatch(fr"{tick} [0-9a-f]{{16}}", row):
            raise AssertionError(f"{path.name}: malformed checkpoint at tick {tick}: {row!r}")
        digest = row.split()[1]
        equal(f"{path.name} repeated tick {tick}", sums.setdefault(tick, digest), digest)
    equal(path.name + " checksum", [s for s in lines if s.startswith("Checksum:")],
          ["Checksum: " + sums[END]])
    return sums


def schemas(case):
    yield from ((name, 1) for name in COMPONENTS)
    yield "physis.gravity_settings", 2
    if case == "banks":
        yield "worldprocess.planet_bank_pipeline", 2
    if case in ("forest", "grass"):
        yield "worldprocess.planet_forest_pipeline", 2
        yield "evolve.planet_root_delivery", 2
        yield "evolve.planet_deadwood", 2


def archive(case, path, lines, digest):
    data = path.read_bytes()
    magic, version, seed, rate = struct.unpack_from("<4sIQI", data)
    equal(path.name + " header", (magic, seed, rate), (b"AVS5", SEED, HZ))
    if version < 10:
        raise AssertionError(f"{path.name}: no native ECS archive")
    tick, = struct.unpack_from("<I", data, 21 if version >= 15 else 20)
    equal(path.name + " tick", tick, SAVED)
    equal(path.name + " checksum", data[-8:][::-1].hex(), digest)
    equal(path.name + " save report", [s for s in lines if s.startswith("Saved ")],
          [f"Saved {path.name}: t={SAVE_SECOND}s, {len(data)} bytes, checksum {digest}"])
    # Catch a pair of builds which both skipped the process installer.
    for name, kind in schemas(case):
        tag = struct.pack("<I", len(name)) + name.encode("ascii") + struct.pack("<BI", kind, 1)
        if tag not in data:
            raise AssertionError(f"{path.name}: missing persistent schema {name}")
    bots = json.loads(path.with_suffix(".sav.ai").read_text(encoding="utf-8"))
    equal(path.name + " bot slots", sorted(bots), ["1", "2"])
    for slot, raw in bots.items():
        if not re.fullmatch(r"(?:[a-fA-F0-9]{2})+", raw):
            raise AssertionError(f"{path.name}: malformed sidecar for slot {slot}")
    return data, bots


def check(case, root, native, fledge):
    project(case, root)
    programs = {"native": native, "fledge": fledge}
    reference = {}
    reports = {}
    saves = {}

    def play(reader, name, *options, start=0):
        log = root / (name + ".log")
        command = [programs[reader], "--project", "planet-demo", "--seed", str(SEED),
                   "--max-seconds", str(SECONDS), "--checksum-log", log.name, *options]
        proc = subprocess.run(command, cwd=root, capture_output=True, text=True, timeout=600)
        if proc.returncode:
            raise AssertionError((case, name, proc.returncode, proc.stdout[-512:], proc.stderr[-512:]))
        lines = proc.stdout.splitlines()
        sums = checkpoints(log, lines, start)
        for tick, digest in sums.items():
            if name == "native":
                reference[tick] = digest
            else:
                equal(f"{case} {name} tick {tick}", digest, reference[tick])
        result = [s.partition("  sim=")[0] for s in lines if s.startswith("Result:")]
        players = [s for s in lines if s.startswith("Player:")]
        events = [s for s in lines if s.startswith("Events:")]
        equal(name + " report counts", (len(result), len(players), len(events)), (1, 2, 1))
        report = result + players + events
        equal(name + " report", report, reports.setdefault(start, report))
        return lines

    for reader in programs:
        filename = reader + ".sav"
        lines = play(reader, reader, "--save", filename, "--save-at", str(SAVE_SECOND))
        saves[reader] = archive(case, root / filename, lines, reference[SAVED])
        verified = play(reader, reader + "-restore", "--cow-snapshots",
                        "--verify-restore-at", str(SAVE_SECOND), "--verify-restore-ticks", str(VERIFY_TICKS))
        equal(reader + " restore", [s for s in verified if s.startswith("Restore ")],
              [f"Restore OK ({mode}): {VERIFY_TICKS} per-tick checks, from tick {SAVED}" for mode in MODES])

    for reader, source in (("native", "fledge"), ("fledge", "native")):
        filename = source + ".sav"
        lines = play(reader, reader + "-resumed", "--load", filename, start=SAVED)
        equal(reader + " load", [s for s in lines if s.startswith("Loaded ")],
              [f"Loaded {filename}: t={SAVE_SECOND}s"])
    # Save mismatch diagnostics stay small even for a large planet.
    expected, actual = saves["native"][0], saves["fledge"][0]
    if actual != expected:
        offset = next((i for i, (a, b) in enumerate(zip(actual, expected)) if a != b),
                      min(len(actual), len(expected)))
        raise AssertionError((case, "AVS5 byte mismatch", offset, len(actual), len(expected)))
    if saves["native"][1] != saves["fledge"][1]:
        raise AssertionError((case, "bot state mismatch"))
    return reference[END]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("native", type=Path)
    parser.add_argument("--case", choices=CASES, action="append")
    args = parser.parse_args()
    native, fledge = args.native.resolve(strict=True), args.fledge.resolve(strict=True)
    if native.samefile(fledge):
        parser.error("supply two different headless runners")
    for case in args.case or CASES:
        with tempfile.TemporaryDirectory() as tmp:
            checksum = check(case, Path(tmp), native, fledge)
            print(case, END, checksum, "OK", flush=True)


if __name__ == "__main__":
    main()
