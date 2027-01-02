"""Consume desktop headless kits from a source ZIP with a C-only build."""
import argparse
import hashlib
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

from fledge_distribution_zip import PLANET, package_engine, package_headless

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


BW = Path("games/bunker-wars")


def extract(work, kit, planet=None, intel=(), *, bw=None):
    kits = [kit, *filter(None, (planet, bw)), *intel]
    args = SimpleNamespace(headless_kit=kits, bin=kit.parent.parent, mac_arch="universal",
                           platform="macos" if sys.platform == "darwin" else "linux")
    src = work / "source.tar"
    dest = work / "source.zip"
    files = list(FILES)
    if planet:
        files.extend([PLANET.as_posix(), "tests/tools/fledge_headless_planet.py",
                      "tests/tools/fledge_headless_processes.py"])
    if bw:
        files.extend([(BW / "native").as_posix(), ":(glob)games/bunker-wars/fledge/*.fdg",
                      "tools/pkg/asset_packs.py", "tests/tools/fledge_headless_bw.py",
                      "tests/tools/fledge_headless_bw_finish.py"])
    subprocess.run(["git", "archive", "--format=tar", "-o", src, "HEAD", "--", *files],
                   cwd=ROOT, check=True)
    with tarfile.open(src) as archive, zipfile.ZipFile(dest, "w") as out:
        package_engine.add_sources(out, archive, args, package_engine.version()[0])
    with zipfile.ZipFile(dest) as sdk:
        if planet:
            path = (PLANET / "native/project_native.fdg").as_posix()
            with tarfile.open(src) as archive:
                raw = archive.extractfile(path).read()
            if sdk.read("Nemi/" + path) != raw:
                raise SystemExit("Planet installer in ZIP differs from git archive")
            manifest = json.loads(sdk.read(f"Nemi/{package_headless.DEST}/{kit.name}-planet/manifest.json"))
            if manifest.get("project") != {"project_native.fdg": hashlib.sha256(raw).hexdigest()}:
                raise SystemExit("Expected the archived planet installer, without physics or extra bindings")
            if not sdk.read(f"Nemi/{package_headless.DEST}/{kit.name}/manifest.json"):
                raise SystemExit("Missing generic kit")
        sdk.extractall(work)
    return work / "Nemi"


def consume(work, source, name, universal=False, *, templates=None):
    planet = name.endswith("-planet")
    bw = name.endswith("-bw")
    build = work / ("consumer-bw" if bw else "consumer-planet" if planet else "consumer")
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
        arch = ["-DCMAKE_OSX_ARCHITECTURES=" + ("arm64;x86_64" if universal else name.split("-")[1])]
    if planet:
        arch.append(f"-DNEMI_CONTENT_DIR:PATH={source / PLANET}")
    if bw:
        arch.extend([f"-DNEMI_TEMPLATES_DIR:PATH={templates}",
                     f"-DNEMI_CONTENT_DIR:PATH={templates / 'shroomwars'}",
                     f"-DNEMI_NATIVE_DIR:PATH={source / BW / 'native'}"])
    run(cmake, "-S", source, "-B", build, *arch, "-DNEMI_HEADLESS_ONLY=ON",
        "-DNEMI_BUILD_TESTS=OFF", "-DNEMI_FETCH_TEMPLATES=OFF",
        "-DNEMI_FLEDGE_HEADLESS=AUTO", "-DCMAKE_BUILD_TYPE=Release",
        "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON")
    kit = source / package_headless.DEST / name
    commands = json.loads((build / "compile_commands.json").read_text())
    actual = sorted(Path(row["file"]).resolve() for row in commands)
    program = kit / "program.c"
    if universal:
        program = build / "headless-fledge/deterministic/universal-kit/headless/program.c"
    expected = [program, source / "engine/fledge/gpu.c"]
    expected.extend(kit / "std/lib" / f"{codec}.c" for codec in ("deflate", "jpeg", "png", "stb"))
    if actual != sorted(expected) or "CMAKE_CXX_COMPILER" in package_engine.cmake_cache(build):
        raise SystemExit("Expected only the six distributed C sources")
    run(cmake, "--build", build, "--target", "nemi_headless")
    if planet or bw:
        runner = build / "nemi_headless"
        check = source / "tests/tools" / ("fledge_headless_bw_finish.py" if bw else "fledge_headless_planet.py")
        extra = [templates] if bw else []
        if universal:
            arches = subprocess.check_output(["lipo", "-archs", runner], cwd=work, env=env, text=True)
            if set(arches.split()) != {"arm64", "x86_64"}:
                raise SystemExit("Expected both macOS slices in the offline headless host")
            for cpu in ("arm64", "x86_64"):
                thin = build / ("slice-" + cpu)
                run("lipo", "-thin", cpu, runner, "-output", thin)
                run(sys.executable, "-B", check, thin, *extra)
        else:
            run(sys.executable, "-B", check, runner, *extra)
        binding = source / (BW / "native/project_ai.fdg" if bw else PLANET / "native/project_native.fdg")
        saved = binding.read_bytes()
        stamp = binding.stat()
        binding.write_bytes(saved + b"// changed after configure\n")
        os.utime(binding, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
        guard = [cmake, "--build", build, "--target", "nemi_headless_kit_check"]
        bad = subprocess.run(guard, cwd=work, env=env, capture_output=True)
        if not bad.returncode:
            raise SystemExit("Modified project binding passed the configured check")
        # The factory guard runs before the kit verifier and checks the entire native directory.
        if b"Sample factory changed since headless selection" not in bad.stderr + bad.stdout:
            raise SystemExit("Expected the pinned project factory to reject the modified installer")
        binding.write_bytes(saved)
        os.utime(binding, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
        run(*guard)
    else:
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
    project = parser.add_mutually_exclusive_group()
    project.add_argument("--headless-planet", "--planet", type=Path,
                         help="matching deterministic kit from nemi_planet_distribution")
    project.add_argument("--headless-bw", type=Path, help="matching deterministic kit from nemi_bw_distribution")
    parser.add_argument("--templates", type=Path, help="installed templates directory containing shroomwars")
    parser.add_argument("--intel-pair", nargs=2, type=Path, metavar=("GENERIC", "PROJECT"),
                        help="also build a universal macOS project host from these x86_64 kits and the arm64 pair")
    args = parser.parse_args()
    kit = args.kit.resolve(strict=True)
    planet = args.headless_planet.resolve(strict=True) if args.headless_planet else None
    if bool(args.headless_bw) != bool(args.templates):
        parser.error("--headless-bw and --templates must be supplied together")
    bw = args.headless_bw.resolve(strict=True) if args.headless_bw else None
    templates = args.templates.resolve(strict=True) if args.templates else None
    intel = [p.resolve(strict=True) for p in args.intel_pair or ()]
    if intel and (sys.platform != "darwin" or kit.name != "darwin-arm64-deterministic" or not (planet or bw)):
        parser.error("--intel-pair requires a macOS arm64 generic and project pair")
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp).resolve()
        source = extract(work, kit, planet, intel, bw=bw)
        if bw:
            consume(work, source, kit.name + "-bw", universal=bool(intel), templates=templates)
        if planet:
            consume(work, source, kit.name + "-planet", universal=bool(intel))
        consume(work, source, kit.name)
