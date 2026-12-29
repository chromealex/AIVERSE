#!/usr/bin/env python3
"""Compare deterministic Gather Lab runs and exchange archives in both directions.

Pass the Fledge headless runner and a native nemi_headless built with
NEMI_FLEDGE_HEADLESS=OFF and NEMI_NATIVE_DIR pointing to the example's native
directory. The optional LLM cases exercise expiry and fallback without a host.
"""
import argparse
import json
import re
import shutil
import subprocess
import tempfile
from pathlib import Path


PROJECT = Path(__file__).resolve().parents[2] / "examples/native/universal_ai_gather"
CASES = ("contention", "community", "dialogue", "strategy", "both")
SAVE_SECOND = 4
HZ = 20


def project(case, root):
    game = root / "lab"
    shutil.copytree(PROJECT, game, ignore=shutil.ignore_patterns("native"))
    if case == "community":
        return
    path = game / "rules.json"
    rules = json.loads(path.read_text(encoding="utf-8"))
    cfg = rules["nativeModules"][0]["config"]
    if case == "contention":
        # tests/ecs_ai_gather_gamecore_test.cpp, three workers and two slots.
        del cfg["community"]
        cfg["actors"][0]["definition"] = 1
        planning = cfg["planning"]
        planning["tickCredits"] = 128
        for key in ("organization", "intelligence", "story", "dialogue",
                    "evolution", "creativity", "llmBridge"):
            del planning["sharedBudget"][key]
    else:
        cfg["community"]["llmReplyTicks"] = 600 if case in ("dialogue", "both") else 0
        cfg["community"]["llmStrategyTicks"] = 600 if case in ("strategy", "both") else 0
    path.write_text(json.dumps(rules, indent=2) + "\n", encoding="utf-8")


def compare(label, actual, expected):
    for index, (row, want) in enumerate(zip(actual, expected), 1):
        if row != want:
            raise AssertionError((label, "line", index, row, "expected", want))
    if len(actual) != len(expected):
        raise AssertionError((label, "row count", len(actual), len(expected)))


def check(case, root, native, fledge):
    root.mkdir()
    project(case, root)
    seconds = 301 if case == "community" else 150
    programs = {"native": native, "fledge": fledge}

    def run(reader, *args):
        p = subprocess.run([programs[reader], "--project", "lab", "--seed", "29",
                            "--max-seconds", str(seconds), *args],
                           cwd=root, capture_output=True, text=True, timeout=600)
        if p.returncode:
            raise AssertionError((case, reader, args, p.returncode, p.stdout[-512:], p.stderr[-512:]))
        return p.stdout.splitlines()

    def log(name, lines):
        text = (root / (name + ".log")).read_text(encoding="ascii")
        rows = text.splitlines()
        assert text.endswith("\n") and rows[0] == "# tickRate 20", (case, name)
        assert all(re.fullmatch(r"[0-9]+ [0-9a-f]{16}", row) for row in rows[1:]), (case, name)
        assert "Checksum: " + rows[-1].split()[1] in lines, (case, name, rows[-1])
        return rows

    for reader in programs:
        lines = run(reader, "--record", reader + ".rpl", "--save", reader + ".sav",
                    "--save-at", str(SAVE_SECOND), "--checksum-log", reader + ".log")
        rows = log(reader, lines)
        for suffix in (".rpl", ".sav", ".sav.ai"):
            assert (root / (reader + suffix)).stat().st_size > 0, (case, reader, suffix)
        assert any(line.startswith(f"Saved {reader}.sav: t={SAVE_SECOND}s,") and
                   line.endswith("checksum " + rows[SAVE_SECOND].split()[1]) for line in lines), (case, reader)
        result = next(line.split("  sim=")[0] for line in lines if line.startswith("Result:"))
        report = [result] + [line for line in lines if line.startswith(("Player:", "Events:", "  t="))]
        if reader == "native":
            reference, expected = rows, report
            end = int(rows[-1].split()[0])
            assert end == 3000 if case != "community" else 6000 <= end <= 6020, (case, end)
            compare(case, [int(row.split()[0]) for row in rows[1:]],
                    list(range(HZ, end + 1, HZ)) + [end])
            if end % HZ == 0:
                assert rows[-2] == rows[-1], (case, rows[-2:])
            commands = int(result.split("commands=")[1])
            status = [line for line in lines if line.startswith("  t=")][-1]
            ore = int(re.search(r"Autonomous workers[^|]* ore=(\d+)", status)[1])
            assert ore > 0 and (case != "contention" or ore == 90), (case, status)
        else:
            compare(case, rows, reference)
            compare(case, report, expected)

    for reader, source in (("native", "fledge"), ("fledge", "native")):
        name = reader + "-resumed"
        lines = run(reader, "--load", source + ".sav", "--checksum-log", name + ".log")
        assert f"Loaded {source}.sav: t={SAVE_SECOND}s" in lines, (case, reader)
        compare((case, reader, "resume"), log(name, lines)[1:], reference[SAVE_SECOND + 1:])
        replay = run(reader, "--replay", source + ".rpl")
        want = f"Replay OK: {end} ticks, {commands} commands, {len(reference) - 2} checkpoints"
        assert want in replay, (case, reader, replay[-2:], want)
    print(case, reference[-1], "ore", ore, "OK", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("native", type=Path)
    parser.add_argument("--case", choices=CASES, action="append")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        for case in args.case or CASES:
            check(case, Path(tmp) / case, args.native.resolve(strict=True), args.fledge.resolve(strict=True))
