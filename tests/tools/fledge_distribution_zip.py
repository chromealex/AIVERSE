"""Exercise the release ZIP writer and verify the unpacked kit with no compiler."""
import hashlib
import io
import json
from pathlib import Path
import subprocess
import sys
import tarfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch
import zipfile

import fledge_headless_kit as fixture

sys.path.insert(0, str(fixture.REPO / "tools/release"))
import package_engine
import package_headless


@unittest.skipUnless(sys.platform in ("darwin", "linux"), "executable compiler fixture")
class Distribution(unittest.TestCase):
    def setUp(self):
        kit = fixture.Kit()
        self.addCleanup(kit.doCleanups)
        kit.setUp()
        self.fixture = kit
        self.source = kit.repo
        self.kit = kit.kit
        self.work = kit.root
        self.args = SimpleNamespace(headless_kit=[kit.kit], bin=kit.root / "build", mac_arch="universal",
                                    platform="macos" if sys.platform == "darwin" else "linux")
        (kit.repo / "CMakeLists.txt").write_text("project(NEMI VERSION 1.2.3 LANGUAGES C)")
        self.tar = io.BytesIO()
        with tarfile.open(fileobj=self.tar, mode="w") as archive:
            for path in sorted(kit.repo.iterdir()):
                archive.add(path, arcname=path.name)

    def package(self):
        self.tar.seek(0)
        dest = self.work / "source.zip"
        with patch.object(package_engine, "ROOT", str(self.source)), tarfile.open(fileobj=self.tar) as src:
            with zipfile.ZipFile(dest, "w") as out:
                package_engine.add_sources(out, src, self.args, "1.2.3")
        return dest

    def test_round_trip(self):
        root = self.work / "Nemi"
        kit = root / package_headless.DEST / f"{sys.platform}-x86_64-float"
        with zipfile.ZipFile(self.package()) as z:
            self.assertEqual(len(set(z.namelist())), len(z.namelist()))
            z.extractall(self.work)
        pin = kit.with_suffix(".sha256").read_text().strip()
        self.assertEqual(pin, hashlib.sha256((kit / "manifest.json").read_bytes()).hexdigest())
        self.assertTrue((kit / "THIRD-PARTY-NOTICES").is_file())
        self.assertEqual((root / "engine/fledge/alias.fdg").read_bytes(), b"shared.fdg")
        subprocess.run([sys.executable, "-B", root / "tools/fledge/headless_kit.py", "verify", kit,
                        "--arch", "x86_64", "--mode", "float", "--manifest-sha256", pin], check=True)

    def test_community_pair(self):
        community = self.work / "community"
        self.fixture.kit = community
        self.fixture.call("create", flags=["--app", "community"])
        self.args.headless_kit = [community]
        with self.assertRaises(SystemExit):
            self.package()
        self.args.headless_kit.append(self.kit)
        with zipfile.ZipFile(self.package()) as z:
            self.assertEqual(len(set(z.namelist())), len(z.namelist()))
            z.extractall(self.work)
        root = self.work / "Nemi"
        pins = set()
        for app, suffix in (("community", "-community"), ("headless", "")):
            kit = root / package_headless.DEST / f"{sys.platform}-x86_64-float{suffix}"
            pin = kit.with_suffix(".sha256").read_text().strip()
            pins.add(pin)
            subprocess.run([sys.executable, "-B", root / "tools/fledge/headless_kit.py",
                            "verify", kit, "--arch", "x86_64", "--mode", "float",
                            "--app", app, "--manifest-sha256", pin], check=True)
        self.assertEqual(len(pins), 2)
        self.args.headless_kit.append(community)
        with self.assertRaises(SystemExit):
            self.package()
        self.args.headless_kit.pop()
        (community / "program.c").write_text("changed")
        with self.assertRaises(SystemExit):
            self.package()

    def test_ordinary_package_preserves_links(self):
        self.args.headless_kit = []
        with zipfile.ZipFile(self.package()) as z:
            self.assertEqual(z.read("Nemi/engine/fledge/alias.fdg"), b"shared.fdg")
            self.assertFalse(any(package_headless.DEST in n for n in z.namelist()))

    def test_duplicate_and_wrong_platform(self):
        self.args.headless_kit.append(self.kit)
        with self.assertRaises(SystemExit):
            self.package()
        self.args.headless_kit.pop()
        self.args.platform = "windows"
        with self.assertRaises(SystemExit):
            self.package()

    def test_changed_payload(self):
        (self.kit / "program.c").write_text("changed")
        with self.assertRaises(SystemExit):
            self.package()

    def test_local_path_even_with_new_digest(self):
        data = str(self.work).encode()
        (self.kit / "program.c").write_bytes(data)
        path = self.kit / "manifest.json"
        m = json.loads(path.read_text())
        m["files"]["program.c"] = hashlib.sha256(data).hexdigest()
        path.write_text(json.dumps(m))
        with self.assertRaises(SystemExit) as failure:
            self.package()
        self.assertNotIn(str(self.work), str(failure.exception))


if __name__ == "__main__":
    unittest.main()
