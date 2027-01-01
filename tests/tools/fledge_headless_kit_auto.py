"""Check compiler-free headless AUTO selection with a real standalone kit."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile


FIXTURE = Path(__file__).resolve().with_name("fledge_headless_targets")
ROOT = FIXTURE.parents[2]


def exercise(kit, mode, arch, work, pulse=None, lab=False, community=False, runtime=None):
    for name in ("program.c", "manifest.json"):
        if not (kit / name).is_file():
            raise AssertionError(f"Missing kit file {name}")
    for name in ("std/lib", "vendor"):
        if not (kit / name).is_dir():
            raise AssertionError(f"Missing kit directory {name}")

    env = os.environ.copy()
    for name in ("FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE", "NEMI_FLEDGE_HEADLESS_KIT"):
        env.pop(name, None)
    build = work / "same cache"

    interpreter = []
    if runtime:
        # Provision just the two runtime inputs. No compiler, source tree
        # or provider from the producer is used for the selection checks.
        provisioned = work / "runtime only"
        files = ("include/fledge.h", "target/release/libfledge.a")
        for name in files:
            (provisioned / name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(runtime / name, provisioned / name)
        interpreter = ["-DNEMI_FLEDGE_INTERPRETER=ON", f"-DNEMI_FLEDGE_INTERPRETER_RUNTIME={provisioned}"]

    def configure(expected, *options):
        # The fixture checks the target sources and native links as well as selection.
        command = ["cmake", "-S", str(FIXTURE), "-B", str(build), f"-DEXPECT={expected}", *interpreter, *options]
        result = subprocess.run(command, env=env, text=True, capture_output=True, timeout=120)
        if result.returncode:
            keys = ", ".join(option.split("=", 1)[0] for option in options)
            raise AssertionError(f"Expected {expected} after {keys}\n{result.stdout}\n{result.stderr}")

    def check_runtime():
        if not runtime:
            return

        def refused(message):
            checked = subprocess.run(["cmake", "--build", build, "--target", "nemi_script"],
                                     env=env, text=True, capture_output=True, timeout=120)
            if not checked.returncode or message not in checked.stdout + checked.stderr:
                raise AssertionError("nemi_script did not reject stale interpreter inputs")

        configure("OFF", "-DNEMI_FLEDGE_INTERPRETER_RUNTIME=")
        configure("OFF", "-DNEMI_FLEDGE_INTERPRETER_RUNTIME=", "-DNEMI_FLEDGE_INTERPRETER=OFF")
        configure("ON")
        for name in files:
            path = provisioned / name
            saved = path.stat()
            with path.open("ab") as stream:
                stream.write(b"x")
            os.utime(path, ns=(saved.st_atime_ns, saved.st_mtime_ns))
            refused("stale or incompatible interpreter")
            configure("OFF")
            with path.open("rb+") as stream:
                stream.truncate(saved.st_size)
            configure("ON")

        # Whitespace leaves the decoded manifest intact. Only the original
        # manifest pin can catch this swap without another configure run.
        configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={copy}")
        manifest = copy / "manifest.json"
        saved = manifest.stat()
        with manifest.open("ab") as stream:
            stream.write(b" ")
        os.utime(manifest, ns=(saved.st_atime_ns, saved.st_mtime_ns))
        refused("distribution manifest mismatch")
        configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}")

    # Change only a private copy. A stale input after configuration must
    # fail the actual target before compiling any of the executable sources.
    copy = work / "stale kit"
    if runtime or not (pulse or lab or community):
        shutil.copytree(kit, copy)

    other_mode = "float" if mode == "deterministic" else "deterministic"
    other_arch = "arm64" if arch == "x86_64" else "x86_64"
    if sys.platform == "darwin":
        processor = "CMAKE_OSX_ARCHITECTURES"
        settings = []
    else:
        # project() derives the processor from the host, overriding a cache
        # entry. Exercise the selection branch after project(), without a
        # cross toolchain or compiling the kit for a foreign architecture.
        processor = "TEST_PROCESSOR"
        override = work / "processor.cmake"
        override.write_text('set(CMAKE_SYSTEM_PROCESSOR "${TEST_PROCESSOR}")\n', encoding="utf-8")
        settings = [f"-DCMAKE_PROJECT_HeadlessSelection_INCLUDE={override}"]

    if community:
        def host(expected, *options):
            configure("OFF", f"-DEXPECT_COMMUNITY={expected}", *options)
        host("ON", f"-DNEMI_FLEDGE_COMMUNITY_KIT:PATH={kit}", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}",
             f"-DNEMI_NUMERIC_MODE={mode}", f"-D{processor}={arch}", "-DNEMI_FLEDGE_COMMUNITY_HOST=ON", *settings)
        host("ON", "-DNEMI_NATIVE_HOT_RELOAD=ON", "-DTEST_CLIENT_LOADER=ON")
        host("OFF", "-DNEMI_PROTECT_CONTENT=ON")
        host("ON", "-DNEMI_PROTECT_CONTENT=OFF")
        host("OFF", "-DTEST_CLIENT_LOADER=OFF")
        host("ON", "-DNEMI_NATIVE_HOT_RELOAD=OFF")
        for option, blocked, restored in (
            ("NEMI_PROTECT_CONTENT", "ON", "OFF"), ("NEMI_NATIVE_HOT_RELOAD", "ON", "OFF"),
            ("NEMI_FLEDGE_HEADLESS", "OFF", "AUTO"), ("NEMI_FLEDGE_COMMUNITY_HOST", "OFF", "ON"),
            ("NEMI_NUMERIC_MODE", other_mode, mode), (processor, other_arch, arch),
        ):
            host("OFF", f"-D{option}={blocked}")
            host("ON", f"-D{option}={restored}")
        return

    if lab:
        from fledge_legacy_lab import materialize
        project = materialize(work / "legacy_lab")
        rules = work / "rules.fdg"
        shutil.copyfile(ROOT / "tests/fledge/rules/lab_rules.fdg", rules)
        configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}", f"-DNEMI_CONTENT_DIR={project}",
                  f"-DNEMI_NUMERIC_MODE={mode}", f"-D{processor}={arch}",
                  f"-DNEMI_FLEDGE_RULES:FILEPATH={rules}", *settings)
        check_runtime()
        configure("OFF", "-DNEMI_FLEDGE_RULES=")
        configure("ON", f"-DNEMI_FLEDGE_RULES:FILEPATH={rules}")
        for path in (rules, project / "scripts/lib/grid.lua"):
            saved = path.stat()
            original = path.read_bytes()
            path.write_bytes(original + b" ")
            os.utime(path, ns=(saved.st_atime_ns, saved.st_mtime_ns))
            checked = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_kit_check"],
                                     env=env, text=True, capture_output=True, timeout=120)
            if not checked.returncode or "incompatible rules" not in checked.stdout + checked.stderr:
                raise AssertionError("stale project binding passed the kit check")
            configure("OFF")
            path.write_bytes(original)
            configure("ON")
        return

    if pulse:
        project = ROOT / "tests/fledge/pulse"
        configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}", f"-DNEMI_CONTENT_DIR={project}",
                  f"-DNEMI_NUMERIC_MODE={mode}", f"-D{processor}={arch}",
                  f"-DNEMI_TEST_PULSE_V2={pulse - 1}", *settings)
        check_runtime()
        configure("OFF", f"-DNEMI_TEST_PULSE_V2={2 - pulse}")
        configure("ON", f"-DNEMI_TEST_PULSE_V2={pulse - 1}", f"-DNEMI_NATIVE_DIR={project / 'native'}")
        configure("OFF", "-DNEMI_CONTENT_DIR=templates/skirmish", "-DNEMI_NATIVE_DIR=")
        configure("ON", f"-DNEMI_CONTENT_DIR={project}")
        return

    # Start with AUTO's uncached default. Every subsequent invocation uses
    # the very same build directory and changes only the option under test.
    configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}", "-DNEMI_CONTENT_DIR=templates/skirmish",
              f"-DNEMI_NUMERIC_MODE={mode}", f"-D{processor}={arch}", *settings)
    check_runtime()
    # Exercise the explicit kit even in a source distribution which also
    # supplies a generic kit. A configured checkout disables discovery.
    configure("ON", f"-DNEMI_FLEDGE_SOURCE:PATH={work / 'missing checkout'}")
    # The generic kit understands direct registrations without a compiler
    # or the Git history used by the separate legacy binding test.
    lab_root = ROOT / "tests/checksums/games/lua_lab"
    for project in (lab_root, lab_root / "bench"):
        configure("ON", f"-DNEMI_CONTENT_DIR={project}")
    configure("ON", "-DNEMI_CONTENT_DIR=templates/skirmish")
    for name in ("strategy", "libraries"):
        configure("ON", f"-DNEMI_NATIVE_DIR={ROOT / 'examples/native' / name}")
        configure("OFF", "-DNEMI_CONTENT_DIR=other/skirmish")
        configure("ON", "-DNEMI_CONTENT_DIR=templates/skirmish")
    configure("ON", "-DNEMI_NATIVE_DIR=")
    for option, blocked, restored in (
        ("NEMI_CONTENT_DIR", ROOT / "tests/fledge/pulse", "templates/skirmish"),
        ("NEMI_NATIVE_DIR", ROOT / "examples/native/world_processes/planet-demo/native", ""),
        ("NEMI_FLEDGE_RULES", ROOT / "tests/fledge/rules/lab_rules.fdg", ""),
        ("NEMI_FLEDGE_RULES_MAP", "maps/a.json", ""),
        ("NEMI_PROTECTED_KEY", "fixture", ""),
        ("NEMI_PROTECT_CONTENT", "ON", "OFF"),
        ("NEMI_PROTECT_SERVER_URL", "https://example.invalid", ""),
        ("NEMI_NATIVE_HOT_RELOAD", "ON", "OFF"),
        ("NEMI_FLEDGE_HEADLESS", "OFF", "AUTO"),
        (processor, other_arch, arch),
        ("NEMI_NUMERIC_MODE", other_mode, mode),
        ("NEMI_FLEDGE_HEADLESS_KIT", "", kit),
    ):
        configure("OFF", f"-D{option}={blocked}")
        configure("ON", f"-D{option}={restored}")

    configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={copy}")
    codec = copy / "std/lib/png.c"
    saved = codec.stat()
    with codec.open("ab") as output:
        output.write(b"\n/* changed */\n")
    os.utime(codec, ns=(saved.st_atime_ns, saved.st_mtime_ns))
    checked = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless"],
                             env=env, text=True, capture_output=True, timeout=120)
    if not checked.returncode or "kit file mismatch" not in checked.stdout + checked.stderr:
        raise AssertionError("the headless target did not reject a stale kit")
    configure("OFF")
    configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("kit", type=Path)
    parser.add_argument("--mode", choices=("deterministic", "float"), required=True)
    parser.add_argument("--arch", choices=("arm64", "x86_64"), required=True)
    parser.add_argument("--pulse", type=int, choices=(1, 2))
    parser.add_argument("--lab", action="store_true")
    parser.add_argument("--community", action="store_true")
    parser.add_argument("--interpreter-runtime", type=Path)
    args = parser.parse_args()
    if args.interpreter_runtime and args.community:
        parser.error("interpreter kits require headless")
    with tempfile.TemporaryDirectory(prefix="headless-kit-") as directory:
        exercise(args.kit.resolve(), args.mode, args.arch, Path(directory), args.pulse, args.lab, args.community,
                 args.interpreter_runtime)


if __name__ == "__main__":
    main()
