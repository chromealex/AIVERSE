#!/usr/bin/env python3
"""tools/agents/workcopy.py on a throwaway repository: lean copies, reuse, refusals, slots."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import time
import unittest

TOOL = Path(__file__).resolve().parents[2] / "tools/agents/workcopy.py"


class WorkCopy(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        base = Path(self.tmp.name).resolve()
        self.repo, self.root = base / "repo", base / "copies"
        self.env = {k: v for k, v in os.environ.items() if not k.startswith(("GIT_", "BUILD_", "AIVERSE_"))}
        self.env.update(GIT_CONFIG_GLOBAL=os.devnull, GIT_CONFIG_NOSYSTEM="1", BUILD_ROOT=str(base / "builds"))
        self.git(base, "init", "-q", "--bare", "origin.git")
        self.git(base, "init", "-q", "-b", "main", "repo")
        for k, v in (("user.name", "t"), ("user.email", "t@example.invalid"), ("core.autocrlf", "false")):
            self.git(self.repo, "config", k, v)
        manifest = {"test_reports": ["docs/evidence/a.json"]}
        for path, text in {"engine/a.cpp": "int a;", "docs/evidence/a.json": "{}", "docs/evidence/a.log": "ok",
                           "docs/evidence/b.json": "{}", "docs/devlog/media/x/big.png": "x" * 2_000_000,
                           "docs/devlog/systems.json": "{}", "docs/features/f.json": json.dumps(manifest),
                           ".gitignore": "build/\n*.secret\n"}.items():
            file = self.repo / path
            file.parent.mkdir(parents=True, exist_ok=True)
            file.write_text(text)
        self.git(self.repo, "add", "-A")
        self.git(self.repo, "commit", "-qm", "init")
        self.git(self.repo, "remote", "add", "origin", str(base / "origin.git"))
        self.git(self.repo, "push", "-q", "origin", "main")

    def tearDown(self):
        self.tmp.cleanup()

    def git(self, cwd, *args):
        return subprocess.run(["git", *args], cwd=cwd, env=self.env, check=True, capture_output=True, text=True).stdout

    def tool(self, cwd, *args, ok=True):
        p = subprocess.run([sys.executable, str(TOOL), *args], cwd=cwd, env=self.env, capture_output=True, text=True)
        self.assertEqual(p.returncode == 0, ok, p.stdout + p.stderr)
        return p.stdout + p.stderr

    def take(self, branch, owner="a", ok=True):
        out = self.tool(self.repo, "take", branch, "--base", "origin/main", "--owner", owner, "--root", str(self.root), ok=ok)
        return out, self.root / branch

    def test_lean_copy_leaves_archives_out_and_is_clean(self):
        _, copy = self.take("t1")
        self.assertTrue((copy / "engine/a.cpp").exists() and (copy / "docs/devlog/systems.json").exists())
        self.assertFalse((copy / "docs/evidence").exists() or (copy / "docs/devlog/media").exists())
        self.assertEqual(self.git(copy, "status", "--porcelain"), "")
        self.assertTrue((self.repo / "docs/evidence/a.json").exists(), "the main checkout stays full")
        # A commit from a lean copy keeps the files it does not show, and new folders appear by themselves.
        (copy / "newdir").mkdir()
        (copy / "newdir/n.cpp").write_text("int n;")
        self.git(copy, "add", "-A")
        self.git(copy, "commit", "-qm", "work")
        self.assertEqual(self.git(copy, "diff", "--name-only", "origin/main", "HEAD").split(), ["newdir/n.cpp"])

    def test_open_feature_and_new_evidence(self):
        _, copy = self.take("t1")
        self.tool(copy, "open", "--feature", "f")
        self.assertEqual(sorted(p.name for p in (copy / "docs/evidence").iterdir()), ["a.json", "a.log"])
        self.tool(copy, "open", "docs/evidence/new.*")
        (copy / "docs/evidence/new.json").write_text("{}")
        self.git(copy, "add", "docs/evidence/new.json")
        self.git(copy, "commit", "-qm", "evidence")
        self.assertTrue((copy / "docs/evidence/new.json").exists())
        self.tool(copy, "full")
        self.assertTrue((copy / "docs/devlog/media/x/big.png").exists())
        self.assertIn("2 MB -> 0 MB", self.tool(copy, "slim", "--owner", "a"))
        self.tool(copy, "open", "../x", ok=False)

    def test_reuse_keeps_the_build_tree(self):
        _, copy = self.take("t1")
        (copy / "build").mkdir()
        (copy / "build/a.o").write_text("o")
        self.tool(copy, "release", "--owner", "a")
        out, fresh = self.take("t2", owner="b")
        self.assertIn("reused", out)
        self.assertFalse(fresh.exists())
        self.assertTrue((copy / "build/a.o").exists())
        self.assertEqual(self.git(copy, "branch", "--show-current").strip(), "t2")
        out, third = self.take("t3")
        self.assertIn("created", out)
        self.assertTrue(third.exists(), "a busy copy is never handed out")

    def test_release_never_loses_work(self):
        _, copy = self.take("t1")
        self.assertIn("belongs to a", self.tool(copy, "release", "--owner", "b", ok=False))
        (copy / "note.txt").write_text("mine")
        self.assertIn("note.txt", self.tool(copy, "release", "--owner", "a", ok=False))
        self.git(copy, "add", "-A")
        self.git(copy, "commit", "-qm", "note")
        self.assertIn("push", self.tool(copy, "release", "--owner", "a", ok=False))
        self.git(copy, "push", "-q", "origin", "t1")
        (copy / "k.secret").write_text("k")
        self.assertIn("k.secret", self.tool(copy, "release", "--remove", "--owner", "a", ok=False))
        (copy / "k.secret").unlink()
        self.tool(copy, "release", "--remove", "--owner", "a")
        self.assertFalse(copy.exists())
        self.assertIn("t1", self.git(self.repo, "branch", "--list", "t1"))

    def test_edited_free_copy_is_skipped(self):
        _, copy = self.take("t1")
        self.tool(copy, "release", "--owner", "a")
        (copy / "engine/a.cpp").write_text("int edited;")
        out, _ = self.take("t2")
        self.assertIn("created", out)
        self.assertEqual((copy / "engine/a.cpp").read_text(), "int edited;")

    def test_one_copy_per_branch_and_main_is_protected(self):
        self.take("t1")
        self.assertIn("already checked out", self.take("t1", ok=False)[0])
        for args in (("slim", "--owner", "a"), ("release", "--owner", "a"), ("full",)):
            self.assertIn("main checkout", self.tool(self.repo, *args, ok=False))

    def test_parallel_takes_get_different_copies(self):
        copies = [self.take(f"old{i}")[1] for i in range(2)]
        for c in copies:
            self.tool(c, "release", "--owner", "a")
        runs = [subprocess.Popen([sys.executable, str(TOOL), "take", f"n{i}", "--base", "origin/main", "--owner", f"o{i}",
                                  "--no-fetch", "--root", str(self.root)], cwd=self.repo, env=self.env,
                                 stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True) for i in range(4)]
        outs = [r.communicate()[0] for r in runs]
        self.assertEqual([r.returncode for r in runs], [0] * 4)
        self.assertEqual(len({o.splitlines()[0].split(": ")[1] for o in outs}), 4)

    def test_status_and_env(self):
        _, copy = self.take("t1", owner="agent-x")
        rows = {r["branch"]: r for r in json.loads(self.tool(self.repo, "status", "--json"))}
        self.assertEqual((rows["t1"]["state"], rows["t1"]["owner"], rows["t1"]["saves"]), ("busy", "agent-x", 0.0))
        self.assertEqual(rows["main"]["state"], "main")
        self.assertIn(f"CCACHE_BASEDIR={copy}", self.tool(copy, "env").replace("'", ""))

    def test_slot_is_exclusive_and_passes_the_exit_code(self):
        log = Path(self.tmp.name) / "log"
        body = f"import time;f=open({str(log)!r},'a');f.write('<');f.flush();time.sleep(.3);f.write('>')"
        runs = [subprocess.Popen([sys.executable, str(TOOL), "slot", "build", "--owner", f"o{i}", "--", sys.executable, "-c", body],
                                 cwd=self.repo, env=self.env, stderr=subprocess.DEVNULL) for i in range(3)]
        self.assertEqual([r.wait() for r in runs], [0] * 3)
        self.assertEqual(log.read_text(), "<><><>")
        p = subprocess.run([sys.executable, str(TOOL), "slot", "build", "--owner", "o", "--", sys.executable, "-c", "raise SystemExit(7)"],
                           cwd=self.repo, env=self.env)
        self.assertEqual(p.returncode, 7)


class SharedDownloads(unittest.TestCase):
    def test_parallel_fetch_of_one_package(self):
        """Two copies configured at once used to share one .part file and one of them failed."""
        import hashlib
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            blob = tmp / "big.bin"
            blob.write_bytes(os.urandom(8_000_000))
            sha = hashlib.sha256(blob.read_bytes()).hexdigest()
            code = (f"import sys;sys.path.insert(0,{str(TOOL.parents[1] / 'pkg')!r});import aiverse_pkg as p;"
                    f"from pathlib import Path;p.download({str(blob)!r},Path({str(tmp / 'cache/x.zip')!r}),{sha!r},None,print)")
            runs = [subprocess.Popen([sys.executable, "-c", code], stderr=subprocess.PIPE, text=True) for _ in range(8)]
            errors = [r.communicate()[1] for r in runs]
            self.assertEqual([r.returncode for r in runs], [0] * 8, errors)
            self.assertEqual([f.name for f in (tmp / "cache").iterdir()], ["x.zip"])

    def test_denied_replace_as_on_windows(self):
        """Windows denies the replace while another process holds the file; its package must be accepted."""
        import hashlib
        from unittest import mock
        sys.path.insert(0, str(TOOL.parents[1] / "pkg"))
        import aiverse_pkg as pkg
        sha = hashlib.sha256(b"zip").hexdigest()
        for there, denied in ((True, [PermissionError()]), (False, [PermissionError(), PermissionError(), None])):
            with self.subTest(there=there), tempfile.TemporaryDirectory() as tmp:
                part, dest = Path(tmp) / "x.1.part", Path(tmp) / "x.zip"
                part.write_bytes(b"zip")
                if there:
                    dest.write_bytes(b"zip")
                with mock.patch.object(pkg.os, "replace", side_effect=denied) as replace, mock.patch.object(pkg.time, "sleep"):
                    pkg.install_download(part, dest, sha)
                self.assertEqual(replace.call_count, len(denied))
                self.assertEqual(part.exists(), not there)


if __name__ == "__main__":
    unittest.main()
