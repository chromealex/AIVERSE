"""Catalog kit creation validates once. Rebuilds bind the same project offline."""
import json
import os
import shutil
import unittest

import fledge_headless_kit as fixture


@unittest.skipUnless(os.name == "posix", "the compiler double is an executable script")
class Catalog(unittest.TestCase):
    call = fixture.Kit.call

    def setUp(self):
        fixture.Kit.setUp(self)
        self.project = self.root / "sample"
        self.flags = ("--catalog-project", self.project)
        self.call(flags=self.flags, success=False)  # a generic kit has no admission digest
        self.kit = self.root / "bound"
        self.manifest = self.kit / "manifest.json"
        self.checker = self.engine / "tools/wizard_catalog.fdg"
        self.checker.parent.mkdir(exist_ok=True)
        self.checker.write_text("test checker")
        shutil.copyfile(fixture.REPO / "tools/fledge/headless_lab.py", self.repo / "tools/fledge/headless_lab.py")
        (self.engine / "game/headless_rules.fdg").write_text("no built-in registrations")
        (self.project / "scripts").mkdir(parents=True)
        (self.project / "game.json").write_text('{"maps":[{"file":"a.json"},{"file":"b.json"}]}')
        (self.project / "rules.json").write_text("{}")
        for letter in "ab":
            (self.project / f"{letter}.json").write_text(json.dumps({"scripts": [f"scripts/{letter}.lua"]}))
            (self.project / f"scripts/{letter}.lua").write_text("on('start',function() end)")

        # Instrument the builder double so rejection and the exact inventory
        # are observable separately from compilation of the kit payload.
        self.compiler.rename(self.compiler.with_name("builder"))
        self.compiler.write_text("""#!/usr/bin/env python3
from pathlib import Path
import json, os, sys
if sys.argv[1] == "run":
    assert sys.argv[2:-1] == ["--interpret", "--feature", "float", "tools/wizard_catalog.fdg"]
    doc = json.loads(Path(sys.argv[-1]).read_text())
    assert doc["sequences"] == [["scripts/a.lua"], ["scripts/b.lua"]]
    assert set(doc["sources"]) == {"scripts/a.lua", "scripts/b.lua"}
    print("ok" if "reject" not in doc["sources"].values() else "rejected")
    sys.exit(0)
if sys.argv[1] == "build" and Path(__file__).with_name("mutate").exists():
    script = Path(__file__).resolve().parents[3] / "sample/scripts/a.lua"
    script.write_text("changed")
builder = str(Path(__file__).with_name("builder"))
os.execv(builder, [builder, *sys.argv[1:]])
""")
        self.compiler.chmod(0o755)

    def test_changed_during_build(self):
        self.compiler.with_name("mutate").touch()
        self.call("create", flags=self.flags, success=False)
        self.assertTrue((self.kit / "program.c").is_file())
        self.assertFalse(self.manifest.exists())

    def test_inventory(self):
        self.call("create", flags=self.flags)
        doc = json.loads(self.manifest.read_bytes())
        self.assertRegex(doc["catalog"], r"^[0-9a-f]{64}$")
        self.assertIn("engine/fledge/tools/wizard_catalog.fdg", doc["inputs"])
        self.assertNotIn(str(self.root), json.dumps(doc))
        self.call(success=False)
        self.call(mode="deterministic", flags=self.flags, success=False)
        self.project.rename(self.root / "moved")
        moved = self.root / "moved"
        flags = ("--catalog-project", moved)
        self.call(flags=flags)
        for file in ("scripts/a.lua", "a.json", "b.json"):
            path = moved / file
            old = path.read_text()
            path.write_text("reject" if file.endswith(".lua") else "{}")
            self.call(flags=flags, success=False)
            path.write_text(old)
        a, b = moved / "a.json", moved / "b.json"
        left, right = a.read_text(), b.read_text()
        a.write_text(right)
        b.write_text(left)
        self.call(flags=flags, success=False)  # same set of sequences
        a.write_text(left)
        b.write_text(right)
        self.call(flags=flags)
        self.manifest.write_text(json.dumps(dict(doc, catalog=True)))
        self.call(flags=flags, success=False)
        self.manifest.write_text(json.dumps(doc))
        self.checker.write_text("changed")
        self.call(flags=flags, success=False)
        self.checker.write_text("test checker")
        (moved / "scripts/extra.lua").write_text("")
        self.call(flags=flags, success=False)

    def test_installers(self):
        native = self.project / "native"
        native.mkdir()
        installer = native / "project_native.fdg"
        installer.write_text("install")
        other = self.root / "other/native"
        shutil.copytree(native, other)
        flags = (*self.flags, "--native-dir", native)
        wrong = (*self.flags, "--native-dir", other)
        self.call("create", flags=self.flags, success=False)
        self.call("create", flags=wrong, success=False)
        self.call("create", flags=flags)
        self.call(flags=flags)
        self.call(flags=wrong, success=False)
        installer.write_text("replaced")
        self.call(flags=flags, success=False)
        installer.write_text("install")
        (native / "extra.cpp").write_text("")
        self.call(flags=flags, success=False)

    def test_refusal(self):
        for extra in (("--app", "community"), ("--pulse-v2",), ("--rules-map", ""),
                      ("--rules-project", self.project), ("--rules", "other.fdg")):
            self.call("create", flags=(*self.flags, *extra), success=False)
        (self.project / "scripts/b.lua").write_text("reject")
        self.call("create", flags=self.flags, success=False)
        self.assertFalse(self.manifest.exists())


if __name__ == "__main__":
    unittest.main()
