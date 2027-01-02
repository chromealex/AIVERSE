#!/usr/bin/env python3
"""Protocol and negative tests for the comparator. No headless runner is invoked."""
import json
import struct
import tempfile
import unittest
from pathlib import Path
from subprocess import CompletedProcess
from unittest.mock import patch

import fledge_headless_processes as check


class ProcessesHarness(unittest.TestCase):
    def compare(self, case="demo", fault=""):
        calls = []

        def fixture(args, *, cwd, **kwargs):
            def option(name):
                return args[args.index(name) + 1]

            self.assertEqual((option("--seed"), option("--max-seconds")), ("1", "6"))
            self.assertEqual(option("--project"), "planet-demo")
            reader = args[0]
            log = option("--checksum-log")
            start = 0
            lines = []
            if "--load" in args:
                source = option("--load")
                self.assertEqual(source, ("native" if reader == "fledge" else "fledge") + ".sav")
                self.assertTrue((cwd / (source + ".ai")).is_file())
                lines.append(f"Loaded {source}: t=2s")
                start = 40
            if "--save" in args:
                self.assertEqual(option("--save-at"), "2")
                save = option("--save")
                self.assertEqual(save, reader + ".sav")
                tags = list(check.schemas(case))
                if fault == "registration":
                    tags.pop(0)
                data = struct.pack("<4sIQIBI", b"AVS5", 15, 1, 20, 0, 40)
                for name, kind in tags:
                    data += struct.pack("<I", len(name)) + name.encode() + struct.pack("<BII", kind, 1, 0)
                if fault == "archive" and reader == "fledge":
                    data += b"!"
                data += struct.pack("<Q", 40)
                (cwd / save).write_bytes(data)
                bot = "de" if fault == "bot" and reader == "fledge" else "be"
                (cwd / (save + ".ai")).write_text(json.dumps({"1": bot, "2": "ef"}), encoding="utf-8")
                lines.append(f"Saved {save}: t=2s, {len(data)} bytes, checksum {40:016x}")
            if "--cow-snapshots" in args:
                self.assertEqual((option("--verify-restore-at"), option("--verify-restore-ticks")), ("2", "40"))
                for mode in ("snapshot", "serialized", "fresh serialized"):
                    lines.append(f"Restore OK ({mode}): 40 per-tick checks, from tick 40")
                if fault == "restore":
                    lines.pop()
            rows = ["# tickRate 20"]
            for tick in [*range(start + 20, 121, 20), 120]:
                bad = fault == log and tick == 80
                rows.append(f"{tick} {tick + bad:016x}")
            if fault == "missing":
                rows.pop()
            if fault == "duplicate":
                rows[-1] = "120 0000000000000000"
            (cwd / log).write_text("\n".join(rows) + "\n", encoding="ascii")
            lines += [f"Result: winner=none (time limit)  6 game-s  commands=0  sim={len(calls)} ms",
                      "Player: slot=1", "Player: slot=2", f"Events: spawned={start}", f"Checksum: {120:016x}"]
            calls.append(log)
            return CompletedProcess(args, 2 if fault == "runner" else 0, "\n".join(lines), "")

        with tempfile.TemporaryDirectory() as tmp, patch.object(check.subprocess, "run", fixture):
            root = Path(tmp)
            self.assertEqual(check.check(case, root, "native", "fledge"), f"{120:016x}")
            self.assertEqual(calls, ["native.log", "native-restore.log", "fledge.log", "fledge-restore.log",
                                     "native-resumed.log", "fledge-resumed.log"])
            demo = root / "planet-demo"
            rules = json.loads((demo / "rules.json").read_text(encoding="utf-8"))
            config = rules["nativeModules"][0]["config"]
            if case == "demo":
                for filename in ("game.json", "rules.json", "maps/planet.json"):
                    self.assertEqual((demo / filename).read_bytes(), (check.PROJECT / filename).read_bytes())
            elif case == "banks":
                self.assertEqual(config["planetBanks"]["foundations"], ["station"])
                planet = json.loads((demo / "maps/planet.json").read_text(encoding="utf-8"))
                self.assertTrue(planet["world"]["bodies"][0]["nereid"]["conserveVolume"])
            else:
                plant = config["planetForest"]["plants"][0]
                self.assertEqual(plant.get("habit", "tree"), "grass" if case == "grass" else "tree")

    def test_protocol(self):
        for case in check.CASES:
            with self.subTest(case=case):
                self.compare(case)

    def test_desync_before_final_tick(self):
        for name in ("fledge", "native-restore", "fledge-restore", "native-resumed", "fledge-resumed"):
            with self.subTest(name=name), self.assertRaisesRegex(AssertionError, name + " tick 80"):
                self.compare(fault=name + ".log")

    def test_bad_evidence(self):
        for problem, message in (("registration", "echo.portal"), ("missing", "row count"),
                                 ("duplicate", "repeated tick"), ("restore", "restore"),
                                 ("archive", "byte mismatch"), ("bot", "bot state mismatch"),
                                 ("runner", "native")):
            with self.subTest(problem=problem), self.assertRaisesRegex(AssertionError, message):
                self.compare(fault=problem)


if __name__ == "__main__":
    unittest.main()
