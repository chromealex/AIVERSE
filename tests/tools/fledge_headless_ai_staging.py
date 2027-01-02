"""Check project overrides up to the host staging boundary, without running Fledge."""
import errno
import io
import sys
import tempfile
import unittest
from contextlib import redirect_stderr
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge import build_battle as builder


class Staged(Exception):
    """Stop before dependency fetch and build."""


class PolicyStaging(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.ai = self.root / "my policies.fdg"
        self.native = self.root / "installers.fdg"
        self.ai.write_bytes(b"// custom policies\n")
        self.native.write_bytes(b"// custom installers\n")

    def test_only_finder_metadata_after_success_is_tolerated(self):
        for name in (".DS_Store", "unfinished.c"):
            path = self.root / ("stage-" + name)
            path.mkdir()
            (path / name).write_bytes(b"data")
            with patch.object(builder.sys, "platform", "darwin"), patch.object(
                    builder.tempfile, "TemporaryDirectory") as temp:
                temp.return_value.__enter__.return_value = str(path)
                temp.return_value.__exit__.side_effect = OSError(errno.ENOTEMPTY, "busy", str(path))
                if name == ".DS_Store":
                    with redirect_stderr(io.StringIO()), builder.staging_directory(self.root) as folder:
                        self.assertEqual(folder, path)
                else:
                    with self.assertRaises(OSError), builder.staging_directory(self.root):
                        pass
                with self.assertRaises(OSError), builder.staging_directory(self.root):
                    raise OSError(errno.EIO, "build failed")

    def invoke(self, *args):
        argv = ["build_battle.py", str(self.root / "headless"), *map(str, args)]
        version = (builder.ENGINE / "generated/VERSION").read_text(encoding="utf-8")
        with patch.object(sys, "argv", argv), patch.object(builder.shutil, "which", return_value="fledge"), \
                patch.object(builder.subprocess, "check_output", return_value=version), \
                patch.object(builder.subprocess, "run", side_effect=AssertionError("unexpected build")):
            builder.main()

    def test_independent_bindings(self):
        defaults = {k: (builder.ENGINE / f"project_{k}.fdg").read_bytes() for k in ("native", "ai")}
        for chosen in ({"ai": self.ai}, {"ai": self.ai, "native": self.native}, {"native": self.native}, {}):
            def check(folder, app):
                self.assertEqual(app, "headless")
                for kind, original in defaults.items():
                    staged = folder / f"project_{kind}.fdg"
                    if kind in chosen:
                        self.assertFalse(staged.is_symlink())
                        self.assertEqual(staged.read_bytes(), chosen[kind].read_bytes())
                    else:
                        self.assertEqual(staged.read_bytes(), original)
                raise Staged

            args = [item for k, path in chosen.items() for item in (f"--{k}", path)]
            with self.subTest(selected=list(chosen)), patch.object(builder, "stage_host", check), self.assertRaises(Staged):
                self.invoke("--app", "headless", *args)
        for k, original in defaults.items():
            self.assertEqual((builder.ENGINE / f"project_{k}.fdg").read_bytes(), original)

    def test_parallel_module_tests(self):
        imports = self.root / "imports"
        imports.mkdir()
        (imports / "game").mkdir()
        (imports / "demo.fdg").touch()
        (imports / "test_process__148bj9j.fdg").touch()
        builder.stage(self.ai, imports)
        (imports / self.ai.name).rename(imports / "demo_test.fdg")
        with patch.object(builder, "ENGINE", imports):
            builder.stage_sources(self.root)
        self.assertTrue((self.root / "demo.fdg").is_file())
        self.assertFalse((self.root / "demo_test.fdg").is_symlink())
        self.assertFalse((self.root / "demo_test.fdg").exists())
        self.assertFalse((self.root / "test_process__148bj9j.fdg").exists())

    def test_pulse_feature_requires_its_installer(self):
        for args in ([], ["--native", self.native]):
            err = io.StringIO()
            with redirect_stderr(err), self.assertRaises(SystemExit) as result:
                self.invoke("--app", "headless", "--pulse-v2", *args)
            self.assertEqual(result.exception.code, 2)
            self.assertIn("--pulse-v2 requires", err.getvalue())

    def test_shared_decisions(self):
        project = ROOT / "games/bunker-wars"
        ai = project / "native/project_ai.fdg"
        engine_real = self.root / "real.fdg"
        engine_real.write_bytes(b"engine")
        builder.stage_ai_modules(self.root, ai)
        for name in ("battle", "ranks", "script", "ashley", "bishop", "skills"):
            source = project / f"fledge/{name}.fdg"
            self.assertEqual((self.root / source.name).read_bytes(), source.read_bytes())
        self.assertEqual(engine_real.read_bytes(), b"engine")
        self.assertFalse((self.root / "nemi_bunker_wars_fdg.fdg").exists())

    def test_invalid_module_or_target(self):
        directory = self.root / "directory.fdg"
        directory.mkdir()
        wrong = self.root / "policies.cpp"
        wrong.touch()
        invalid = [("headless", p) for p in (directory, wrong, self.root / "missing.fdg")]
        invalid.extend((app, self.ai) for app in (*builder.NETWORK, "community"))
        for app, path in invalid:
            err = io.StringIO()
            with self.subTest(app=app, name=path.name), redirect_stderr(err):
                with self.assertRaises(SystemExit) as result:
                    self.invoke("--app", app, "--ai", path)
                self.assertEqual(result.exception.code, 2)
                self.assertIn("--ai requires --app headless", err.getvalue())


if __name__ == "__main__":
    unittest.main()
