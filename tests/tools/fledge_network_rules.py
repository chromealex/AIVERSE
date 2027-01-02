"""Check binding selection at the network builder boundary without a compiler."""
import sys
import unittest
from contextlib import redirect_stderr
from io import StringIO
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.fledge import build_battle as builder


class Staged(Exception):
    pass


class NetworkRules(unittest.TestCase):
    def invoke(self, name):
        version = (builder.ENGINE / "generated/VERSION").read_text()
        args = ["build_battle.py", "--app", name, "--rules", "module.fdg",
                "--rules-project", "game", "--rules-map", "maps/map.json",
                "--emit-c-only", "--release", "--target-arch", "arm64", "network.c"]
        with patch.object(sys, "argv", args), \
                patch.object(builder.shutil, "which", return_value="fledge"), \
                patch.object(builder.subprocess, "check_output", return_value=version), \
                patch.object(builder.subprocess, "run", side_effect=AssertionError("unexpected build")), \
                patch.object(builder.tempfile, "TemporaryDirectory") as temp, \
                patch.object(builder, "stage_sources") as sources, \
                patch.object(builder, "stage_rules") as rules, \
                patch.object(builder, "stage_host", side_effect=Staged) as host:
            temp.return_value.__enter__.return_value = "unused"
            with self.assertRaises(Staged):
                builder.main()
            self.assertEqual(sources.call_args.args[1], Path("module.fdg"))
            self.assertEqual(rules.call_args.args[1:], (Path("module.fdg"), Path("game"), Path("maps/map.json")))
            self.assertEqual(host.call_args.args[1], name)

    def test_judge_and_clients_use_same_binding(self):
        for name in ("server", "netbot", "battle", "headless"):
            with self.subTest(name=name):
                self.invoke(name)

    def test_unrelated_hosts_refuse_binding(self):
        for name in ("community", "voxel-server"):
            with self.subTest(name=name), redirect_stderr(StringIO()) as err, self.assertRaises(SystemExit):
                self.invoke(name)
            self.assertIn("--rules and --rules-project", err.getvalue())


if __name__ == "__main__":
    unittest.main()
