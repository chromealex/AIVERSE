"""Exercise the release ZIP writer and verify the unpacked kit with no compiler."""
import hashlib
import io
import json
import os
import shutil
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

    @unittest.skipUnless(shutil.which("cmake"), "desktop CMake")
    def test_sdk_producer_and_extracted_runner(self):
        for path in (fixture.REPO / "apps/headless/fledge").glob("*.cmake"):
            shutil.copyfile(path, self.source / "apps/headless/fledge" / path.name)
        (self.source / "CMakeLists.txt").write_text("""
cmake_minimum_required(VERSION 3.22)
project(NEMI VERSION 1.2.3 LANGUAGES C)
unset(NEMI_HEADLESS_DISTRIBUTION_ARCHES CACHE)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(NEMI_DESKTOP ON)
set(NEMI_TEMPLATES_DIR templates)
set(NEMI_CONTENT_DIR templates/skirmish)
set(_native_dir templates/skirmish/native)
set(NEMI_NUMERIC_MODE float CACHE STRING "mode")
set(NEMI_FLEDGE_COMMUNITY_HOST OFF)
if(APPLE)
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
else()
    set(CMAKE_SYSTEM_PROCESSOR x86_64)
endif()
include(apps/headless/fledge/Default.cmake)
nemi_select_headless(selected)
if(selected)
    include(apps/headless/fledge/Program.cmake)
elseif(NOT EXPECT_NATIVE)
    message(FATAL_ERROR "expected standalone runner")
endif()
""")
        self.tar = io.BytesIO()
        with tarfile.open(fileobj=self.tar, mode="w") as archive:
            for path in sorted(self.source.iterdir()):
                archive.add(path, arcname=path.name)
        build = self.args.bin
        env = os.environ.copy()
        for key in ("FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE"):
            env.pop(key, None)
        configure = ["cmake", "-S", self.source, "-B", build,
                     f"-DNEMI_FLEDGE_SOURCE:PATH={self.fixture.checkout}"]
        subprocess.run(configure, env=env, check=True, capture_output=True)
        args = SimpleNamespace(**vars(self.args))
        args.headless_kit, args.headless_producer = [], None
        args.no_headless_kits = args.headless_community = False

        def produce():
            # One CMake command builds both slices on a universal producer.
            with patch.dict(os.environ, TEST_KIT_ARCH="arm64;x86_64" if sys.platform == "darwin" else "x86_64"):
                return package_headless.produce(args, self.source, package_engine.cmake_cache)

        self.args.headless_kit = produce()
        count = 2 if sys.platform == "darwin" else 1
        self.assertEqual(len(self.args.headless_kit), count)
        args.headless_producer = build
        args.bin = self.work / "other"
        self.assertEqual(produce(), self.args.headless_kit)
        with zipfile.ZipFile(self.package()) as z:
            self.assertEqual(sum(name.endswith("/program.c") for name in z.namelist()), count)
            z.extractall(self.work)
        imported = self.work / "import"
        subprocess.run(["cmake", "-S", self.work / "Nemi", "-B", imported],
                       env=env, check=True, capture_output=True)
        subprocess.run(["cmake", "--build", imported, "--target", "nemi_headless"],
                       env=env, check=True, capture_output=True)
        subprocess.run([imported / "nemi_headless"], env=env, check=True)
        (self.args.headless_kit[-1] / "program.c").write_text("stale")
        with self.assertRaises(SystemExit):
            produce()
        args.no_headless_kits = True
        self.assertEqual(produce(), [])
        args.no_headless_kits = False
        subprocess.run([*configure, "-DNEMI_FLEDGE_HEADLESS=OFF", "-DEXPECT_NATIVE=ON"],
                       env=env, check=True, capture_output=True)
        with self.assertRaises(SystemExit):
            produce()
        args.bin, args.headless_producer = build, None
        self.assertEqual(produce(), [])

    def test_paired_producer_scope(self):
        args = SimpleNamespace(**vars(self.args))
        args.headless_kit, args.headless_producer = [], None
        args.no_headless_kits, args.headless_community = False, True
        config = {"CMAKE_HOME_DIRECTORY": str(self.source), "CMAKE_CACHEFILE_DIR": str(args.bin),
                  "NEMI_NUMERIC_MODE": "deterministic",
                  "NEMI_HEADLESS_DISTRIBUTION_ARCHES": "arm64;x86_64" if sys.platform == "darwin" else "arm64"}

        def produce(**changes):
            return package_headless.produce(args, self.source, lambda _: dict(config, **changes))

        with patch.object(package_headless.subprocess, "run") as build:
            kits = produce()
            self.assertEqual(build.call_args.args[0][-2:],
                             ["nemi_headless_distribution", "nemi_community_distribution"])
            self.assertEqual([p.name for p in kits],
                             [f"{sys.platform}-{arch}-deterministic{suffix}"
                              for arch in config["NEMI_HEADLESS_DISTRIBUTION_ARCHES"].split(";")
                              for suffix in ("", "-community")])
            for bad in ({"CMAKE_HOME_DIRECTORY": str(self.work)}, {"CMAKE_CACHEFILE_DIR": str(self.work)},
                        {"NEMI_NUMERIC_MODE": "other"}, {"NEMI_HEADLESS_DISTRIBUTION_ARCHES": "arm64;arm64"}):
                with self.assertRaises(SystemExit):
                    produce(**bad)
            if sys.platform == "darwin":
                with self.assertRaises(SystemExit):
                    produce(NEMI_HEADLESS_DISTRIBUTION_ARCHES="arm64")
            self.assertEqual(build.call_count, 1)
            args.headless_community = False
            args.headless_kit = [self.kit]
            self.assertEqual(produce(), [self.kit])
            self.assertEqual(build.call_count, 1)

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
