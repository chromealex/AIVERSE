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
    build = base / "build"
    configure = [
        "cmake", "-S", ROOT, "-B", build, "-G", "Unix Makefiles",
        f"-DCMAKE_TOOLCHAIN_FILE:FILEPATH={TOOLCHAIN}", "-DCMAKE_BUILD_TYPE=Release",
        "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON", "-DNEMI_HEADLESS_ONLY=ON", "-DNEMI_PORTABLE_PATHS=ON",
        "-DNEMI_FETCH_TEMPLATES=OFF", f"-DNEMI_TEMPLATES_DIR:PATH={templates}",
        "-DNEMI_BUILD_TESTS=OFF", "-DNEMI_FLEDGE_HEADLESS=AUTO",
        "-DNEMI_FLEDGE_SOURCE:PATH=", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}",
    ]

    def run(args):
        return subprocess.run(args, cwd=ROOT, env=env, text=True, capture_output=True, timeout=180)

    def select(mode, ok):
        result = run([*configure, f"-DNEMI_NUMERIC_MODE={mode}"])
        if not ok:
            assert result.returncode and "NEMI_HEADLESS_ONLY" in result.stderr, "unexpected kit selection"
            return
        assert result.returncode == 0, "root MinGW AUTO configure failed"
        cache = (build / "CMakeCache.txt").read_text()
        assert "CMAKE_CXX_COMPILER:" not in cache
        commands = json.loads((build / "compile_commands.json").read_bytes())
        expected = {kit / "program.c", ROOT / "engine/fledge/gpu.c",
                    *(kit / "std/lib" / codec for codec in CODECS)}
        assert len(commands) == len(expected) and {Path(c["file"]) for c in commands} == expected
        assert all("x86_64-w64-mingw32-gcc" in c["command"] for c in commands)
        assert all(f"-ffile-prefix-map={kit}/=fledge/" in c["command"] for c in commands)
        graph = (build / "CMakeFiles/Makefile2").read_text()
        assert "CMakeFiles/nemi_headless.dir/all: CMakeFiles/nemi_headless_kit_check.dir/all" in graph

    def guard(ok):
        result = run(["cmake", "--build", build, "--target", "nemi_headless_kit_check", "--verbose"])
        output = result.stdout + result.stderr
        assert any("headless_kit.py" in line and " verify " in line and "--target-platform win32" in line
                   and "--arch x86_64" in line and "--mode deterministic" in line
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
        else:
            parser.error("supply --kit and --templates or --run COMMAND")
