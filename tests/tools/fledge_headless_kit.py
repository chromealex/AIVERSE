"""Use the real headless builder with a tiny local compiler double."""
import hashlib
import json
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys
import tempfile
import unittest

REPO = Path(__file__).resolve().parents[2]
INCOME_LUA = REPO / "tests/livepatch/twins/income.twin.lua"


def bw_sources(repo):
    owner = Path("games/bunker-wars")
    native = repo / owner / "native"
    shutil.copytree(REPO / owner / "native", native)
    shared = native.parent / "fledge"
    shared.mkdir()
    for path in (REPO / owner / "fledge").glob("*.fdg"):
        if path.name != "real.fdg" and not path.name.endswith("_fdg.fdg"):
            shutil.copyfile(path, shared / path.name)
    return native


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
            write(self.engine / name, "/* GPU */" if name.endswith(".c") else name)
        (self.engine / "alias.fdg").symlink_to("shared.fdg")
        for name in ("LICENSE", "THIRD-PARTY-NOTICES", "std/lib/jpeg.c", "std/lib/png.c",
                     "std/lib/stb.c", "std/lib/deflate.c", "vendor/libdeflate/libdeflate.h",
                     "vendor/libdeflate/COPYING", "vendor/libdeflate/lib/utils.c",
                     "vendor/stb/LICENSE.txt", "vendor/stb/stb_image.h", "vendor/stb/stb_image_write.h"):
            write(self.checkout / name, "/* codec */" if name.endswith(".c") else name)
        write(self.compiler, """#!/usr/bin/env python3
from pathlib import Path
import os, sys
if sys.argv[1:] == ["--version"]:
    print("test pin")
elif sys.argv[1:] == ["fetch", "--locked"]:
    Path("locked").touch()
elif sys.argv[1] == "run":
    assert sys.argv[2:-2] == ["--interpret", "--feature", "float"]
    assert Path(sys.argv[-1]).is_file()
    if sys.argv[-2] == "tools/income_catalog.fdg":
        import hashlib
        assert Path(sys.argv[-1]).name == "income.twin.lua"
        print(hashlib.sha256(Path(sys.argv[-1]).read_bytes()).hexdigest())
    else:
        assert sys.argv[-2] == "tools/wizard_catalog.fdg"
        print("ok")
else:
    label = ""
    if "interpreter" in sys.argv:
        assert sys.argv[3:5] == ["--feature", "interpreter"]
        del sys.argv[3:5]
        library = "libnemi_script.dylib" if sys.platform == "darwin" else "libnemi_script.so"
        assert Path(library).read_bytes() == b"local script host"
        assert Path(os.environ["LIBRARY_PATH"].split(os.pathsep)[0]).resolve() == Path.cwd()
        label = " interpreter"
    if os.getenv("TEST_KIT_MODE", "float") == "float":
        assert sys.argv[3:5] == ["--feature", "float"]
        del sys.argv[3:5]
    assert sys.argv[1:4] == ["build", "--release", "--target-arch"]
    if os.getenv("TEST_KIT_TARGET") == "win32":
        assert sys.argv[5:7] == ["--target-os", "windows"]
        del sys.argv[5:7]
    assert sys.argv[4] in os.getenv("TEST_KIT_ARCH","x86_64").split(";") and sys.argv[5] == "main.fdg"
    assert Path("locked").exists() and Path("main.fdg").read_text() == "test entry"
    assert "nemi-1.2.3|test_pin|" in Path("standalone_build.fdg").read_text()
    if Path("game/income_typed.fdg").exists():
        assert Path("project_native.fdg").read_text() == "static Income"
    if Path("project_ai.fdg").read_text() == "policy":
        assert Path("project_native.fdg").read_text() == "install"
        assert Path("decision.fdg").read_text() == "plan"
    Path(os.environ["FLEDGE_EMIT_C"]).write_text("/* "+sys.argv[4]+label+" */ int main(void){return 0;}")
""")
        self.compiler.chmod(0o755)
        self.call("create")

    def call(self, cmd="verify", arch="x86_64", mode="float", success=True, flags=()):
        env = dict(os.environ, FLEDGE_HOME=str(self.root / "empty"))
        env["FLEDGE"] = str(self.compiler if cmd == "create" else self.root / "missing")
        env["TEST_KIT_ARCH"] = arch
        env["TEST_KIT_MODE"] = mode
        env["TEST_KIT_TARGET"] = "win32" if "--target-platform" in flags else ""
        result = subprocess.run([sys.executable, "-B", self.repo / "tools/fledge/headless_kit.py",
                                 cmd, self.kit, "--arch", arch, "--mode", mode, *flags],
                                capture_output=True, text=True, env=env, timeout=90)
        output = result.stdout + result.stderr
        self.assertNotIn(str(self.root), output)
        self.assertNotIn("Traceback", output)
        self.assertEqual(result.returncode == 0, success, output)

    def test_win32(self):
        windows = ("--target-platform", "win32")
        codecs = {"std/lib/pngsmall.c": b"/* small PNG */", "std/lib/deflate_compress.c": b"/* deflate encoder */"}
        for name, content in codecs.items():
            (self.checkout / name).write_bytes(content)

        # Compare like-for-like output. Having the extra codecs in the
        # checkout must not change the default host kit's inventory.
        self.kit = host = self.root / "host"
        self.call("create", mode="deterministic")
        self.call(mode="deterministic")
        self.call(mode="deterministic", flags=windows, success=False)
        local = json.loads((host / "manifest.json").read_bytes())
        self.assertEqual(local["platform"], sys.platform)
        for name in codecs:
            self.assertNotIn(name, local["files"])
            self.assertFalse((host / name).exists())
        self.kit = target = self.root / "win32"
        self.call("create", mode="deterministic", flags=windows)
        manifest = target / "manifest.json"
        raw = manifest.read_bytes()
        info = json.loads(raw)
        self.assertEqual((info["platform"], info["arch"], info["mode"]), ("win32", "x86_64", "deterministic"))
        self.assertEqual(info["files"], local["files"] | {
            name: hashlib.sha256(content).hexdigest() for name, content in codecs.items()})

        native = self.root / "game/native"
        native.mkdir(parents=True)
        (native / "project_native.fdg").write_text("install")
        library = self.root / ("libnemi_script.dylib" if sys.platform == "darwin" else "libnemi_script.so")
        library.write_bytes(b"local script host")
        for label, arch, mode, flags in (
                ("cpu", "arm64", "deterministic", ()),
                ("float", "x86_64", "float", ()),
                ("community", "x86_64", "deterministic", ("--app", "community")),
                ("catalog", "x86_64", "deterministic", ("--catalog-project", native.parent)),
                ("project", "x86_64", "deterministic", ("--native-dir", native)),
                ("pulse", "x86_64", "deterministic", ("--pulse-v2",)),
                ("rules", "x86_64", "deterministic", ("--rules", native / "project_native.fdg",
                                                        "--rules-project", native.parent)),
                ("interpreter", "x86_64", "deterministic", ("--interpreter", library))):
            with self.subTest(binding=label):
                self.kit = self.root / ("reject-" + label)
                self.call("create", arch=arch, mode=mode, flags=windows + flags, success=False)
                self.assertFalse((self.kit / "manifest.json").exists())
                self.kit = target
                if label == "interpreter":
                    flags = ("--interpreter-runtime", self.checkout)
                self.call(arch=arch, mode=mode, flags=windows + flags, success=False)

        for name in codecs:
            with self.subTest(missing_source=name):
                source = self.checkout / name
                saved = source.rename(self.root / source.name)
                self.kit = self.root / ("missing-" + source.name)
                self.call("create", mode="deterministic", flags=windows, success=False)
                self.assertFalse((self.kit / "manifest.json").exists())
                saved.rename(source)

        self.checkout.rename(self.root / "offline")
        self.kit = target
        self.call(mode="deterministic", flags=windows)
        self.call(mode="deterministic", success=False)
        manifest.write_text(json.dumps(dict(info, platform=sys.platform)))
        self.call(mode="deterministic", flags=windows, success=False)
        manifest.write_bytes(raw)
        for name, content in codecs.items():
            with self.subTest(payload=name):
                path = target / name
                self.assertEqual(path.read_bytes(), content)
                path.write_bytes(content[:-1] + b"!")
                self.call(mode="deterministic", flags=windows, success=False)
                path.write_bytes(content)
                saved = path.rename(self.root / path.name)
                self.call(mode="deterministic", flags=windows, success=False)
                # Removing the matching hash must not make a required file optional.
                incomplete = json.loads(raw)
                del incomplete["files"][name]
                manifest.write_text(json.dumps(incomplete))
                self.call(mode="deterministic", flags=windows, success=False)
                manifest.write_bytes(raw)
                saved.rename(path)
                self.call(mode="deterministic", flags=windows)
                # A non-Windows consumer should still reject the extra file
                # even if its digest is explicitly listed in the manifest.
                self.kit = host
                (host / name).write_bytes(content)
                extra = dict(local, files=local["files"] | {name: info["files"][name]})
                (host / "manifest.json").write_text(json.dumps(extra))
                self.call(mode="deterministic", success=False)
                (host / name).rename(self.root / ("extra-" + path.name))
                (host / "manifest.json").write_text(json.dumps(local))
                self.call(mode="deterministic")
                self.kit = target

    @unittest.skipUnless(sys.platform == "darwin" and shutil.which("cmake"), "macOS CMake")
    def test_universal_catalog(self):
        self._universal_catalog(False)

    @unittest.skipUnless(sys.platform == "darwin" and shutil.which("cmake"), "macOS CMake")
    def test_universal_income(self):
        self._universal_catalog(True)

    @unittest.skipUnless(sys.platform == "darwin" and shutil.which("cmake"), "macOS CMake")
    def test_universal_typed_income(self):
        self._universal_catalog(True, typed=True)

    @unittest.skipUnless(sys.platform == "darwin" and shutil.which("cmake"), "macOS CMake")
    def test_universal_typed_income_missing_twin(self):
        self._universal_catalog(True, typed=True, missing=True)

    @unittest.skipUnless(sys.platform == "darwin" and shutil.which("cmake"), "macOS CMake")
    def test_universal_bw_registration(self):
        self._universal_catalog(False, bw=True)

    def _universal_catalog(self, income, typed=False, missing=False, bw=False):
        app = self.repo / "apps/headless/fledge"
        for script in (REPO / "apps/headless/fledge").glob("*.cmake"):
            shutil.copyfile(script, app / script.name)
        shutil.copyfile(REPO / "tools/fledge/headless_lab.py", self.repo / "tools/fledge/headless_lab.py")
        (self.engine / "game/headless_rules.fdg").write_text("// no built-in registration")
        (self.engine / "tools").mkdir()
        (self.engine / "tools/wizard_catalog.fdg").write_text("// catalog checker")
        # Only the producer has the compiler. Keep real project, inventory,
        # manifest and payload verification for both target architectures.
        game = self.root / "external project"
        game.mkdir()
        (game / "game.json").write_text('{"rules":"rules.json","maps":[{"file":"map.json"}]}')
        (game / "map.json").write_text('{"size":[8,8]}')
        if bw:
            owner = self.repo / "games/bunker-wars"
            shutil.copytree(REPO / "games/bunker-wars/native", owner / "native")
            (owner / "fledge").mkdir()
            decision = owner / "fledge/bishop.fdg"
            shutil.copyfile(REPO / "games/bunker-wars/fledge/bishop.fdg", decision)
            (game / "native").mkdir()
            script = game / "native/CMakeLists.txt"
            script.write_text('add_subdirectory("${NEMI_NATIVE_ENGINE_ROOT}/games/bunker-wars/native/bw-ai" bw-ai)')
            (game / "rules.json").write_text('{"ai":{"controller":"bw"}}')
        elif income:
            (self.engine / "tools/income_catalog.fdg").write_text("// income checker")
            # Reconstruct the legacy catalog without the stock Fledge source.
            native = game / "native"
            native.mkdir()
            for name in ("CMakeLists.txt", "Income.cpp"):
                shutil.copyfile(REPO / "examples/native/income" / name, native / name)
            (game / "rules.json").write_text('{"nativeModules":[{"id":"income"}]}')
            script = native / INCOME_LUA.name
            if typed:
                installer = self.engine / "game/income_typed.fdg"
                installer.write_text("static Income")
                declaration = game / "native/CMakeLists.txt"
                declaration.write_text(declaration.read_text().replace("createIncomeModule", "createTypedIncomeModule"))
                if not missing:
                    shutil.copyfile(INCOME_LUA, script)
                script = declaration
            else:
                script.write_text("function tick(s) s.v.amount=1 end")
        else:
            (game / "scripts").mkdir()
            (game / "rules.json").write_text('{"scripts":["scripts/hooks.lua"]}')
            script = game / "scripts/hooks.lua"
            script.write_text("function on_start() state.count=1 end")
        kits = []
        for arch in ("arm64", "x86_64"):
            self.kit = app / "distribution" / f"darwin-{arch}-float"
            self.call("create", arch=arch, flags=("--catalog-project", game))
            kits.append(self.kit)
        self.checkout.rename(self.root / "offline compiler")
        env = os.environ.copy()
        for key in ("FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE", "NEMI_FLEDGE_HEADLESS_KIT"):
            env.pop(key, None)
        fixture = self.repo / "fixture"
        fixture.mkdir()
        (fixture / "CMakeLists.txt").write_text("""
cmake_minimum_required(VERSION 3.22)
project(CatalogSelection LANGUAGES C)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
get_filename_component(PROJECT_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(NEMI_DESKTOP ON)
set(NEMI_NUMERIC_MODE float)
set(CMAKE_OSX_ARCHITECTURES "x86_64;arm64")
set(_native_dir "${NEMI_CONTENT_DIR}/native")
include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Default.cmake")
nemi_headless_kit(pair)
if(EXPECT)
    list(LENGTH pair n)
    get_property(binding DIRECTORY PROPERTY NEMI_HEADLESS_CATALOG)
    if(NOT n EQUAL 2 OR NOT binding STREQUAL EXPECT)
        message(FATAL_ERROR "Missing verified project pair")
    endif()
    add_custom_target(nemi_headless_kit_check COMMAND ${_nemi_kit_verify} VERBATIM)
    add_custom_target(check_pair DEPENDS nemi_headless_kit_check)
elseif(pair OR _nemi_kit_verify)
    message(FATAL_ERROR "Ineligible project pair")
endif()
""")
        build = self.root / "catalog build"

        def configure(expected=""):
            proc = subprocess.run(["cmake", "-S", fixture, "-B", build,
                                   f"-DNEMI_CONTENT_DIR:PATH={game}", f"-DEXPECT={expected}"],
                                  env=env, capture_output=True, timeout=90)
            self.assertEqual(proc.returncode, 0, "unexpected project kit selection")

        def check(ok):
            proc = subprocess.run(["cmake", "--build", build, "--target", "check_pair"],
                                  env=env, capture_output=True, timeout=90)
            self.assertEqual(proc.returncode == 0, ok)

        def pin(kit, content):
            (kit / "manifest.json").write_bytes(content)
            kit.with_suffix(".sha256").write_text(hashlib.sha256(content).hexdigest())

        for kit in kits:
            pin(kit, (kit / "manifest.json").read_bytes())
        expected = json.loads((kits[0] / "manifest.json").read_bytes())["catalog"]
        self.assertRegex(expected, r"^[0-9a-f]{64}$")
        configure(expected)
        check(True)
        old = script.stat()
        original = script.read_bytes()
        if bw:
            script.write_bytes(original.replace(b" bw-ai)", b" other)"))
        elif typed:
            script.write_bytes(original.replace(b"createTypedIncomeModule", b"createIncomeModule"))
        else:
            script.write_bytes(original.replace(b"=1", b"=2"))
        os.utime(script, ns=(old.st_atime_ns, old.st_mtime_ns))
        check(False)
        configure()
        script.write_bytes(original)
        if bw:
            manifest = json.loads((kits[0] / "manifest.json").read_bytes())
            self.assertEqual(set(manifest["project"]), {"project_native.fdg", "project_ai.fdg", "fledge/bishop.fdg"})
            for path in (decision, owner / "native/project_ai.fdg", owner / "native/bw-ai/BwAI.cpp"):
                configure(expected)
                before = path.read_bytes()
                path.write_bytes(before + b" ")
                check(False)
                configure()
                path.write_bytes(before)
            rules = game / "rules.json"
            rules.write_text('{"nativeModules":[{"id":"income"}]}')
            configure()
            rules.write_text('{"nativeModules":[{"id":"bw_ai"}]}')
        if income:
            if typed:
                self.assertIn("project_native.fdg", json.loads((kits[0] / "manifest.json").read_bytes())["project"])
                twin = game / "native/income.twin.lua"
                if missing:
                    shutil.copyfile(INCOME_LUA, twin)
                else:
                    twin.unlink()
                configure()
                if missing:
                    twin.unlink()
                else:
                    shutil.copyfile(INCOME_LUA, twin)
            for path in (game / "rules.json", game / "native/Income.cpp",
                         installer if typed else self.engine / "tools/income_catalog.fdg"):
                configure(expected)
                before = path.read_bytes()
                path.write_bytes(before.replace(b"income", b"unknown") if path.name == "rules.json" else before + b" ")
                self.call(arch="x86_64", flags=("--catalog-project", game), success=False)
                configure()
                path.write_bytes(before)
        for kit in kits:
            original = (kit / "manifest.json").read_bytes()
            document = json.loads(original)
            document["catalog"] = "0" * 64
            pin(kit, json.dumps(document).encode())
            configure()
            del document["catalog"]
            pin(kit, json.dumps(document).encode())
            configure()
            pin(kit, original)
        configure(expected)
        check(True)

    @unittest.skipUnless(sys.platform == "darwin" and shutil.which("cmake"), "macOS CMake")
    def test_universal_distribution(self):
        app = self.repo / "apps/headless/fledge"
        for script in (REPO / "apps/headless/fledge").glob("*.cmake"):
            shutil.copyfile(script, app / script.name)
        arm = app / "distribution/darwin-arm64-float"
        intel = app / "distribution/darwin-x86_64-float"
        arm.parent.mkdir()
        self.kit.rename(intel)
        self.kit = arm
        self.call("create", arch="arm64")
        self.kit = self.root / "other runtime"
        (self.checkout / "std/lib/jpeg.c").write_text("different codec")
        self.call("create", arch="arm64")
        self.checkout.rename(self.root / "offline compiler")
        build = self.root / "universal build"
        env = os.environ.copy()
        for key in ("FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE", "NEMI_FLEDGE_HEADLESS_KIT"):
            env.pop(key, None)
        # Bind the architecture list after project() so the invalid-list cases
        # exercise kit policy without making the compiler target a bogus CPU.
        fixture = self.repo / "fixture"
        fixture.mkdir()
        (fixture / "CMakeLists.txt").write_text("""
cmake_minimum_required(VERSION 3.22)
project(UniversalSelection LANGUAGES C)
if(TEST_CLIENT_LOADER)
    add_library(nemi_native_hot INTERFACE)
endif()
find_package(Python3 REQUIRED COMPONENTS Interpreter)
get_filename_component(PROJECT_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(NEMI_DESKTOP ON)
set(NEMI_TEMPLATES_DIR templates)
set(NEMI_CONTENT_DIR templates/skirmish)
set(_native_dir "${PROJECT_SOURCE_DIR}/templates/skirmish/native")
if(NEMI_NATIVE_DIR)
    set(_native_dir "${NEMI_NATIVE_DIR}")
endif()
set(CMAKE_OSX_ARCHITECTURES "${ARCHES}")
set(app "${PROJECT_SOURCE_DIR}/apps/headless/fledge")
include("${app}/Default.cmake")
nemi_headless_kit(pair)
if(NOT CMAKE_OSX_ARCHITECTURES STREQUAL ARCHES)
    message(FATAL_ERROR "Architecture list leaked from selection")
endif()
if(EXPECT)
    if(NOT "${pair}" STREQUAL "${app}/distribution/darwin-arm64-float;${app}/distribution/darwin-x86_64-float")
        message(FATAL_ERROR "Expected two kits in canonical order")
    endif()
    set(_nemi_headless_kit "${pair}")
    include("${app}/Program.cmake")
elseif(pair OR _nemi_kit_verify)
    message(FATAL_ERROR "Ineligible distribution selected")
endif()
""")

        def configure(expected, *options):
            result = subprocess.run(["cmake", "-S", fixture, "-B", build, f"-DEXPECT={expected}", *options],
                                    env=env, text=True, capture_output=True, timeout=90)
            self.assertEqual(result.returncode, 0, f"universal selection should be {expected}")

        def check(error=None):
            result = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_kit_check"],
                                    env=env, text=True, capture_output=True, timeout=90)
            self.assertEqual(result.returncode == 0, error is None)
            if error:
                self.assertIn(error, result.stdout + result.stderr)

        def pin(kit):
            return hashlib.sha256((kit / "manifest.json").read_bytes()).hexdigest()

        def rewrite(path, payload):
            saved = path.stat()
            path.write_bytes(payload)
            os.utime(path, ns=(saved.st_atime_ns, saved.st_mtime_ns))

        intel.with_suffix(".sha256").write_text(pin(intel))
        configure(False, "-DARCHES=x86_64;arm64", "-DNEMI_NUMERIC_MODE=float")
        arm.with_suffix(".sha256").write_text(pin(intel))
        configure(False)
        # Each kit is valid on its own. A different codec would silently
        # substitute one implementation for both architectures.
        arm.rename(self.root / "matching runtime")
        self.kit.rename(arm)
        arm.with_suffix(".sha256").write_text(pin(arm))
        configure(False)
        arm.rename(self.kit)
        (self.root / "matching runtime").rename(arm)
        arm.with_suffix(".sha256").write_text(pin(arm))
        configure(True)
        check()
        subprocess.run(["cmake", "--build", build, "--target", "nemi_headless"],
                       env=env, check=True, capture_output=True, timeout=90)
        slices = subprocess.check_output(["lipo", "-archs", build / "nemi_headless"], text=True)
        self.assertEqual(sorted(slices.split()), ["arm64", "x86_64"])
        for name, file in (("libraries", "LibraryDemo.cpp"), ("strategy", "Strategy.cpp")):
            native = self.repo / "examples/native" / name
            shutil.copytree(REPO / "examples/native" / name, native)
            configure(True, f"-DNEMI_NATIVE_DIR:PATH={native}")
            check()
            source = native / file
            saved = source.read_bytes()
            rewrite(source, saved + b" ")
            check("Sample factory changed")
            configure(False)
            rewrite(source, saved)
            configure(True, "-DNEMI_NATIVE_DIR=")
        for kit in (arm, intel):
            for name, why in (("program.c", "kit file mismatch"), ("manifest.json", "distribution manifest mismatch"),
                              (None, "distribution pin")):
                path = kit / name if name else kit.with_suffix(".sha256")
                original = path.read_bytes()
                rewrite(path, original + b" " if name else b"0" * 64)
                check(why)
                configure(False)
                rewrite(path, original)
                configure(True)
        for key, blocked, allowed in (
                ("ARCHES", "arm64;arm64", "arm64;x86_64"), ("ARCHES", "arm64;arm64e", "x86_64;arm64"),
                ("NEMI_FLEDGE_HEADLESS_KIT", intel, ""), ("NEMI_FLEDGE_SOURCE", self.checkout, ""),
                ("NEMI_FLEDGE_RULES", "custom.fdg", ""), ("NEMI_NUMERIC_MODE", "deterministic", "float"),
                ("NEMI_NATIVE_HOT_RELOAD", "ON", "OFF"), ("NEMI_PROTECT_CONTENT", "ON", "OFF")):
            configure(False, f"-D{key}={blocked}")
            configure(True, f"-D{key}={allowed}")
        configure(True, "-DTEST_CLIENT_LOADER=ON", "-DNEMI_NATIVE_HOT_RELOAD=ON")
        check()
        configure(False, "-DNEMI_HEADLESS_ONLY=ON")
        configure(True, "-DNEMI_HEADLESS_ONLY=OFF")
        native = self.repo / "templates/skirmish/native"
        native.mkdir(parents=True)
        (native / "project_ai.fdg").write_text("policy")
        configure(False)

    @unittest.skipUnless(sys.platform in ("linux", "darwin") and shutil.which("cmake"), "desktop CMake")
    def test_distribution_target(self):
        fixture = "tests/tools/fledge_headless_targets"
        shutil.copytree(REPO / fixture, self.repo / fixture)
        app = Path("apps/headless/fledge")
        for script in (REPO / app).glob("*.cmake"):
            shutil.copyfile(script, self.repo / app / script.name)
        env = dict(os.environ, FLEDGE_HOME=str(self.root / "empty"), FLEDGE=str(self.root / "missing"))
        env.pop("NEMI_FLEDGE_SOURCE", None)
        build = self.root / "distribution build"
        hook = self.root / "processor.cmake"
        hook.write_text('set(CMAKE_SYSTEM_PROCESSOR "x86_64")\n')

        def configure(*extra):
            result = subprocess.run(["cmake", "-S", self.repo / fixture, "-B", build,
                                     "-DEXPECT=ON", "-DNEMI_FLEDGE_HEADLESS=ON", "-DNEMI_NUMERIC_MODE=float",
                                     f"-DCMAKE_PROJECT_HeadlessSelection_INCLUDE={hook}",
                                     "-DNEMI_FLEDGE_COMMUNITY_HOST=OFF",
                                     f"-DNEMI_FLEDGE_SOURCE:PATH={self.checkout}", *extra],
                                    capture_output=True, text=True, env=env, timeout=120)
            self.assertEqual(result.returncode, 0, "source kit fixture failed to configure")

        def run(expected, ok=False):
            result = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_distribution"],
                                    capture_output=True, text=True, env=env, timeout=120)
            self.assertEqual(result.returncode == 0, ok, expected)
            self.assertTrue(expected in result.stdout + result.stderr, expected)

        configure()
        parent = build / "headless-distribution"
        dest = parent / f"{sys.platform}-x86_64-float"
        self.assertFalse(parent.exists())
        run("Headless distribution: create", True)
        manifest = dest / "manifest.json"
        original = manifest.read_bytes()
        self.assertEqual(original, (self.kit / "manifest.json").read_bytes())
        self.assertFalse((build / "headless-fledge/float/x86_64/program.c").exists())
        run("Headless distribution: verify", True)
        native = self.root / "project/native"
        native.mkdir(parents=True)
        (native / "project_native.fdg").write_text("install")
        configure(f"-DNEMI_NATIVE_DIR:PATH={native}")
        run("without project bindings")
        configure("-DNEMI_NATIVE_DIR=", f"-DNEMI_CONTENT_DIR:PATH={native.parent}")
        run("without project bindings")
        game = self.root / "rules project"
        game.mkdir()
        for name in ("game.json", "rules.json"):
            (game / name).write_text("{}")
        module = game / "rules.fdg"
        module.write_text("test rules")
        configure(f"-DNEMI_CONTENT_DIR:PATH={game}", f"-DNEMI_FLEDGE_RULES:FILEPATH={module}")
        run("without project bindings")
        configure("-DNEMI_CONTENT_DIR:STRING=templates/skirmish", "-DNEMI_FLEDGE_RULES=",
                  "-DNEMI_FLEDGE_SOURCE:PATH=", f"-DNEMI_FLEDGE_HEADLESS_KIT={self.kit}")
        run("needs a source checkout")
        configure("-DNEMI_FLEDGE_HEADLESS_KIT=")
        (dest / "program.c").write_text("changed")
        run("Headless distribution: verify")
        self.assertEqual(manifest.read_bytes(), original)
        self.assertEqual((dest / "program.c").read_text(), "changed")
        dest.rename(parent / "old")
        dest.mkdir()
        (dest / "foreign").write_text("keep")
        run("Headless distribution: verify")
        self.assertEqual(list(dest.iterdir()), [dest / "foreign"])
        dest.rename(parent / "foreign")
        dest.symlink_to(self.kit, target_is_directory=True)
        run("Refusing a linked")
        parent.rename(build / "old distribution")
        parent.symlink_to(self.root / "missing directory", target_is_directory=True)
        run("Refusing a linked")
        self.assertFalse((self.root / "missing directory").exists())

    @unittest.skipUnless(sys.platform in ("linux", "darwin") and shutil.which("cmake"), "desktop CMake")
    def test_offline_distribution(self):
        self.distribution()

    @unittest.skipUnless(sys.platform in ("linux", "darwin") and shutil.which("cmake"), "desktop CMake")
    def test_income_kit(self):
        self.distribution("income")

    @unittest.skipUnless(sys.platform in ("linux", "darwin") and shutil.which("cmake"), "desktop CMake")
    def test_income_fledge_kit(self):
        self.distribution("income_fledge")

    @unittest.skipUnless(sys.platform in ("linux", "darwin") and shutil.which("cmake"), "desktop CMake")
    def test_sample_kit(self):
        self.distribution("samples")

    @unittest.skipUnless(sys.platform in ("linux", "darwin") and shutil.which("cmake"), "desktop CMake")
    def test_library_distribution(self):
        self.distribution("libraries")

    @unittest.skipUnless(sys.platform in ("linux", "darwin") and shutil.which("cmake"), "desktop CMake")
    def test_strategy_distribution(self):
        self.distribution("strategy")

    @unittest.skipUnless(sys.platform in ("linux", "darwin") and shutil.which("cmake"), "desktop CMake")
    def test_planet_distribution(self):
        self.distribution("planet")

    @unittest.skipUnless(sys.platform in ("linux", "darwin") and shutil.which("cmake"), "desktop CMake")
    def test_bw_distribution(self):
        self.distribution("bw")

    def distribution(self, factories=None):
        fixture = "tests/tools/fledge_headless_targets"
        shutil.copytree(REPO / fixture, self.repo / fixture)
        app = Path("apps/headless/fledge")
        for script in (REPO / app).glob("*.cmake"):
            shutil.copyfile(script, self.repo / app / script.name)
        kit = self.repo / app / "distribution" / f"{sys.platform}-x86_64-float"
        shutil.copytree(self.kit, kit)
        pin = kit.with_suffix(".sha256")
        manifest = kit / "manifest.json"
        original = manifest.read_bytes()
        digest = hashlib.sha256(original).hexdigest()
        if factories in ("planet", "bw"):
            if factories == "bw":
                native = bw_sources(self.repo)
            else:
                path = Path("examples/native/world_processes/planet-demo")
                native = self.repo / path / "native"
                shutil.copytree(REPO / path / "native", native)
            generic = self.kit
            bound = kit.with_name(kit.name + "-" + factories)
            bases = [bound]
            if sys.platform == "darwin":
                bases.append(bound.with_name(bound.name.replace("x86_64", "arm64")))
            for variant in bases:
                self.kit = variant
                self.call("create", arch=variant.name.split("-")[1], flags=["--native-dir", native])
                variant.with_suffix(".sha256").write_text(hashlib.sha256((variant / "manifest.json").read_bytes()).hexdigest())
            self.kit = generic
        if factories in ("libraries", "strategy"):
            native = self.repo / "examples/native" / factories
            shutil.copytree(REPO / "examples/native" / factories, native)
            pinned = ("LibraryDemo.cpp", "Workshop.h") if factories == "libraries" else (
                "Strategy.cpp", "AdmissionConsumer.cpp", "Definitions.h", "CMakeLists.txt")
            generic = self.kit
            self.kit = bound = self.root / ("bound-" + factories)
            self.call("create", flags=["--native-dir", native])
            self.kit = generic
        self.checkout.rename(self.root / "compiler unavailable")
        env = os.environ.copy()
        for key in ("FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE", "NEMI_FLEDGE_HEADLESS_KIT"):
            env.pop(key, None)
        build = self.root / "one cache"

        def configure(expected, *options):
            result = subprocess.run(["cmake", "-S", self.repo / fixture, "-B", build,
                                     f"-DEXPECT={expected}", *options],
                                    capture_output=True, text=True, env=env, timeout=60)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            return result.stdout + result.stderr

        if sys.platform == "darwin":
            processor = "CMAKE_OSX_ARCHITECTURES"
            flags = []
        else:
            processor = "TEST_PROCESSOR"
            hook = self.root / "cpu.cmake"
            hook.write_text('set(CMAKE_SYSTEM_PROCESSOR "${TEST_PROCESSOR}")\n')
            flags = [f"-DCMAKE_PROJECT_HeadlessSelection_INCLUDE={hook}"]
        configure("OFF", "-DNEMI_NUMERIC_MODE=float", f"-D{processor}=x86_64", *flags)
        if factories:
            pin.write_text(digest)

            def check(ok, expected="Income factory changed", target="nemi_headless_kit_check"):
                proc = subprocess.run(["cmake", "--build", build, "--target", target],
                                      capture_output=True, text=True, env=env, timeout=60)
                output = proc.stdout + proc.stderr
                self.assertEqual(proc.returncode == 0, ok, output)
                if not ok:
                    self.assertIn(expected, output)

            if factories == "bw":
                content = "-DNEMI_CONTENT_DIR:STRING=templates/shroomwars"
                factory = f"-DNEMI_NATIVE_DIR:PATH={native}"
                configure("ON", content, factory)
                check(True)
                configure("OFF", "-DNEMI_CONTENT_DIR:STRING=templates/skirmish")
                configure("OFF", content, f"-DNEMI_FLEDGE_HEADLESS_KIT={generic}")
                configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT={bound}")
                configure("ON", "-DNEMI_FLEDGE_HEADLESS_KIT=")
                copy = self.root / "other native"
                shutil.copytree(native, copy)
                configure("OFF", f"-DNEMI_NATIVE_DIR:PATH={copy}")
                configure("ON", factory)
                for variant in bases:
                    if variant != bound:
                        configure("ON", "-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64")
                    check(True)
                    for source in (native / "project_ai.fdg", native / "bw-ai/BwAI.cpp",
                                   native.parent / "fledge/bishop.fdg"):
                        saved, stamp = source.read_bytes(), source.stat()
                        source.write_bytes(saved + b" ")
                        os.utime(source, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
                        check(False, "stale or incompatible project" if source.name == "bishop.fdg"
                              else "Sample factory changed")
                        configure("OFF")
                        source.write_bytes(saved)
                        configure("ON")
                    # An ordinary kit for this exact CPU cannot fill a missing slice.
                    moved = variant.rename(self.root / ("saved-" + variant.name))
                    configure("OFF")
                    if variant == bound:
                        shutil.copytree(generic, variant)
                        sidecar = variant.with_suffix(".sha256")
                        saved = sidecar.read_bytes()
                        sidecar.write_text(digest)
                        configure("OFF")
                        variant.rename(self.root / "generic as bw")
                        sidecar.write_bytes(saved)
                    moved.rename(variant)
                    configure("ON")
                    check(True)
                return

            if factories == "planet":
                planet = bound
                configure("ON", f"-DNEMI_CONTENT_DIR:PATH={native.parent}", "-DTEST_PHYSICS_TARGET=ON")
                check(True)
                configure("OFF", f"-DNEMI_FLEDGE_HEADLESS_KIT={generic}")
                configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT={planet}")
                configure("ON", "-DNEMI_FLEDGE_HEADLESS_KIT=", f"-DNEMI_NATIVE_DIR:PATH={native}")
                for source in native.iterdir():
                    saved, stamp = source.read_bytes(), source.stat()
                    source.write_bytes(saved + b" ")
                    os.utime(source, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
                    check(False, "Sample factory changed")
                    configure("OFF")
                    source.write_bytes(saved)
                    configure("ON")
                # The ordinary kit with a valid pin must never supply the
                # gravity override. No inference from the shared module ID.
                moved = planet.rename(self.root / "ordinary planet")
                configure("OFF")
                shutil.copytree(generic, planet)
                planet_pin = planet.with_suffix(".sha256")
                saved = planet_pin.read_bytes()
                planet_pin.write_text(digest)
                configure("OFF")
                planet.rename(self.root / "wrong kit")
                moved.rename(planet)
                configure("OFF")
                planet_pin.write_bytes(saved)
                configure("ON")
                configure("OFF", "-DNEMI_NATIVE_HOT_RELOAD=ON")
                configure("ON", "-DNEMI_NATIVE_HOT_RELOAD=OFF")
                if sys.platform == "darwin":
                    configure("ON", "-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64")
                    check(True)
                    manifest = bases[1] / "manifest.json"
                    saved, stamp = manifest.read_bytes(), manifest.stat()
                    manifest.write_bytes(saved + b" ")
                    os.utime(manifest, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
                    check(False, "distribution manifest mismatch")
                    configure("OFF")
                    manifest.write_bytes(saved)
                    configure("ON")
                # Relocation preserves the planet installer, even in a universal build.
                copy = self.root / "Planet copy"
                shutil.copytree(REPO / path, copy)
                configure("ON", f"-DNEMI_CONTENT_DIR:PATH={copy}", "-DNEMI_NATIVE_DIR=",
                          "-DTEST_PHYSICS_TARGET=OFF")
                check(True)
                check(True, target="nemi_headless_data_check")
                configure("OFF", f"-D{processor}=x86_64", f"-DNEMI_FLEDGE_HEADLESS_KIT={generic}")
                configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT={planet}")
                check(True)
                configure("ON", "-DNEMI_FLEDGE_HEADLESS_KIT=", "-DNEMI_CONTENT_DIR:STRING=templates/skirmish",
                          "-DNEMI_NATIVE_DIR=", f"-D{processor}=x86_64")
                return

            if factories in ("libraries", "strategy"):
                for choice in ("", self.kit, bound):
                    configure("ON", f"-DNEMI_NATIVE_DIR:PATH={native}", f"-DNEMI_FLEDGE_HEADLESS_KIT={choice}")
                    check(True)
                    configure("OFF", "-DNEMI_NATIVE_HOT_RELOAD=ON")
                    configure("ON", "-DNEMI_NATIVE_HOT_RELOAD=OFF")
                    configure("OFF", "-DNEMI_CONTENT_DIR=templates/road_race")
                    configure("ON", "-DNEMI_CONTENT_DIR=templates/skirmish")
                    for name in ("project_native.fdg", *pinned):
                        path = native / name
                        original_source = path.read_bytes()
                        saved = path.stat()
                        path.write_bytes(original_source + b" ")
                        os.utime(path, ns=(saved.st_atime_ns, saved.st_mtime_ns))
                        check(False, "Sample factory changed")
                        configure("OFF")
                        path.write_bytes(original_source)
                        configure("ON")
                    # An older generic inventory predating the example registration
                    # must not be used, even when the distribution pin still matches.
                    entry = self.engine / "project_native.fdg"
                    original_source = entry.read_bytes()
                    entry.write_bytes(b"previous generic registration")
                    check(False, "stale or incompatible inputs")
                    configure("OFF")
                    entry.write_bytes(original_source)
                    configure("ON")
                other = self.root / "same factory outside the example"
                shutil.copytree(native, other)
                configure("OFF", "-DNEMI_FLEDGE_HEADLESS_KIT=", f"-DNEMI_NATIVE_DIR={other}")
                configure("ON", f"-DNEMI_NATIVE_DIR={native}")
                (native / "project_ai.fdg").touch()
                configure("OFF")
                configure("ON", "-DNEMI_NATIVE_DIR=")
                configure("OFF", f"-DNEMI_FLEDGE_HEADLESS_KIT={bound}")
                return

            if factories == "income_fledge":
                # Both exact source inventories use the same unbound, offline
                # program. No interpreter, project installer or catalog manifest.
                project = self.root / "Income copy"
                native = project / "native"
                shutil.copytree(REPO / "examples/native/income", native)
                twin = native / "income.twin.fdg"
                self.assertTrue(twin.is_file())
                self.assertFalse((native / INCOME_LUA.name).exists())
                for name in ("game.json", "map.json"):
                    shutil.copyfile(REPO / "tests/fledge/pulse" / name, project / name)
                rules = project / "rules.json"
                doc = json.loads((REPO / "tests/fledge/pulse/rules.json").read_text())
                doc["nativeModules"] = [{"id": "income"}]
                doc["resources"] = {"gold": {"kind": "stock", "start": 0}}
                rules.write_text(json.dumps(doc))
                watched = [twin, native / "Income.cpp"]
                for with_lua in (False, True):
                    if with_lua:
                        lua = native / INCOME_LUA.name
                        shutil.copyfile(INCOME_LUA, lua)
                        watched.append(lua)
                    for candidate in (self.kit, ""):
                        configure("ON", f"-DNEMI_CONTENT_DIR:PATH={project}",
                                  f"-DNEMI_NATIVE_DIR:PATH={native if with_lua else ''}",
                                  f"-DNEMI_FLEDGE_HEADLESS_KIT={candidate}", "-DNEMI_FLEDGE_INTERPRETER=OFF")
                        check(True)
                        check(True, target="nemi_headless_data_check")
                    for source in watched + [rules]:
                        saved, stamp = source.read_bytes(), source.stat()
                        source.write_bytes(saved.replace(b"income", b"other") if source == rules else saved + b" ")
                        os.utime(source, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
                        if source == rules:
                            check(False, "Project inputs changed", "nemi_headless_data_check")
                        else:
                            check(False, "Sample factory changed")
                        configure("OFF")
                        source.write_bytes(saved)
                        configure("ON")
                return

            if factories == "samples":
                from fledge_factory_kits import exercise
                exercise(REPO, self.repo, self.kit, configure, check, self.root / "compiler unavailable")
                return

            factory = Path("examples/native/income")
            native = self.repo / factory
            shutil.copytree(REPO / factory, native)
            other = self.root / "other factory"
            shutil.copytree(native, other)

            for candidate in ("", self.kit):
                configure("ON", f"-DNEMI_NATIVE_DIR:PATH={native}", f"-DNEMI_FLEDGE_HEADLESS_KIT={candidate}")
                check(True)
                configure("OFF", f"-DNEMI_NATIVE_DIR={other}")
                configure("OFF", f"-DNEMI_NATIVE_DIR={native}", "-DNEMI_CONTENT_DIR=templates/road_race")
                configure("OFF", "-DNEMI_CONTENT_DIR=templates/skirmish", "-DNEMI_NATIVE_HOT_RELOAD=ON")
                configure("ON", "-DTEST_CLIENT_LOADER=ON")
                check(True)
                configure("OFF", "-DNEMI_HEADLESS_ONLY=ON")
                configure("ON", "-DNEMI_HEADLESS_ONLY=OFF")
                for name in ("CMakeLists.txt", "Income.cpp"):
                    path = native / name
                    saved = path.stat()
                    original_source = path.read_bytes()
                    path.write_bytes(original_source.replace(b"createIncomeModule", b"createTypedIncomeModule"))
                    os.utime(path, ns=(saved.st_atime_ns, saved.st_mtime_ns))
                    check(False)
                    configure("OFF")
                    path.write_bytes(original_source)
                    configure("ON")
                for role in ("native", "ai"):
                    installer = native / f"project_{role}.fdg"
                    installer.write_text("replacement")
                    configure("OFF")
                    installer.rename(self.root / f"{role}-{bool(candidate)}")
                    configure("ON")
                configure("ON", "-DTEST_CLIENT_LOADER=OFF", "-DNEMI_NATIVE_HOT_RELOAD=OFF")
            return
        pin.write_text("0" * 64)
        configure("OFF")
        pin.write_text(digest + "\n")
        configure("ON")
        for option, blocked, restored in (
            ("NEMI_FLEDGE_HEADLESS", "OFF", "AUTO"),
            ("NEMI_NUMERIC_MODE", "deterministic", "float"),
            (processor, "arm64", "x86_64"),
            ("NEMI_FLEDGE_HEADLESS_KIT", self.root / "absent", ""),
            ("NEMI_FLEDGE_SOURCE", self.root / "missing", ""),
            ("NEMI_PROTECT_CONTENT", "ON", "OFF"),
            ("NEMI_NATIVE_HOT_RELOAD", "ON", "OFF"),
            ("NEMI_FLEDGE_RULES", "custom.fdg", ""),
            ("NEMI_NATIVE_DIR", "custom", ""),
        ):
            configure("OFF", f"-D{option}={blocked}")
            configure("ON", f"-D{option}={restored}")
        configure("ON", "-DTEST_CLIENT_LOADER=ON", "-DNEMI_NATIVE_HOT_RELOAD=ON")
        configure("OFF", "-DNEMI_HEADLESS_ONLY=ON")
        configure("ON", "-DNEMI_HEADLESS_ONLY=OFF", "-DTEST_CLIENT_LOADER=OFF", "-DNEMI_NATIVE_HOT_RELOAD=OFF")
        # A self-consistent replacement after configuration still has to
        # match the manifest pinned by the source distribution.
        program = kit / "program.c"
        program.write_bytes(program.read_bytes() + b" ")
        changed = json.loads(original)
        changed["files"]["program.c"] = hashlib.sha256(program.read_bytes()).hexdigest()
        manifest.write_text(json.dumps(changed))
        result = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_kit_check"],
                                capture_output=True, text=True, env=env, timeout=60)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("distribution manifest mismatch", result.stdout + result.stderr)
        configure("OFF")
        # An explicitly trusted matching kit can still override the distribution.
        configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT={self.kit}")
        pin.write_text(hashlib.sha256(manifest.read_bytes()).hexdigest())
        configure("ON", "-DNEMI_FLEDGE_HEADLESS_KIT=")
        (self.engine / "shared.fdg").write_text("stale input")
        configure("OFF")

    @unittest.skipUnless(sys.platform in ("darwin", "linux"), "native interpreter host")
    def test_interpreter(self):
        machine = platform.machine().lower()
        arch = "arm64" if machine == "aarch64" else machine
        if arch not in ("arm64", "x86_64"):
            self.skipTest("unsupported host architecture")
        other = "arm64" if arch == "x86_64" else "x86_64"
        library = self.root / ("libnemi_script.dylib" if sys.platform == "darwin" else "libnemi_script.so")
        library.write_bytes(b"local script host")
        create = ["--interpreter", library]
        runtime = {"include/fledge.h": b"public header", "target/release/libfledge.a": b"static runtime"}
        for name, content in runtime.items():
            path = self.checkout / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(content)
        scripts = self.engine / "scripts"
        scripts.mkdir()
        sources = [scripts / "Interpreter.c", scripts / "Interpreter.h"]
        for path in sources:
            shutil.copyfile(REPO / "engine/fledge/scripts" / path.name, path)

        # A valid catalog and ordinary kit of the same architecture isolate the
        # rejection of mixed bindings from an unrelated stale-input failure.
        shutil.copyfile(REPO / "tools/fledge/headless_lab.py", self.repo / "tools/fledge/headless_lab.py")
        (self.engine / "game/headless_rules.fdg").write_text("// no built-in registration")
        (self.engine / "tools").mkdir()
        (self.engine / "tools/wizard_catalog.fdg").write_text("// catalog checker")
        project = self.root / "catalog project"
        (project / "scripts").mkdir(parents=True)
        (project / "game.json").write_text('{"rules":"rules.json","maps":[{"file":"map.json"}]}')
        (project / "map.json").write_text('{"size":[8,8]}')
        (project / "rules.json").write_text('{"scripts":["scripts/hooks.lua"]}')
        (project / "scripts/hooks.lua").write_text("function on_start() state.count=1 end")
        catalog = ["--catalog-project", project]
        self.kit = self.root / "catalog"
        self.call("create", arch=arch, flags=catalog)
        self.call(arch=arch, flags=catalog)
        self.kit = plain = self.root / "plain"
        self.call("create", arch=arch)
        self.call(arch=arch)
        generic = json.loads((plain / "manifest.json").read_bytes())
        self.assertNotIn("interpreter", generic)
        for label, cpu, flags in (("foreign", other, create), ("community", arch, [*create, "--app", "community"]),
                                  ("mixed", arch, [*create, *catalog])):
            self.kit = self.root / label
            self.call("create", arch=cpu, flags=flags, success=False)
            self.assertFalse((self.kit / "manifest.json").exists())

        self.kit = kit = self.root / "interpreted"
        self.call("create", arch=arch, flags=["--interpreter-runtime", self.checkout], success=False)
        self.call("create", arch=arch, flags=create)
        self.call(arch=arch, flags=create, success=False)
        self.assertIn(b" interpreter */", (kit / "program.c").read_bytes())
        raw = (kit / "manifest.json").read_bytes()
        self.assertNotIn(str(self.root).encode(), raw)
        manifest = json.loads(raw)
        self.assertEqual(manifest["interpreter"], {name: hashlib.sha256(data).hexdigest()
                                                    for name, data in runtime.items()})
        expected = dict(generic["inputs"])
        for path in sources:
            expected[path.relative_to(self.repo).as_posix()] = hashlib.sha256(path.read_bytes()).hexdigest()
        self.assertEqual(manifest["inputs"], expected)
        self.assertEqual({p.relative_to(kit) for p in kit.rglob("*") if p.is_file()},
                         {p.relative_to(plain) for p in plain.rglob("*") if p.is_file()})
        for path in kit.rglob("*"):
            if path.is_file():
                for binary in (library.read_bytes(), runtime["target/release/libfledge.a"]):
                    self.assertNotIn(binary, path.read_bytes())

        # Verification may depend only on the two explicit runtime files,
        # without the original checkout, compiler or temporary host library.
        offline = self.root / "offline runtime"
        for name in runtime:
            path = offline / name
            path.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(self.checkout / name, path)
        self.checkout.rename(self.root / "absent compiler")
        library.rename(self.root / "absent host")
        verify = ["--interpreter-runtime", offline]
        self.call(arch=arch, flags=verify)
        self.call(arch=arch, success=False)
        self.call(arch=other, flags=verify, success=False)
        self.call(arch=arch, flags=[*verify, "--app", "community"], success=False)
        self.call(arch=arch, flags=[*verify, *catalog], success=False)
        self.kit = plain
        self.call(arch=arch, flags=verify, success=False)
        self.call(arch=arch)
        self.kit = kit
        for path in [offline / name for name in runtime] + sources:
            with self.subTest(input=path.name):
                saved = path.rename(self.root / ("saved-" + path.name))
                self.call(arch=arch, flags=verify, success=False)
                path.write_bytes(saved.read_bytes() + b" ")
                self.call(arch=arch, flags=verify, success=False)
                path.write_bytes(saved.read_bytes())
        self.call(arch=arch, flags=verify)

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

    def test_skirmish_example_installers(self):
        for name in ("libraries", "strategy"):
            factory = Path("examples/native") / name
            native = self.repo / factory
            native.mkdir(parents=True)
            installer = native / "project_native.fdg"
            shutil.copyfile(REPO / factory / installer.name, installer)
            args = ["--native-dir", native]
            self.kit = self.root / (name + "-kit")
            self.call("create", flags=args)
            self.call(flags=args)
            self.call(success=False)
            outside = self.root / name
            outside.mkdir()
            shutil.copyfile(installer, outside / installer.name)
            self.call(flags=["--native-dir", outside], success=False)
            saved = installer.read_bytes()
            installer.write_bytes(saved + b"// changed")
            self.call(flags=args, success=False)
            installer.write_bytes(saved)
            (native / "project_ai.fdg").touch()
            self.kit = self.root / (name + "-ai-kit")
            self.call("create", flags=args, success=False)

    def test_generated_installers(self):
        project = self.root / "two installers"
        project.mkdir()
        (project / "rules.json").write_text("{}")
        generator = [sys.executable, "-B", REPO / "tools/agent_bridge/native_module.py",
                     "new", "--fledge", "--project", project, "--id"]
        for name in ("pulse", "relay"):
            subprocess.run([*generator, name], check=True, stdout=subprocess.PIPE)
        args = ["--native-dir", project / "native"]
        self.kit = self.root / "paired"
        self.call("create", flags=args)
        self.call(flags=args)
        # Regenerate one valid implementation without changing the dispatcher.
        # The previous kit now contains a stale compiled tick.
        dispatcher = project / "native/project_native.fdg"
        before = dispatcher.read_bytes()
        body = project / "tick.inc"
        body.write_text("return state+7")
        subprocess.run([*generator, "relay", "--twin-tick", body], check=True, stdout=subprocess.PIPE)
        self.assertEqual(dispatcher.read_bytes(), before)
        self.call(flags=args, success=False)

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

    def test_pin_line_endings(self):
        pin = self.engine / "generated/VERSION"
        for i, (first, second) in enumerate(((b"\n", b"\r\n"), (b"\r\n", b"\n"))):
            self.kit = self.root / f"pin-{i}"
            pin.write_bytes(b"test pin" + first)
            self.call("create")
            pin.write_bytes(b"test pin" + second)
            self.call()
            for bad in (b"test pin", b"other pin\n", b"test pin \n", b"test pin\n\n", b"test pin\r"):
                pin.write_bytes(bad)
                self.call(success=False)
            pin.write_bytes(b"test pin" + second)
            module = self.engine / "game/system.fdg"
            old = module.read_bytes()
            module.write_bytes(old + second)
            self.call(success=False)
            module.write_bytes(old)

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
