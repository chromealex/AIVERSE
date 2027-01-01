#!/usr/bin/env python3
"""Compare two headless hosts on planetary paths, or check one compiled planet-demo."""
import argparse
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile

import fledge_headless_processes as suite


def chunk(raw, name, kind=1):
    """PersistentEcs writes a length-prefixed schema name, kind, version and payload."""
    marker = struct.pack("<I", len(name)) + name.encode("ascii") + struct.pack("<BI", kind, 1)
    suite.equal(name + " records", raw.count(marker), 1)
    at = raw.index(marker) + len(marker)
    size, = struct.unpack_from("<I", raw, at)
    payload = raw[at + 4:at + 4 + size]
    suite.equal(name + " bytes", len(payload), size)
    return payload


def rows(raw, name, fields, count):
    payload = chunk(raw, name)
    suite.equal(name + " count", struct.unpack_from("<I", payload)[0], count)
    result = list(struct.iter_unpack("<Q" + fields, payload[4:]))
    suite.equal(name + " length", len(result), count)
    suite.equal(name + " entities", len({row[0] for row in result}), count)
    return result


def effects(raw, mode):
    # PlanetDemoModule.h replaces the ordinary gravity baseline. Merely
    # finding the schema does not distinguish it from the generic installer.
    fixed = mode == "deterministic"
    settings = struct.pack("<B4q" if fixed else "<B4d", 1, 0, 0, 0, 200 * 65536 if fixed else 200)
    suite.equal("planet gravity settings", chunk(raw, "physis.gravity_settings", 2), settings)
    suite.equal("planet and moon", struct.unpack_from("<I", chunk(raw, "physis.gravity_field"))[0], 2)

    # checkAuthoredPlanetDemo in world_processes_gamecore_native_test.cpp.
    # Check the relations by entity, independent of the order of the pools.
    hearing, = rows(raw, "echo.hearing", "QqIBB", 1)
    receiver, station, intensity, _, audible, valid = hearing
    suite.equal("hearing", (intensity, audible, valid), (75, 1, 1))
    gas = {e: smoke for e, smoke, *_ in rows(raw, "aether.gas_cell", "qqqIB", 2)}
    suite.equal("gas entities", set(gas), {station, receiver})
    suite.equal("conserved smoke", sum(gas.values()), 250)
    if gas[receiver] <= 0:
        raise AssertionError("smoke failed to reach receiver")
    nodes = {e: powered for e, _, _, _, powered, *_ in rows(raw, "circuit.node", "qqBBBBI", 2)}
    suite.equal("powered receiver", nodes.get(receiver), 1)


def forest_admission(program, root):
    """Match main.cpp, whose SimConfig never grants singleAuthorityPhysics."""
    suite.project("forest", root)
    path = root / "planet-demo/rules.json"
    rules = json.loads(path.read_text(encoding="utf-8"))
    cfg = rules["nativeModules"][0]["config"]
    for value, error in ((False, None),
                         (True, "planetForestPhysics requires a linked single-authority native host"),
                         (1, "planetForestPhysics requires Boolean")):
        cfg["planetForestPhysics"] = value
        path.write_text(json.dumps(rules) + "\n", encoding="utf-8")
        p = subprocess.run([program, "--project", "planet-demo", "--seed", str(suite.SEED),
                            "--max-seconds", "1"], cwd=root, capture_output=True, text=True, timeout=600)
        suite.equal(f"physics request {value!r} status", p.returncode, 2 if error else 0)
        if error:
            suite.equal("physics rejection", p.stderr.strip(), "error: " + error)
            suite.equal("refused before start", p.stdout.strip(), "")
        elif not any(line.startswith("Checksum:") for line in p.stdout.splitlines()):
            raise AssertionError("forest without physics failed to run")


def check(program, root, mode):
    forest_admission(program, root / "admission")
    suite.project("demo", root)

    def invoke(*args):
        p = subprocess.run([program, *args], cwd=root, capture_output=True, text=True, timeout=600)
        if p.returncode:
            raise AssertionError((args, p.returncode, p.stdout[-512:], p.stderr[-512:]))
        return p.stdout.splitlines()

    def play(label, *args, start=0):
        log = root / (label + ".log")
        lines = invoke("--project", "planet-demo", "--seed", str(suite.SEED),
                       "--max-seconds", str(suite.SECONDS), "--checksum-log", log.name, *args)
        sums = suite.checkpoints(log, lines, start)
        report = []
        for prefix, count in (("Result:", 1), ("Player:", 2), ("Events:", 1)):
            items = [line.partition("  sim=")[0] for line in lines if line.startswith(prefix)]
            suite.equal(label + " " + prefix, len(items), count)
            report.extend(items)
        return lines, sums, report

    def save(label, *args):
        name = label + ".sav"
        lines, sums, report = play(label, "--save", name, "--save-at", str(suite.SAVE_SECOND), *args)
        raw, bots = suite.archive("demo", root / name, lines, sums[suite.SAVED])
        effects(raw, mode)
        return lines, sums, report, raw, bots

    _, expected, report, raw, bots = save("first", "--record", "demo.rpl")
    recording = (root / "demo.rpl").read_bytes()
    if not (recording.startswith(b"RTRP\x03\0\0\0") and b"|fledge_" in recording
            and recording.endswith(b"|" + mode.encode("ascii"))):
        raise AssertionError("expected Fledge replay in " + mode)
    commands = re.search(r"commands=(\d+)", report[0])
    if not commands:
        raise AssertionError("missing command count")
    suite.equal("replay", invoke("--replay", "demo.rpl"),
                [f"Replay OK: {suite.END} ticks, {commands[1]} commands, {suite.END // suite.HZ} checkpoints"])

    lines, sums, other, second, sidecar = save(
        "restart", "--cow-snapshots", "--verify-restore-at", str(suite.SAVE_SECOND),
        "--verify-restore-ticks", str(suite.VERIFY_TICKS))
    suite.equal("restore evidence", [line for line in lines if line.startswith("Restore ")],
                [f"Restore OK ({m}): {suite.VERIFY_TICKS} per-tick checks, from tick {suite.SAVED}"
                 for m in suite.MODES])
    suite.equal("restart checkpoints", sums, expected)
    suite.equal("restart report", other, report)
    if raw != second or sidecar != bots:
        raise AssertionError("restart changed save or bot state")
    loaded, tail, _ = play("resume", "--load", "first.sav", start=suite.SAVED)
    suite.equal("resume evidence", [line for line in loaded if line.startswith("Loaded ")],
                [f"Loaded first.sav: t={suite.SAVE_SECOND}s"])
    suite.equal("resume checkpoints", tail, {t: h for t, h in expected.items() if t > suite.SAVED})
    return expected[suite.END]


def benchmark_text(text):
    """Keep path counts, tile bins, lengths, HPA usage, fallbacks and all formatting."""
    text = re.sub(r"(clearance pass |graph build \+ queries |avg=|max=)\d+(?:\.\d+)? ms",
                  r"\1<time> ms", text)
    text = re.sub(r" build +\d+\.\d ms  found=", " build <time> ms  found=", text)
    text = re.sub(r"\(found \d+\.\d{3}, unreachable \d+\.\d{3}\)",
                  "(found <time>, unreachable <time>)", text)
    # The winner of the microbenchmark depends on the two measured durations.
    return re.sub(r"  grid +\d+\.\d{2} us  navmesh +\d+\.\d{2} us  -> (grid|navmesh)$",
                  "  grid <time> us  navmesh <time> us  -> <fastest>", text, flags=re.MULTILINE)


def compare(original, new, root):
    from fledge_native_desync import recording, string

    project = Path(__file__).resolve().parents[2] / "examples/projectiles"
    programs = {"original": original, "new": new}
    for label in programs:
        folder = root / label
        folder.mkdir()
        (folder / "game").symlink_to(project, target_is_directory=True)

    def invoke(label, env_value, override, *flags, scene="planet", status=0):
        args = [programs[label], "--project", "game", "--map", f"maps/{scene}.json",
                "--seed", "7", "--workers", "0", "--quiet", "--max-seconds", "3"]
        if override:
            args += ["--planet-hpa", override]
        proc = subprocess.run([*args, *flags], cwd=root / label, timeout=120,
                              env={**os.environ, "NEMI_PLANET_HPA": env_value},
                              text=True, capture_output=True)
        assert proc.returncode == status and not proc.stderr, (label, flags, proc.returncode, proc.stderr[-250:])
        return proc.stdout

    def bench(*flags, scene="planet", status=0, env_value="0", override=None):
        outputs = [benchmark_text(invoke(label, env_value, override, *flags, scene=scene, status=status))
                   for label in programs]
        assert outputs[0] == outputs[1], (flags, outputs)
        return outputs[0]

    assert bench("--bench-paths", "16", "--bench-body", "999", status=2) == "--bench-body: no surface\n"
    assert bench("--bench-nav", "8", status=2) == "--bench-nav: flat maps only (planets keep the grid / HPA*)\n"
    nav = bench("--bench-nav", "64", "--bench-clear", "1", "--bench-ratio", "0.1", scene="demo")
    assert nav.startswith("Map 40x24, 64 queries (ground layer)\n") and nav.count("mesh answered") == 3, nav
    assert "tiles:" in nav and "Per 16x16 tile" in nav

    def capture(label, value, override, name):
        def run(*flags):
            return invoke(label, value, override, *flags)

        folder = root / label / name
        folder.mkdir()
        replay = name + "/game.rpl"
        log = name + "/sums"
        out = run("--record", replay, "--checksum-log", log)
        rows = (folder / "sums").read_bytes()
        sums = rows.decode().splitlines()
        assert sums[0] == "# tickRate 20" and sums[-1] == sums[-2]
        assert [int(line.split()[0]) for line in sums[1:]] == [20, 40, 60, 60]
        assert "Checksum: " + sums[-1].split()[1] in out.splitlines()
        played = run("--replay", replay)
        assert re.fullmatch(r"Replay OK: 60 ticks, \d+ commands, 3 checkpoints\n", played), played
        report = run("--replay", replay, "--desync-report", name + "/report", "--at", "20", "--detail", "2")
        assert report.startswith("Desync report: tick 20, checksum " + sums[1].split()[1] + ", ")
        payload, build, data_hash = recording((folder / "game.rpl").read_bytes())
        raw = (folder / "report").read_bytes()
        header = struct.unpack_from("<4sIIQQQ", raw)
        assert header == (b"DYSC", 2, 20, int(sums[1].split()[1], 16), data_hash, 7)
        writer, offset = string(raw, 36)
        assert writer == build
        out, count = re.subn(r"  sim=\d+ ms \(\d+x realtime\)$", "", out, flags=re.MULTILINE)
        assert count == 1, out
        return rows, payload, played, out, report, raw[:36] + raw[offset:]

    for wanted, value, opposite in (("on", "1", "0"), ("off", "0", "1")):
        paths = bench("--bench-paths", "16", env_value=value)
        explicit = bench("--bench-paths", "16", "--bench-body", "0", env_value=opposite, override=wanted)
        assert paths == explicit and paths.startswith("Body p: faceSize 16, 1536 cells\n"), paths
        assert paths.count("16 queries: found=") == 4 and " fallback=" in paths
        reference = None
        for name, env_value, override in ((wanted, value, None), ("override-" + wanted, opposite, wanted)):
            a, b = [capture(label, env_value, override, name) for label in programs]
            assert a == b, (name, "match or replay differs")
            if reference is not None:
                # The output destination differs. Compare sums, recording and playback.
                assert a[:3] == reference[:3], (name, "CLI disagrees with effective environment")
            reference = a
        print("planet-hpa", wanted, "paths, checksums, recording, replay and desync agree", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path, help="planet-demo runner or original headless host")
    parser.add_argument("new", type=Path, nargs="?", help="candidate for the projectile comparison")
    parser.add_argument("--numeric-mode", choices=("deterministic", "float"), default="deterministic")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        if args.new:
            compare(args.fledge.resolve(strict=True), args.new.resolve(strict=True), Path(tmp))
            return
        result = check(args.fledge.resolve(strict=True), Path(tmp), args.numeric_mode)
        print("planet-demo", args.numeric_mode, suite.END, result, "OK")


if __name__ == "__main__":
    main()
