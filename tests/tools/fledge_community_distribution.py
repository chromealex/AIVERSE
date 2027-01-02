"""Check independent and paired Gather source kits in a compiler-free tree."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
FIXTURE = Path("tests/tools/fledge_headless_targets")
APP = Path("apps/headless/fledge")


def stage(src):
    # Use the actual selection modules, entry points and verifier. Preserve the
    # source tree layout used by metadata(), including resolving engine aliases.
    for name in ("CMakeLists.txt", "tools/fledge/headless_kit.py", "tools/fledge/build_battle.py",
                 "tools/release/release_assets.py", "tools/release/package_engine.py",
                 "engine/fledge/generated/VERSION", "engine/fledge/fledge.lock", "engine/fledge/fledge.toml"):
        (src / name).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / name, src / name)
    shutil.copytree(ROOT / FIXTURE, src / FIXTURE)
    shutil.copytree(ROOT / "engine/fledge/game", src / "engine/fledge/game")
    (src / APP).mkdir(parents=True)
    for folder, patterns in ((APP, ("*.cmake", "*.fdg")), (Path("engine/fledge"), ("*.fdg", "*.c"))):
        for pattern in patterns:
            for path in (ROOT / folder).glob(pattern):
                shutil.copyfile(path, src / folder / path.name)


def independent(configure, verify, kits, game):
    # No generic kit has been copied. Keep the game native throughout,
    # even with a custom factory, and change only the Gather selection.
    configure("ON")
    verify()
    for kit in kits:
        manifest = kit / "manifest.json"
        original, stamp = manifest.read_bytes(), manifest.stat()
        manifest.write_bytes(original + b" ")
        os.utime(manifest, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
        verify("distribution manifest mismatch")
        configure("OFF")
        manifest.write_bytes(original)
        configure("ON")
    configure("OFF", "-DNEMI_FLEDGE_HEADLESS=OFF")
    configure("ON", "-DNEMI_FLEDGE_HEADLESS=AUTO")
    configure("OFF", "-DNEMI_FLEDGE_COMMUNITY_HOST=OFF")
    configure("ON", "-DNEMI_FLEDGE_COMMUNITY_HOST=ON" if sys.platform != "darwin"
              else "-UNEMI_FLEDGE_COMMUNITY_HOST")
    for flag in ("NEMI_PROTECT_CONTENT", "NEMI_PROTECTED_KEY", "NEMI_PROTECT_SERVER_URL"):
        configure("OFF", f"-D{flag}=ON")
        configure("ON", f"-U{flag}")
    # Never infer a community kit when the user explicitly supplies a game kit.
    configure("OFF", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={game.resolve()}")
    configure("ON", "-DNEMI_FLEDGE_HEADLESS_KIT=")
    verify()


def build_host(build, env):
    subprocess.run(["cmake", "--build", build, "--target", "nemi_community_llm_host", "--parallel", "2"],
                   env=env, check=True, timeout=1200)
    return build / "nemi_community_llm_host"


def exercise(args, work):
    src = work / "test source"
    build = work / "one cache"
    stage(src)
    game = src / APP / "distribution" / f"{sys.platform}-{args.arch}-{args.mode}"
    host = game.with_name(game.name + "-community")
    shutil.copytree(args.community, host, symlinks=True)
    pin = host.with_suffix(".sha256")
    manifest = host / "manifest.json"
    initial = manifest.read_bytes()
    expected = hashlib.sha256(initial).hexdigest()
    env = os.environ.copy()
    for name in ("FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE", "NEMI_FLEDGE_HEADLESS_KIT", "NEMI_FLEDGE_COMMUNITY_KIT"):
        env.pop(name, None)
    env["TMPDIR"] = str(work)

    def configure(headless, community, *options):
        subprocess.run(["cmake", "-S", src / FIXTURE, "-B", build, f"-DEXPECT={headless}",
                        f"-DEXPECT_COMMUNITY={community}", *options], env=env, check=True,
                       stdout=subprocess.DEVNULL, timeout=120)

    def verify(error=None):
        p = subprocess.run(["cmake", "--build", build, "--target", "nemi_community_kit_check"],
                           env=env, text=True, capture_output=True, timeout=120)
        if error is None and p.returncode or error and (not p.returncode or error not in p.stdout + p.stderr):
            raise AssertionError("Unexpected community verification result")

    arch = [f"-DCMAKE_OSX_ARCHITECTURES={args.arch}"] if sys.platform == "darwin" else ["-DNEMI_FLEDGE_COMMUNITY_HOST=ON"]
    configure("OFF", "OFF", f"-DNEMI_NUMERIC_MODE={args.mode}", "-DCMAKE_BUILD_TYPE=Release",
              f"-DNEMI_NATIVE_DIR:PATH={work / 'custom'}", "-DNEMI_FLEDGE_HEADLESS=AUTO", *arch)
    pin.write_text(expected)
    independent(lambda *opts: configure("OFF", *opts), verify, [host], args.game)
    configure("OFF", "OFF", f"-DNEMI_FLEDGE_COMMUNITY_KIT:PATH={args.game.resolve()}")
    pin.write_text("0" * 64)
    configure("OFF", "ON", f"-DNEMI_FLEDGE_COMMUNITY_KIT:PATH={args.community.resolve()}")
    verify()
    configure("OFF", "OFF", "-DNEMI_FLEDGE_COMMUNITY_KIT=")
    pin.write_text(expected)
    configure("OFF", "ON")
    if args.compile:
        binary = build_host(build, env)
        if args.native:
            from fledge_community_pair import compare
            compare({"fledge": binary, "native": args.native.resolve(strict=True)}, work / "compare", args.mode)

    pin.rename(work / "independent pin")
    shutil.copytree(args.game, game, symlinks=True)
    game.with_suffix(".sha256").write_text(hashlib.sha256((game / "manifest.json").read_bytes()).hexdigest())
    configure("ON", "OFF", "-UNEMI_NATIVE_DIR")
    for bad in ("0" * 64, "x" * 64, expected[:63]):
        pin.write_text(bad)
        configure("ON", "OFF")
    pin.write_text(expected + "\n")
    configure("ON", "ON")
    verify()
    if args.compile:
        build_host(build, env)
        subprocess.run([sys.executable, "-B", ROOT / "tests/tools/fledge_community_host.py",
                        build / "nemi_community_llm_host", "--numeric-mode", args.mode],
                       check=True, env=env, timeout=240)

    # Keep timestamps unchanged to ensure build-time verification really ran.
    saved = manifest.stat()
    manifest.write_bytes(initial + b" ")
    os.utime(manifest, ns=(saved.st_atime_ns, saved.st_mtime_ns))
    verify("distribution manifest mismatch")
    configure("ON", "OFF")
    manifest.write_bytes(initial)
    configure("ON", "ON")
    with (host / "program.c").open("ab") as program:
        program.write(b" ")
    verify("kit file mismatch")
    configure("ON", "OFF")
    shutil.copyfile(args.community / "program.c", host / "program.c")

    # The explicitly trusted kit takes precedence in both directions.
    configure("ON", "OFF", f"-DNEMI_FLEDGE_COMMUNITY_KIT:PATH={game}")
    pin.write_text("0" * 64)
    configure("ON", "ON", f"-DNEMI_FLEDGE_COMMUNITY_KIT:PATH={args.community}")
    configure("ON", "OFF", "-DNEMI_FLEDGE_COMMUNITY_KIT=")
    pin.write_text(expected)
    configure("ON", "OFF", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={game}")
    configure("ON", "ON", "-DNEMI_FLEDGE_HEADLESS_KIT=")
    configure("ON", "OFF", "-DNEMI_FLEDGE_COMMUNITY_HOST=OFF")
    configure("ON", "ON", "-DNEMI_FLEDGE_COMMUNITY_HOST=ON")
    configure("ON", "ON", "-DTEST_CLIENT_LOADER=ON", "-DNEMI_NATIVE_HOT_RELOAD=ON")
    configure("OFF", "OFF", "-DTEST_CLIENT_LOADER=OFF")
    configure("ON", "ON", "-DNEMI_NATIVE_HOT_RELOAD=OFF")
    for flag in ("NEMI_PROTECT_CONTENT", "NEMI_NATIVE_HOT_RELOAD"):
        configure("OFF", "OFF", f"-D{flag}=ON")
        configure("ON", "ON", f"-D{flag}=OFF")
    configure("OFF", "OFF", "-DNEMI_FLEDGE_HEADLESS=OFF")
    configure("ON", "ON", "-DNEMI_FLEDGE_HEADLESS=AUTO")
    pin.rename(work / "saved pin")
    pin.symlink_to(work / "saved pin")
    configure("ON", "OFF")
    pin.rename(work / "linked pin")
    pin.write_text(expected)
    host.rename(work / "saved host")
    host.symlink_to(work / "saved host", target_is_directory=True)
    configure("ON", "OFF")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("community", type=Path)
    parser.add_argument("--arch", choices=("arm64", "x86_64"), required=True)
    parser.add_argument("--mode", choices=("deterministic", "float"), required=True)
    parser.add_argument("--compile", action="store_true", help="build and exercise the selected community executable")
    parser.add_argument("--native", type=Path, help="compare C++ live and replay after compilation")
    options = parser.parse_args()
    if options.native and not options.compile:
        parser.error("--native requires --compile")
    with tempfile.TemporaryDirectory(prefix="community-distribution-") as directory:
        exercise(options, Path(directory).resolve())
    print("Paired community distribution checks passed")
