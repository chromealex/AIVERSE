"""Run native, Lua and interpreted Fledge Pulse on an existing C++ Makefiles build.

Pass the C++ build directory (NEMI_FLEDGE_HEADLESS=OFF) and pinned Fledge
source checkout. No CMake reconfiguration or engine compilation is needed.
"""
import argparse
import os
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
TEST = ROOT / "tests/livepatch"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("compiler", type=Path)
    args = parser.parse_args()
    build = args.build.resolve()
    compiler = args.compiler.resolve()
    release = compiler / "target/release"
    pin = (ROOT / "engine/fledge/generated/VERSION").read_text().strip()
    if subprocess.check_output([release / "fledge", "--version"], text=True).strip() != pin:
        parser.error("compiler does not match the engine pin")
    if sys.platform not in ("darwin", "linux"):
        parser.error("this native comparison requires macOS or Linux")

    target = build / "CMakeFiles/nemi_headless.dir"
    flags = [x for line in (target / "flags.make").read_text().splitlines()
             if line.startswith(("CXX_DEFINES =", "CXX_INCLUDES =", "CXX_FLAGS ="))
             for x in shlex.split(line.split("=", 1)[1])]
    link = shlex.split((target / "link.txt").read_text())
    libs = link[link.index("nemi_headless") + 1:]
    arch = [x for i, opt in enumerate(flags) if opt == "-arch" for x in flags[i:i+2]]
    include = ["-I", compiler / "include"]
    with tempfile.TemporaryDirectory(dir=build) as temp:
        env = dict(os.environ, TMPDIR=temp)
        work = Path(temp)
        host = work / "pulse.o"
        probe = work / "comparison"

        def run(*cmd):
            subprocess.run(cmd, check=True, env=env, cwd=build)

        # libnemi_fledge and libfledge both own tn_* runtime symbols. Keep
        # the interpreter private, exposing only the public C API and test host.
        run(os.environ.get("CC", "cc"), *arch, "-std=c11", "-O3", "-fPIC", *include,
            "-c", TEST / "fledge_pulse.c", "-o", host)
        if sys.platform == "darwin":
            lib = work / "pulse.dylib"
            options = ["-dynamiclib", "-Wl,-exported_symbol,_pulse_*", "-Wl,-exported_symbol,_fledge_*",
                       "-framework", "Foundation", "-framework", "Security", "-framework", "SystemConfiguration"]
        else:
            lib = work / "pulse.so"
            exports = work / "exports.map"
            exports.write_text("{ global: pulse_*; fledge_*; local: *; };\n")
            options = ["-shared", f"-Wl,--version-script={exports}", "-lpthread", "-ldl", "-lm"]
        run(os.environ.get("CC", "cc"), *arch, host, release / "libfledge.a", *options, "-o", lib)
        run(os.environ.get("CXX", "c++"), *flags, *include, TEST / "fledge_twin.cpp",
            TEST / "generated/PulseModule.cpp", TEST / "relaunch_v2_module.cpp",
            lib, "-o", probe, *libs)
        run(probe, TEST / "twins")


if __name__ == "__main__":
    main()
