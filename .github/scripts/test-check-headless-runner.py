"""Exercise the same selection gate used before desktop bot matches."""
from pathlib import Path
import runpy
import subprocess
import unittest

verify = runpy.run_path(str(Path(__file__).with_name("check-headless-runner.py")))["verify"]
BINARY = Path("build/Release/nemi_headless")


class MacPrerequisites(unittest.TestCase):
    def test_preflight(self):
        # Exercise only the checks preceding installation or network access.
        source = Path(__file__).with_name("setup-mac-runner.sh").read_text()
        checks = source[source.index("missing=()"):source.index("xcode_major=")]
        shell = """set -eu
die() { echo "$1"; exit 1; }
command() { [[ "$2" != "$absent" ]]; }
python3() { [[ "$*" == *tomllib* ]]; }
"""
        for absent in ("", "rustc", "cargo"):
            with self.subTest(absent=absent):
                result = subprocess.run(["bash", "-c", shell + "absent=" + absent + "\n" + checks],
                                        capture_output=True, text=True)
                self.assertEqual(result.returncode, int(bool(absent)))
                if absent:
                    self.assertIn(absent, result.stdout)


class Selection(unittest.TestCase):
    def setUp(self):
        self.tests = [{"name": name, "command": ["python3", "case.py", str(BINARY.resolve())]}
                      for name in ("fledge_headless_cli", "playtest_headless", "fledge_headless_openings")]
        self.tests.extend({"name": name, "command": ["python3", "-B", "tests/tools/fledge_match_suite.py"]}
                          for name in ("parallel_tick", "fledge_shared_match", "fledge_ecs_derived"))

    def test_selected(self):
        verify(self.tests, BINARY)

    def test_missing(self):
        for index, row in enumerate(self.tests):
            with self.subTest(test=row["name"]), self.assertRaisesRegex(ValueError, row["name"]):
                verify(self.tests[:index] + self.tests[index+1:], BINARY)

    def test_disabled(self):
        self.tests[1]["properties"] = [{"name": "DISABLED", "value": True}]
        with self.assertRaisesRegex(ValueError, "playtest_headless"):
            verify(self.tests, BINARY)

    def test_native_parallel_tick(self):
        self.tests[3]["command"] = ["nemi_parallel_tick_test"]
        with self.assertRaisesRegex(ValueError, "parallel_tick"):
            verify(self.tests, BINARY)

    def test_other_binary(self):
        self.tests[0]["command"][-1] += "_other"
        with self.assertRaisesRegex(ValueError, "fledge_headless_cli"):
            verify(self.tests, BINARY)


if __name__ == "__main__":
    unittest.main()
