"""Check map-specific Fledge registration without building a runner."""
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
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
