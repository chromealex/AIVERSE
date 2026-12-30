"""Use the real headless builder with a tiny local compiler double."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

REPO = Path(__file__).resolve().parents[2]


@unittest.skipUnless(os.name == "posix", "the compiler double is an executable script")
class Kit(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve()
        self.repo = self.root / "source"
        self.checkout = self.root / "compiler"
        self.kit = self.root / "kit"
        self.compiler = self.checkout / "target/release/fledge"

        def write(path, text):
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding="utf-8")

        for name in ("tools/fledge/headless_kit.py", "tools/fledge/build_battle.py",
                     "tools/fledge/headless_data.py", "tools/pkg/asset_packs.py",
                     "tools/release/release_assets.py", "tools/release/package_engine.py"):
            (self.repo / name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(REPO / name, self.repo / name)
        write(self.repo / "CMakeLists.txt", "project(NEMI VERSION 1.2.3)")
        write(self.repo / "apps/headless/fledge/main.fdg", "test entry")
        write(self.repo / "apps/headless/fledge/community.fdg", "test entry")
        self.engine = self.repo / "engine/fledge"
        write(self.engine / "generated/VERSION", "test pin")
        for name in ("fledge.toml", "fledge.lock", "game/system.fdg", "gpu.c", "shared.fdg", "project_native.fdg", "project_ai.fdg"):
            write(self.engine / name, name)
        (self.engine / "alias.fdg").symlink_to("shared.fdg")
        for name in ("LICENSE", "THIRD-PARTY-NOTICES", "std/lib/jpeg.c", "std/lib/png.c",
                     "std/lib/stb.c", "std/lib/deflate.c", "vendor/libdeflate/libdeflate.h",
                     "vendor/libdeflate/COPYING", "vendor/libdeflate/lib/utils.c",
                     "vendor/stb/LICENSE.txt", "vendor/stb/stb_image.h", "vendor/stb/stb_image_write.h"):
            write(self.checkout / name, name)
        write(self.compiler, """#!/usr/bin/env python3
from pathlib import Path
import os, sys
if sys.argv[1:] == ["--version"]:
    print("test pin")
elif sys.argv[1:] == ["fetch", "--locked"]:
    Path("locked").touch()
else:
    assert sys.argv[1:6] == ["build", "--release", "--feature", "float", "--target-arch"]
    assert sys.argv[6:8] == ["x86_64", "main.fdg"]
    assert Path("locked").exists() and Path("main.fdg").read_text() == "test entry"
    assert "nemi-1.2.3|test_pin|" in Path("standalone_build.fdg").read_text()
    if Path("project_ai.fdg").read_text() == "policy":
        assert Path("project_native.fdg").read_text() == "install"
        assert Path("decision.fdg").read_text() == "plan"
    Path(os.environ["FLEDGE_EMIT_C"]).write_text("int main(void){return 0;}")
""")
        self.compiler.chmod(0o755)
        self.call("create")

    def call(self, cmd="verify", arch="x86_64", mode="float", success=True, flags=()):
        env = dict(os.environ, FLEDGE_HOME=str(self.root / "empty"))
        env["FLEDGE"] = str(self.compiler if cmd == "create" else self.root / "missing")
        result = subprocess.run([sys.executable, "-B", self.repo / "tools/fledge/headless_kit.py",
                                 cmd, self.kit, "--arch", arch, "--mode", mode, *flags],
                                capture_output=True, text=True, env=env, timeout=90)
        output = result.stdout + result.stderr
        self.assertNotIn(str(self.root), output)
        self.assertNotIn("Traceback", output)
        self.assertEqual(result.returncode == 0, success, output)

    def test_community_entry(self):
        flags = ["--app", "community"]
        self.call(flags=flags, success=False)
        self.kit = self.root / "host kit"
        self.call("create", flags=flags)
        self.call(flags=flags)
        self.call(success=False)
        self.call(flags=[*flags, "--native-dir", self.root], success=False)
        (self.repo / "apps/headless/fledge/main.fdg").write_text("different game")
        self.call(flags=flags)
        (self.repo / "apps/headless/fledge/community.fdg").write_text("different host")
        self.call(flags=flags, success=False)

    def test_map_rule_kit(self):
        from fledge_headless_rule_sets import create
        game = self.root / "rule project"
        create(game)
        args = ["--rules-project", game, "--rules", game / "ports.json"]
        self.call(flags=args, success=False)
        self.kit = self.root / "map kit"
        self.call("create", flags=args)
        self.call(flags=args)
        self.call(success=False)
        self.call(flags=[*args, "--rules-map", "a.json"], success=False)
        for name in ("b.fdg", "a.json", "scripts/b.lua", "ports.json", "rules.json"):
            path = game / name
            original = path.read_bytes()
            path.write_bytes(original + b" ")
            self.call(flags=args, success=False)
            path.write_bytes(original)
        relocated = self.root / "relocated"
        game.rename(relocated)
        self.call(flags=["--rules-project", relocated, "--rules", relocated / "ports.json"])

    def test_bound_project(self):
        project = self.root / "example project"
        native = project / "native"
        native.mkdir(parents=True)
        shared = project / "fledge"
        shared.mkdir()
        args = ["--native-dir", native]
        self.call(flags=args, success=False)
        installer = native / "project_native.fdg"
        installer.write_text("install")
        ai = native / "project_ai.fdg"
        ai.write_text("policy")
        decision = shared / "decision.fdg"
        decision.write_text("plan")
        self.call(flags=args, success=False)
        self.kit = self.root / "bound"
        self.call("create", flags=args)
        self.call(success=False)
        self.call(flags=args)
        self.call(flags=[*args, "--pulse-v2"], success=False)
        for path in (installer, ai, decision):
            original = path.read_bytes()
            path.write_text("changed")
            self.call(flags=args, success=False)
            path.write_bytes(original)
        (shared / "extra.fdg").touch()
        self.call(flags=args, success=False)
        (shared / "extra.fdg").rename(shared / "extra_fdg.fdg")
        self.call(flags=args)
        ai.rename(native / "disabled")
        self.call(flags=args, success=False)

    def test_local_reuse(self):
        self.call("create", success=False)
        self.checkout.rename(self.root / "offline")
        self.call()
        self.call(arch="arm64", success=False)
        self.call(mode="deterministic", success=False)
        manifest = self.kit / "manifest.json"
        self.assertNotIn(str(self.root), manifest.read_text())
        data = json.loads(manifest.read_text())
        self.assertEqual(data["engine"], "1.2.3")
        self.assertEqual(data["fledge"], "test pin")
        manifest.write_text(json.dumps(dict(data, platform="another-system")))
        self.call(success=False)

    def test_modified_inputs(self):
        for path in (self.repo / "CMakeLists.txt", self.repo / "apps/headless/fledge/main.fdg",
                     self.engine / "game/system.fdg", self.engine / "generated/VERSION",
                     self.engine / "fledge.lock", self.engine / "gpu.c",
                     self.kit / "program.c", self.kit / "std/lib/png.c",
                     self.kit / "vendor/libdeflate/lib/utils.c", self.kit / "LICENSE"):
            with self.subTest(name=path.name):
                old = path.read_bytes()
                path.write_bytes(b"project(NEMI VERSION 1.2.4)")
                self.call(success=False)
                path.write_bytes(old)
        (self.engine / "ignored_test.fdg").touch()
        self.call()
        (self.engine / "added.fdg").touch()
        self.call(success=False)

    def test_metadata(self):
        finder = self.kit / ".DS_Store"
        finder.write_bytes(b"fixture")
        self.call(success=sys.platform == "darwin")
        finder.rename(self.kit / "unexpected.c")
        self.call(success=False)
        finder.symlink_to("program.c")
        (self.kit / "unexpected.c").rename(self.root / "outside")
        self.call(success=False)

    def test_linked_inputs(self):
        original = self.kit / "vendor/stb/stb_image.h"
        saved = self.root / "outside"
        original.rename(saved)
        self.call(success=False)
        original.symlink_to(saved)
        self.call(success=False)


if __name__ == "__main__":
    unittest.main()
