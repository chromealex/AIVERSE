"""Check map-specific Fledge registration without building a runner."""
import json
import sys
import tempfile
import unittest
from unittest.mock import patch
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.fledge import build_battle as builder
from tools.fledge.build_battle import stage_rules


class MapRules(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name) / "game"
        self.out = self.root.parent / "out"
        self.out.mkdir()
        (self.root / "scripts").mkdir(parents=True)
        for name in ("a", "b"):
            (self.root / f"scripts/{name}.lua").write_text("return 1")
        (self.root / "game.json").write_text('{"rules":"base.json"}')
        (self.root / "base.json").write_text('{"scripts":["scripts/a.lua",2,"scripts/a.lua"]}')
        (self.root / "map.json").write_text('// map\n{"scripts":["scripts/b.lua","scripts/a.lua"]}')
        self.module = self.root / "rules.fdg"
        self.module.write_text("")

    def staged(self, name=None):
        stage_rules(self.out, self.module, self.root, name)
        text = (self.out / "headless_binding.fdg").read_text()
        return json.loads(text.split("names: ")[1].splitlines()[0])

    def test_battle_binding(self):
        class Staged(Exception):
            pass

        def inspect(folder, app):
            self.assertEqual(app, "battle")
            text = (folder / "headless_binding.fdg").read_text()
            names = json.loads(text.split("names: ")[1].splitlines()[0])
            self.assertEqual(names, ["scripts/a.lua", "scripts/b.lua"])
            self.assertEqual((folder / "project_rules.fdg").read_bytes(), self.module.read_bytes())
            raise Staged

        argv = ["build_battle.py", str(self.out / "battle"), "--app", "battle",
                "--rules", str(self.module), "--rules-project", str(self.root), "--rules-map", "map.json"]
        version = (builder.ENGINE / "generated/VERSION").read_text(encoding="utf-8")
        with patch.object(sys, "argv", argv), patch.object(builder.shutil, "which", return_value="fledge"), \
                patch.object(builder.subprocess, "check_output", return_value=version), \
                patch.object(builder, "stage_sources") as sources, patch.object(builder, "stage_host", inspect), \
                patch.object(builder.subprocess, "run", side_effect=AssertionError("unexpected build")), \
                self.assertRaises(Staged):
            builder.main()
        self.assertEqual(sources.call_args.args[1], self.module)

    def test_nested_rules_precede_map(self):
        parts = self.root / "parts"
        parts.mkdir()
        for name in ("c", "d", "e"):
            (self.root / f"scripts/{name}.lua").write_text("return 1")
        (self.root / "base.json").write_text(
            '{"scripts":["scripts/a.lua"],"include":["parts/first.json","parts/last.json"]}')
        (parts / "first.json").write_text('{"include":"child.json","scripts":["scripts/d.lua"]}')
        (parts / "child.json").write_text('{"scripts":["scripts/a.lua","scripts/c.lua"]}')
        (parts / "last.json").write_text('{"scripts":["scripts/e.lua"]}')
        self.assertEqual(self.staged("map.json"), [f"scripts/{n}.lua" for n in "adceb"])

    def test_invalid_fragments(self):
        for value in ("base.json", "../outside.json", [2], {"path": "file.json"}):
            with self.subTest(value=value), self.assertRaises(ValueError):
                (self.root / "base.json").write_text(json.dumps({"include": value}))
                self.staged()

    def test_map_after_rules(self):
        self.assertEqual(self.staged("map.json"), ["scripts/a.lua", "scripts/b.lua"])

    def test_map_only(self):
        (self.root / "base.json").write_text("{}")
        self.assertEqual(self.staged("map.json"), ["scripts/b.lua", "scripts/a.lua"])

    def test_default(self):
        self.assertEqual(self.staged(), ["scripts/a.lua"])

    def test_escape(self):
        with self.assertRaisesRegex(ValueError, "outside project"):
            self.staged("../map.json")

    def test_missing_source(self):
        (self.root / "scripts/b.lua").unlink()
        with self.assertRaisesRegex(ValueError, "missing Lua entry"):
            self.staged("map.json")


if __name__ == "__main__":
    unittest.main()
