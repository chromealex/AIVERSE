"""Consume one genuine desktop kit from a source ZIP with a C-only build."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tarfile
import tempfile
from types import SimpleNamespace
import zipfile

from fledge_distribution_zip import package_engine, package_headless

ROOT = Path(__file__).resolve().parents[2]
# Only the headless slice of HEAD is needed. Include the shader sources behind
# the FDG symlinks so the SDK writer must materialize them from the Git tar.
FILES = ("CMakeLists.txt", "platform/cmake", "apps/headless/fledge",
         "engine/game/native/Directory.cmake", "engine/fledge/game",
         "engine/fledge/generated/VERSION", "engine/fledge/fledge.toml",
         "engine/fledge/fledge.lock", ":(glob)engine/fledge/*.fdg",
         ":(glob)engine/fledge/*.c", "engine/compute/shaders/*.fdg",
         "engine/render/shaders/*.fdg", "tools/fledge/*.py",
         "tools/release/*.py", "tests/tools/fledge_headless_test.py")


def extract(work, kit):
    args = SimpleNamespace(headless_kit=[kit], bin=kit.parent.parent, mac_arch="universal",
                           platform="macos" if sys.platform == "darwin" else "linux")
    src = work / "source.tar"
    dest = work / "source.zip"
    subprocess.run(["git", "archive", "--format=tar", "-o", src, "HEAD", "--", *FILES],
                   cwd=ROOT, check=True)
    with tarfile.open(src) as archive, zipfile.ZipFile(dest, "w") as out:
        package_engine.add_sources(out, archive, args, package_engine.version()[0])
    with zipfile.ZipFile(dest) as sdk:
        sdk.extractall(work)
    return work / "Nemi"


def consume(work, source, name):
    build = work / "consumer"
    env = {k: v for k, v in os.environ.items()
           if not k.startswith(("FLEDGE", "NEMI_", "CMAKE_"))
           and k not in ("CPATH", "C_INCLUDE_PATH", "CPLUS_INCLUDE_PATH", "PYTHONPATH")}
    env["PATH"] = os.pathsep.join(d for d in os.get_exec_path(env)
                                  if d and not shutil.which("fledge", path=d))
    env.update(HOME=str(work), CXX=str(work / "no-cxx"), PYTHONDONTWRITEBYTECODE="1")
    if shutil.which("fledge", path=env["PATH"]):
        raise SystemExit("Consumer must have no Fledge compiler on PATH")

    def run(*cmd):
        subprocess.run(cmd, cwd=work, env=env, check=True)

    cmake = shutil.which("cmake")
    # CMake may itself be translated on macOS. Match the producer's CPU.
    arch = []
    if sys.platform == "darwin" and name.startswith("darwin-"):
        arch = ["-DCMAKE_OSX_ARCHITECTURES=" + name.split("-")[1]]
    run(cmake, "-S", source, "-B", build, *arch, "-DNEMI_HEADLESS_ONLY=ON",
        "-DNEMI_BUILD_TESTS=OFF", "-DNEMI_FETCH_TEMPLATES=OFF",
        "-DNEMI_FLEDGE_HEADLESS=AUTO", "-DCMAKE_BUILD_TYPE=Release",
        "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON")
    kit = source / package_headless.DEST / name
    commands = json.loads((build / "compile_commands.json").read_text())
    actual = sorted(Path(row["file"]).resolve() for row in commands)
    expected = [kit / "program.c", source / "engine/fledge/gpu.c"]
    expected.extend(kit / "std/lib" / f"{codec}.c" for codec in ("deflate", "jpeg", "png", "stb"))
    if actual != sorted(expected) or "CMAKE_CXX_COMPILER" in package_engine.cmake_cache(build):
        raise SystemExit("Expected only the six distributed C sources")
    run(cmake, "--build", build, "--target", "nemi_headless")
    run(sys.executable, "-B", source / "tests/tools/fledge_headless_test.py", build / "nemi_headless")
    # Change only the disposable extracted copy, keeping the timestamp.
    program = kit / "program.c"
    before = program.stat()
    with program.open("ab") as stream:
        stream.write(b"\n")
    os.utime(program, ns=(before.st_atime_ns, before.st_mtime_ns))
    bad = subprocess.run([cmake, "--build", build, "--target", "nemi_headless_kit_check"],
                         cwd=work, env=env, capture_output=True)
    if not bad.returncode or b"Headless kit:" not in bad.stderr + bad.stdout:
        raise SystemExit("Missing rejection of modified distributed source")
    print("Headless ZIP: six C sources, offline CLI and changed-kit rejection passed")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("kit", type=Path, help="host deterministic kit from nemi_headless_distribution")
    kit = parser.parse_args().kit.resolve()
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp).resolve()
        consume(work, extract(work, kit), kit.name)
