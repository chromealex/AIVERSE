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

PLANET = Path("examples/native/world_processes/planet-demo")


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
        self.args = SimpleNamespace(headless_kit=[kit.kit], headless_planet=False, headless_bw=False,
                                    bin=kit.root / "build", mac_arch="universal",
                                    platform="macos" if sys.platform == "darwin" else "linux")
        (kit.repo / "CMakeLists.txt").write_text("project(NEMI VERSION 1.2.3 LANGUAGES C)")
        self.archive()

    def archive(self):
        self.tar = io.BytesIO()
        with tarfile.open(fileobj=self.tar, mode="w") as archive:
            for path in sorted(self.source.iterdir()):
                archive.add(path, arcname=path.name)

    def planet_sources(self):
        for path in (fixture.REPO / "apps/headless/fledge").glob("*.cmake"):
            shutil.copyfile(path, self.source / "apps/headless/fledge" / path.name)
        native = PLANET / "native"
        shutil.copytree(fixture.REPO / native, self.source / native)
        self.archive()
        return self.source / native

    def package(self):
        self.tar.seek(0)
        dest = self.work / "source.zip"
        with patch.object(package_engine, "ROOT", str(self.source)), tarfile.open(fileobj=self.tar) as src:
            with zipfile.ZipFile(dest, "w") as out:
                package_engine.add_sources(out, src, self.args, "1.2.3")
        return dest

    @unittest.skipUnless(shutil.which("cmake"), "desktop CMake")
    def test_sdk_producer_and_extracted_runner(self):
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
        bw = fixture.bw_sources(self.source)
        native = self.planet_sources()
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
        args.headless_planet = True
        pair = produce()
        self.assertEqual(len(pair), count * 2)
        for generic in self.args.headless_kit:
            variant = generic.with_name(generic.name + "-planet")
            self.assertIn(generic, pair)
            self.assertIn(variant, pair)
            self.assertEqual(json.loads((variant / "manifest.json").read_bytes())["project"],
                             {"project_native.fdg": hashlib.sha256((native / "project_native.fdg").read_bytes()).hexdigest()})
        args.headless_planet = False
        args.headless_bw = True
        pair = produce()
        self.assertEqual(len(pair), count * 2)
        expected = {p.name: hashlib.sha256(p.read_bytes()).hexdigest() for p in bw.glob("project_*.fdg")}
        expected.update({"fledge/" + p.name: hashlib.sha256(p.read_bytes()).hexdigest()
                         for p in (bw.parent / "fledge").glob("*.fdg")})
        for generic in self.args.headless_kit:
            variant = generic.with_name(generic.name + "-bw")
            self.assertIn(generic, pair)
            self.assertIn(variant, pair)
            self.assertEqual(json.loads((variant / "manifest.json").read_bytes())["project"], expected)
        args.headless_bw = False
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

    def test_planet_producer_scope(self):
        self._producer_scope("planet")

    def test_bw_producer_scope(self):
        self._producer_scope("bw")

    def _producer_scope(self, variant):
        # Parse the release CLI, stopping before SDK binary discovery.
        parser = package_engine.argparse.ArgumentParser
        parse = parser.parse_args

        def capture(cli):
            raise StopIteration(parse(cli, ["--platform", self.args.platform, "--bin",
                                            str(self.args.bin), "--headless-" + variant]))

        with patch.object(parser, "parse_args", capture), self.assertRaises(StopIteration) as parsed:
            package_engine.main()
        args = parsed.exception.value
        self.assertTrue(getattr(args, "headless_" + variant))
        slices = "arm64;x86_64" if sys.platform == "darwin" else "x86_64"
        config = {"CMAKE_HOME_DIRECTORY": str(self.source), "CMAKE_CACHEFILE_DIR": str(args.bin),
                  "NEMI_NUMERIC_MODE": "float", "NEMI_HEADLESS_DISTRIBUTION_ARCHES": slices}
        with patch.object(package_headless.subprocess, "run") as build:
            kits = package_headless.produce(args, self.source, lambda _: config)
            self.assertEqual(build.call_args.args[0][-2:],
                             ["nemi_headless_distribution", f"nemi_{variant}_distribution"])
            self.assertEqual([p.name for p in kits], [f"{sys.platform}-{cpu}-float{suffix}"
                             for cpu in slices.split(";") for suffix in ("", "-" + variant)])
            with self.assertRaises(SystemExit):
                package_headless.produce(args, self.source, lambda _: {})
            args.headless_kit = [self.kit]
            with self.assertRaises(SystemExit):
                package_headless.produce(args, self.source, lambda _: config)
            self.assertEqual(build.call_count, 1)

    @unittest.skipUnless(shutil.which("cmake"), "desktop CMake")
    def test_bw_pair(self):
        native = fixture.bw_sources(self.source)
        self.archive()
        self.fixture.kit = bw = self.work / "bound"
        self.fixture.call("create", flags=["--native-dir", native])
        self.args.headless_kit = [bw]
        with self.assertRaises(SystemExit):
            self.package()
        self.fixture.kit = wrong_cpu = self.work / "other-cpu"
        self.fixture.call("create", arch="arm64")
        self.args.headless_kit = [bw, wrong_cpu]
        with self.assertRaises(SystemExit):
            self.package()
        self.args.headless_kit = [bw, self.kit]
        inputs = (native / "project_ai.fdg", native / "project_native.fdg",
                  native.parent / "fledge/bishop.fdg", native / "bw-ai/BwAI.cpp")
        with zipfile.ZipFile(self.package()) as z:
            self.assertEqual(len(set(z.namelist())), len(z.namelist()))
            for path in inputs:
                self.assertEqual(z.read("Nemi/" + path.relative_to(self.source).as_posix()), path.read_bytes())
            z.extractall(self.work)
        root = self.work / "Nemi"
        generic = root / package_headless.DEST / f"{sys.platform}-x86_64-float"
        bound = generic.with_name(generic.name + "-bw")
        self.assertTrue((generic / "program.c").is_file())
        pin = bound.with_suffix(".sha256").read_text().strip()
        self.assertEqual(pin, hashlib.sha256((bound / "manifest.json").read_bytes()).hexdigest())
        self.assertNotEqual(pin, generic.with_suffix(".sha256").read_text().strip())
        subprocess.run([sys.executable, "-B", root / "tools/fledge/headless_kit.py",
                        "verify", bound, "--arch", "x86_64", "--mode", "float",
                        "--native-dir", root / "games/bunker-wars/native", "--manifest-sha256", pin], check=True)

        for path in inputs:
            with self.subTest(source=path.name):
                original = path.read_bytes()
                path.write_bytes(original + b" ")
                with self.assertRaises(SystemExit):
                    self.package()
                self.archive()
                # Both trees now agree but the pinned kit still describes the original.
                with self.assertRaises(SystemExit):
                    self.package()
                path.write_bytes(original)
                with self.assertRaises(SystemExit):
                    self.package()
                self.archive()

    @unittest.skipUnless(shutil.which("cmake"), "desktop CMake")
    def test_planet_pair(self):
        native = self.planet_sources()
        installer = native / "project_native.fdg"
        original = installer.read_bytes()
        planet = self.work / "bound"
        self.fixture.kit = planet
        self.fixture.call("create", flags=["--native-dir", native])
        self.args.headless_kit = [planet]
        with self.assertRaises(SystemExit):
            self.package()
        wrong_cpu = self.work / "other-cpu"
        self.fixture.kit = wrong_cpu
        self.fixture.call("create", arch="arm64")
        self.args.headless_kit = [planet, wrong_cpu]
        with self.assertRaises(SystemExit):
            self.package()
        self.args.headless_kit = [planet, self.kit]
        with zipfile.ZipFile(self.package()) as z:
            self.assertEqual(z.read(f"Nemi/{PLANET}/native/project_native.fdg"), original)
            self.assertEqual(len(set(z.namelist())), len(z.namelist()))
            z.extractall(self.work)
        root = self.work / "Nemi"
        generic = root / package_headless.DEST / f"{sys.platform}-x86_64-float"
        bound = generic.with_name(generic.name + "-planet")
        self.assertTrue((generic / "program.c").is_file())
        pin = bound.with_suffix(".sha256").read_text().strip()
        self.assertEqual(pin, hashlib.sha256((bound / "manifest.json").read_bytes()).hexdigest())
        self.assertNotEqual(pin, generic.with_suffix(".sha256").read_text().strip())
        subprocess.run([sys.executable, "-B", root / "tools/fledge/headless_kit.py",
                        "verify", bound, "--arch", "x86_64", "--mode", "float",
                        "--native-dir", root / PLANET / "native", "--manifest-sha256", pin], check=True)

        # Verify the worktree and archive independently, then prove a freshly
        # generated and internally valid kit cannot replace the stock installer.
        installer.write_bytes(original + b"// changed\n")
        with self.assertRaises(SystemExit):
            self.package()
        self.archive()
        installer.write_bytes(original)
        with self.assertRaises(SystemExit):
            self.package()
        installer.write_bytes((native / "project_physics.fdg").read_bytes())
        self.archive()
        self.fixture.kit = self.work / "physics"
        self.fixture.call("create", flags=["--native-dir", native])
        self.args.headless_kit = [self.kit, self.fixture.kit]
        with self.assertRaises(SystemExit):
            self.package()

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
