#!/usr/bin/env python3
"""Exercise the distinction between optional module discovery and required Fledge suites."""
import io
import json
from contextlib import redirect_stdout
from pathlib import Path
import subprocess
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools/fledge"))
import module_tests

EMPTY = {"ok": False, "passed": 0, "failed": 0, "errors": [{"code": "FDG0031"}]}


class ModuleTests(unittest.TestCase):
    def run_case(self, status, output, **kwargs):
        result = subprocess.CompletedProcess([], status, stdout=output)
        log = io.StringIO()
        with patch.object(module_tests.subprocess, "run", return_value=result), redirect_stdout(log):
            good = module_tests.test("fledge", ".", "game/sample.fdg", "--feature", "float", **kwargs)
        return good, log.getvalue()

    def test_required_suite(self):
        good, log = self.run_case(2, json.dumps(EMPTY))
        self.assertFalse(good)
        self.assertIn("FDG0031", log)

    def test_discovered_empty_module(self):
        warning = json.dumps({"ok": True, "warnings": [{"code": "FDG2003"}]})
        for prefix in ("", warning + "\n"):
            good, log = self.run_case(2, prefix + json.dumps(EMPTY), discovered=True)
            self.assertTrue(good)
            self.assertIn("game/sample.fdg --feature float: skipped", log)
            self.assertNotIn("passed", log)

    def test_real_failures(self):
        for status, output in (
            (1, json.dumps(EMPTY)),
            (2, json.dumps(dict(EMPTY, failed=1))),
            (2, json.dumps(dict(EMPTY, errors=EMPTY["errors"] + [{"code": "FDG0009"}]))),
            (2, json.dumps({"ok": False, "errors": [{"code": "FDG0009"}]}) + "\n" + json.dumps(EMPTY)),
            (2, "invalid response"),
            (0, "invalid response"),
            (-9, ""),
        ):
            with self.subTest(status=status, output=output):
                good, log = self.run_case(status, output, discovered=True)
                self.assertFalse(good)
                self.assertNotIn("skipped", log)

    def test_project_decisions_stay_in_staging(self):
        staged = Path("staged")
        modules = [("engine/fledge", "game/bw_ai_controller.fdg"), ("engine/fledge", "game/other.fdg")]
        with patch.object(module_tests, "test", return_value=True) as call:
            self.assertEqual(list(module_tests.waiting_tests("compiler", staged, modules)), [True] * 4)
        self.assertEqual([x.args[1] for x in call.call_args_list],
                         [staged, staged, module_tests.ROOT / "engine/fledge", module_tests.ROOT / "engine/fledge"])
        self.assertEqual(call.call_args_list[1].args[3:], ("--feature", "float"))

    def test_pass(self):
        good, log = self.run_case(0, 'test output\n{"ok":true,"passed":1,"failed":0}', discovered=True)
        self.assertTrue(good)
        self.assertIn("passed", log)


if __name__ == "__main__":
    unittest.main()
