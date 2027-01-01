"""Run BwAITests.inc finish criteria against a compiled, project-bound runner."""
import argparse
from collections import Counter
import json
from pathlib import Path
import struct
import subprocess
import tempfile

from fledge_headless_bw import CASES, SAVE_AT, prepare, replay_body

# GameCommands and game/components.fdg
SEND, UPGRADE, ABILITY = 12, 21, 30
PAIRS = {"normal": ("normal", "normal"), **{k: CASES[k] for k in ("easy", "bishop", "ashley")}}


def commands(path, floating):
    # Replay v3, game/replay.fdg. Validate the entire boundary between
    # variable-size commands and checksums, including optional arguments.
    if floating:
        from fledge_headless_float_catalog import recording
        raw, _ = recording(path.read_bytes())
    else:
        raw = replay_body(path)
    at = 8

    def read(fmt):
        nonlocal at
        fields = struct.unpack_from("<" + fmt, raw, at)
        at += struct.calcsize("<" + fmt)
        return fields

    for _ in range(3):
        length, = read("I")
        at += length
    seed, rate, end, digest, period, count = read("8xQI4xIQII")
    assert seed == 3 and rate == period == 20 and 0 < end <= 24000
    totals = Counter()
    for _ in range(count):
        tick, slot, flags, kind, units = read("IBBH4xI")
        assert tick <= end and slot in (1, 2)
        totals[kind] += 1
        at += 8 * units + 8 + 24 + 8
        if flags & 2:
            args, = read("I")
            at += 8 * args
    sums, = read("I")
    assert sums == end // period and at + 12 * sums + 1 == len(raw) and raw[-1] == int(floating)
    for i in range(sums):
        tick, _ = read("IQ")
        assert tick == (i + 1) * period
    return end, f"{digest:016x}", totals


def match(exe, templates, root, case, seats, floating):
    prepare(templates / "shroomwars", root, case, seats=seats)

    def run(*options):
        proc = subprocess.run([exe, "--project", "game", "--seed", "3", "--quiet",
                               "--max-seconds", "1200", *options], cwd=root,
                              capture_output=True, text=True, timeout=900)
        if proc.returncode:
            raise RuntimeError((case, options[0], proc.returncode, proc.stderr[-320:]))
        return proc.stdout.splitlines()

    lines = run("--record", "match.rpl", "--save", "mid.sav", "--save-at", str(SAVE_AT),
                "--checksum-log", "match.log")
    result = next(s.split("  ")[0] for s in lines if s.startswith("Result: winner="))
    end, digest, counts = commands(root / "match.rpl", floating)
    print(case, result, end, digest, "sends", counts[SEND], "upgrades", counts[UPGRADE],
          "skills", counts[ABILITY], flush=True)
    assert "time limit" not in result and counts[SEND] > 10, case
    assert "Checksum: " + digest in lines and end > SAVE_AT * 20
    bots = json.loads((root / "mid.sav.ai").read_text())
    assert set(bots) == ({"1", "2", "continuation.2"} if case == "bishop" else {"1", "2"})
    assert all(b"\x02\0\0\0bw" in bytes.fromhex(bots[slot]) for slot in ("1", "2"))
    replay = run("--replay", "match.rpl")
    assert replay[-1].startswith(f"Replay OK: {end} ticks, {sum(counts.values())} commands,")
    resumed = run("--load", "mid.sav", "--checksum-log", "continued.log")
    assert "Checksum: " + digest in resumed
    rows = (root / "match.log").read_text().splitlines()
    assert rows[0] == "# tickRate 20" and len(rows) == end // 20 + 2
    assert (root / "continued.log").read_text().splitlines() == [rows[0], *rows[1 + SAVE_AT:]]
    if case == "bishop":
        verified = run("--cow-snapshots", "--verify-restore-at", str(SAVE_AT),
                       "--verify-restore-ticks", "240")
        assert [line for line in verified if line.startswith("Restore ")] == [
            f"Restore OK ({mode}): 240 per-tick checks, from tick 240"
            for mode in ("snapshot", "serialized", "fresh serialized")]
        assert "Checksum: " + digest in verified
    return counts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("program", type=Path)
    parser.add_argument("templates", type=Path)
    parser.add_argument("--float", action="store_true")
    args = parser.parse_args()
    exe = args.program.resolve(strict=True)
    total = Counter()
    for case, seats in PAIRS.items():
        with tempfile.TemporaryDirectory(dir=exe.parent) as tmp:
            total.update(match(exe, args.templates.resolve(), Path(tmp), case, seats, args.float))
    assert total[UPGRADE] > 0 and total[ABILITY] > 0
    print("All four matches finished, replayed and resumed")


if __name__ == "__main__":
    main()
