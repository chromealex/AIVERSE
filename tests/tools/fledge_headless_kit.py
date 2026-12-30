"""Check compiler-free headless AUTO selection with a real standalone kit."""
import argparse
import os
from pathlib import Path
import subprocess
import sys
import tempfile


FIXTURE = Path(__file__).resolve().with_name("fledge_headless_targets")
ROOT = FIXTURE.parents[2]


def exercise(kit, mode, arch, work):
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

    def configure(expected, *options):
        # The fixture checks the target sources and native links as well as selection.
        command = ["cmake", "-S", str(FIXTURE), "-B", str(build), f"-DEXPECT={expected}", *options]
        result = subprocess.run(command, env=env, text=True, capture_output=True, timeout=120)
        if result.returncode:
            keys = ", ".join(option.split("=", 1)[0] for option in options)
            raise AssertionError(f"Expected {expected} after {keys}\n{result.stdout}\n{result.stderr}")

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

    # Start with AUTO's uncached default. Every subsequent invocation uses
    # the very same build directory and changes only the option under test.
    configure("ON", f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}", "-DNEMI_CONTENT_DIR=templates/skirmish",
              f"-DNEMI_NUMERIC_MODE={mode}", f"-D{processor}={arch}", *settings)
    for option, blocked, restored in (
        ("NEMI_CONTENT_DIR", ROOT / "tests/fledge/pulse", "templates/skirmish"),
        ("NEMI_NATIVE_DIR", ROOT / "examples/native/strategy", ""),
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("kit", type=Path)
    parser.add_argument("--mode", choices=("deterministic", "float"), required=True)
    parser.add_argument("--arch", choices=("arm64", "x86_64"), required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="headless-kit-") as directory:
        exercise(args.kit.resolve(), args.mode, args.arch, Path(directory))


if __name__ == "__main__":
    main()
