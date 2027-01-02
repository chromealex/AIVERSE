"""Check Windows x64 AUTO admission or run the target through its emulator."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
TOOLCHAIN = ROOT / "platform/cmake/mingw-w64.cmake"
CODECS = ("jpeg.c", "png.c", "stb.c", "deflate.c", "pngsmall.c", "deflate_compress.c")


def exercise(base, source, templates):
    assert (templates / "skirmish/game.json").is_file(), "expected installed Skirmish template"
    env = {k: v for k, v in os.environ.items() if not k.startswith(("FLEDGE", "NEMI_"))}
    env["CXX"] = str(base / "missing-cxx")
    # Change only a private copy. Keep every failure diagnostic free of local paths.
    kit = base / "Windows kit"
    shutil.copytree(source, kit, symlinks=True)
    options = [
        "-G", "Unix Makefiles",
        f"-DCMAKE_TOOLCHAIN_FILE:FILEPATH={TOOLCHAIN}", "-DCMAKE_BUILD_TYPE=Release",
        "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON", "-DNEMI_HEADLESS_ONLY=ON", "-DNEMI_PORTABLE_PATHS=ON",
        "-DNEMI_FETCH_TEMPLATES=OFF", f"-DNEMI_TEMPLATES_DIR:PATH={templates}",
        "-DNEMI_BUILD_TESTS=OFF", "-DNEMI_FLEDGE_HEADLESS=AUTO",
        "-DNEMI_FLEDGE_SOURCE:PATH=", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}",
    ]

    def run(args):
        return subprocess.run(args, cwd=ROOT, env=env, text=True, capture_output=True, timeout=180)

    def select(mode, ok, *, tree=ROOT, build=base / "build", native="", game="skirmish"):
        result = run(["cmake", "-S", tree, "-B", build, *options, f"-DNEMI_NUMERIC_MODE={mode}",
                      f"-DNEMI_NATIVE_DIR:PATH={native}", f"-DNEMI_CONTENT_DIR:PATH={templates / game}"])
        if not ok:
            assert result.returncode and "NEMI_HEADLESS_ONLY" in result.stderr, "unexpected kit selection"
            return
        assert result.returncode == 0, "root MinGW AUTO configure failed"
        cache = (build / "CMakeCache.txt").read_text()
        assert "CMAKE_CXX_COMPILER:" not in cache
        commands = json.loads((build / "compile_commands.json").read_bytes())
        expected = {kit / "program.c", ROOT / "engine/fledge/gpu.c",
                    *(kit / "std/lib" / codec for codec in CODECS)}
        assert len(commands) == len(expected) and {Path(c["file"]).resolve() for c in commands} == expected
        assert all("x86_64-w64-mingw32-gcc" in c["command"] for c in commands)
        assert all(f"-ffile-prefix-map={kit}/=fledge/" in c["command"] for c in commands)
        graph = (build / "CMakeFiles/Makefile2").read_text()
        assert "CMakeFiles/nemi_headless.dir/all: CMakeFiles/nemi_headless_kit_check.dir/all" in graph
        if native:
            assert "CMakeFiles/nemi_headless_kit_check.dir/all: CMakeFiles/nemi_headless_factory_check.dir/all" in graph

    def guard(ok, build=base / "build", *, changed_factory=False):
        result = run(["cmake", "--build", build, "--target", "nemi_headless_kit_check", "--verbose"])
        output = result.stdout + result.stderr
        if changed_factory:
            assert not ok and result.returncode and "Sample factory changed" in output, "factory guard missed edit"
            return
        assert any("headless_kit.py" in line and " verify " in line and "--target-platform win32" in line
                   and "--arch x86_64" in line and "--mode deterministic" in line and "--native-dir" not in line
                   for line in output.splitlines()), "missing target-specific build verification"
        if ok:
            assert result.returncode == 0, "Windows kit guard failed"
        else:
            assert result.returncode and "kit file mismatch" in output, "changed codec passed verification"

    select("deterministic", True)
    guard(True)
    codec = kit / "std/lib/pngsmall.c"
    raw, stamp = codec.read_bytes(), codec.stat()
    codec.write_bytes(raw + b"\n")
    os.utime(codec, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    guard(False)
    codec.write_bytes(raw)
    guard(True)
    select("float", False)
    manifest = kit / "manifest.json"
    original = manifest.read_bytes()
    info = json.loads(original)
    assert (info["platform"], info["arch"], info["mode"]) == ("win32", "x86_64", "deterministic")
    manifest.write_text(json.dumps(dict(info, platform=sys.platform)), encoding="utf-8")
    select("deterministic", False)
    manifest.write_bytes(original)
    select("deterministic", True)
    guard(True)

    # Factory pins depend on the exact source-relative path. Copy the policies
    # and samples, but let the real kit verifier resolve its own engine inputs
    # from the original checkout (headless_kit.py uses __file__.resolve()).
    tree = base / "factory fixture"
    tree.mkdir()
    shutil.copyfile(ROOT / "CMakeLists.txt", tree / "CMakeLists.txt")
    for folder in ("engine", "platform", "tools"):
        (tree / folder).symlink_to(ROOT / folder, target_is_directory=True)
    policy = tree / "apps/headless/fledge"
    policy.mkdir(parents=True)
    for path in (ROOT / "apps/headless/fledge").glob("*.cmake"):
        shutil.copyfile(path, policy / path.name)
    fixture = base / "factory-build"

    def choose(native, ok=True, game="skirmish"):
        select("deterministic", ok, tree=tree, build=fixture, native=native, game=game)

    for name, owner in (("strategy", "Strategy.cpp"), ("libraries", "LibraryDemo.cpp")):
        native = tree / "examples/native" / name
        shutil.copytree(ROOT / "examples/native" / name, native, symlinks=True)
        choose(native)
        guard(True, fixture)
        for leaf in ("project_native.fdg", owner):
            path = native / leaf
            raw, stamp = path.read_bytes(), path.stat()
            path.write_bytes(b"!" + raw[1:])
            os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
            guard(False, fixture, changed_factory=True)
            choose(native, False)
            path.write_bytes(raw)
            choose(native)
            guard(True, fixture)
        choose(native, False, "road_race")
        (native / "project_ai.fdg").touch()
        choose(native, False)

    choose(ROOT / "tests/fledge/pulse/native", False)
    choose("")
    guard(True, fixture)


def checkout_graph(base, source, templates):
    """Configure the production C-only entry without generating or compiling the runner."""
    assert (templates / "skirmish/game.json").is_file(), "expected installed Skirmish template"
    compiler = source / "target/release/fledge"
    assert compiler.is_file(), "expected the pinned host checkout"
    build = base / "checkout-build"
    env = {k: v for k, v in os.environ.items() if not k.startswith(("FLEDGE", "NEMI_"))}
    env["CXX"] = str(base / "missing-cxx")
    missing = base / "missing"
    # Never substitute an ambient compiler for an explicit cross-build input.
    env["NEMI_FLEDGE_SOURCE"] = str(missing)
    env["FLEDGE"] = str(missing / "fledge")

    def configure(label, *, checkout=source, mode="deterministic", headless="AUTO", interpreter="OFF",
                  project=templates / "skirmish", native="", kit="", ambient=False):
        opts = ["cmake", "-S", ROOT, "-B", build, "-G", "Unix Makefiles",
                f"-DCMAKE_TOOLCHAIN_FILE:FILEPATH={TOOLCHAIN}", "-DCMAKE_BUILD_TYPE=Release",
                "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON", "-DNEMI_HEADLESS_ONLY=ON", "-DNEMI_PORTABLE_PATHS=ON",
                "-DNEMI_FETCH_TEMPLATES=OFF", f"-DNEMI_TEMPLATES_DIR:PATH={templates}",
                "-DNEMI_BUILD_TESTS=OFF", f"-DNEMI_FLEDGE_HEADLESS={headless}", f"-DNEMI_NUMERIC_MODE={mode}",
                f"-DNEMI_FLEDGE_INTERPRETER={interpreter}", f"-DNEMI_FLEDGE_SOURCE:PATH={checkout}",
                f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}", f"-DNEMI_CONTENT_DIR:PATH={project}",
                f"-DNEMI_NATIVE_DIR:PATH={native}"]
        settings = dict(env, NEMI_FLEDGE_SOURCE=str(source), FLEDGE=str(compiler)) if ambient else env
        result = subprocess.run(opts, cwd=ROOT, env=settings, text=True, capture_output=True, timeout=180)
        if label:
            assert result.returncode and "NEMI_HEADLESS_ONLY" in result.stderr, f"unexpected selection for {label}"
            return
        assert result.returncode == 0, "root MinGW checkout AUTO configure failed"
        assert "CMAKE_CXX_COMPILER:" not in (build / "CMakeCache.txt").read_text()
        program = build / "headless-fledge/deterministic/x86_64/program.c"
        commands = json.loads((build / "compile_commands.json").read_bytes())
        expected = {program, ROOT / "engine/fledge/gpu.c", *(source / "std/lib" / codec for codec in CODECS)}
        assert len(commands) == len(expected) and {Path(c["file"]) for c in commands} == expected
        assert all("x86_64-w64-mingw32-gcc" in c["command"] for c in commands)
        assert all(f"-ffile-prefix-map={source}/=fledge/" in c["command"] for c in commands)
        graph = (build / "CMakeFiles/nemi_headless.dir/build.make").read_text()
        lines = [line for line in graph.splitlines() if "build_battle.py" in line and "--emit-c-only" in line]
        assert len(lines) == 1, "expected one compiler invocation for the Windows target"
        line = lines[0]
        for flag in ("--app headless", "--release", "--numeric-mode deterministic", "--target-os windows",
                     "--target-arch x86_64", "program.pending.c"):
            assert flag in line, f"missing {flag} in Windows generator"
        assert f"FLEDGE={compiler}" in line and "fledge.exe" not in line
        assert "--interpreter" not in line and "--native " not in line and "--ai " not in line
        assert not program.exists(), "configuration unexpectedly compiled headless"
        dist = (build / "CMakeFiles/nemi_headless_distribution.dir/build.make").read_text()
        assert "-DTARGET_PLATFORM=win32" in dist
        assert "NEMI_HEADLESS_DISTRIBUTION_ARCHES:" not in (build / "CMakeCache.txt").read_text()

    configure(None)
    configure("missing checkout", checkout=missing, ambient=True)
    configure("environment only", checkout="", ambient=True)
    configure("wrong checkout root", checkout=compiler.parent)
    partial = base / "partial"
    release = partial / "target/release"
    release.mkdir(parents=True)
    (partial / "vendor").symlink_to(source / "vendor", target_is_directory=True)
    (partial / "std/lib").mkdir(parents=True)
    for name in CODECS:
        (partial / "std/lib" / name).symlink_to(source / "std/lib" / name)
    # Even a runnable file under the target name is not the host compiler.
    (release / "fledge.exe").symlink_to(compiler)
    configure("target executable only", checkout=partial)
    (release / "fledge.exe").rename(release / "fledge")
    (partial / "std/lib/deflate_compress.c").rename(partial / "held.c")
    configure("missing Windows codec", checkout=partial)
    configure("float", mode="float")
    configure("interpreter", interpreter="ON")
    configure("explicit OFF", headless="OFF")
    configure("unknown project", project=missing / "skirmish")
    configure("unrelated registry", native=ROOT / "tests/fledge/pulse/native")
    incompatible = base / "incompatible kit"
    incompatible.mkdir()
    (incompatible / "manifest.json").write_text(json.dumps({"platform": sys.platform, "arch": "x86_64",
                                                            "mode": "deterministic"}), encoding="utf-8")
    configure("explicit incompatible kit with valid checkout", kit=incompatible)
    configure(None)


def replay(base, command):
    # The C++ Projectiles oracle from fledge_headless_examples.py. Relative
    # paths let Windows resolve files inside the emulator working directory.
    shutil.copytree(ROOT / "examples/projectiles", base / "game")

    def invoke(*args):
        result = subprocess.run([*command, *args], cwd=base, text=True, capture_output=True, timeout=180)
        assert result.returncode == 0, "Windows headless failed"
        return result.stdout.splitlines()

    lines = invoke("--project", "game", "--map", "maps/demo.json", "--seed", "7",
                   "--quiet", "--max-seconds", "4", "--record", "demo.rpl",
                   "--verify-restore-at", "1", "--verify-restore-ticks", "8")
    assert "Checksum: a2c52014bccb568f" in lines
    assert (base / "demo.rpl").read_bytes().endswith(b"|windows-x64|deterministic")
    assert "Replay OK: 80 ticks, 0 commands, 4 checkpoints" in invoke("--replay", "demo.rpl")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--kit", type=Path)
    parser.add_argument("--source", type=Path)
    parser.add_argument("--templates", type=Path)
    parser.add_argument("--run", nargs=argparse.REMAINDER)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        if args.run:
            replay(Path(work), args.run)
            print("Windows x64 checksum, restore and replay passed")
        elif args.kit and args.templates:
            exercise(Path(work).resolve(), args.kit.absolute(), args.templates.resolve(strict=True))
            print("MinGW x64 compiler-free headless kit selection and guard passed")
        elif args.source and args.templates:
            checkout_graph(Path(work).resolve(), args.source.resolve(strict=True), args.templates.resolve(strict=True))
            print("MinGW x64 compiler checkout selection and C-only build graph passed")
        else:
            parser.error("supply --kit or --source with --templates, or --run COMMAND")
