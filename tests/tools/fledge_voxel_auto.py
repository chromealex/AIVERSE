"""Check explicit voxel_sandbox AUTO admission, including the full native build."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[2]
HOST = Path("games/voxel-sandbox/native")
SELECTOR = Path("apps/headless/fledge")
SCRIPT = r"""
cmake_minimum_required(VERSION 3.22)
set(PROJECT_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}")
include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Default.cmake")
set(NEMI_DESKTOP ON)
set(NEMI_PORTABLE_PATHS ON)
set(NEMI_FLEDGE_SOURCE compiler)
set(CMAKE_C_COMPILER_ID Clang)
set(NEMI_TEMPLATES_DIR templates)
set(NEMI_CONTENT_DIR templates/voxel_sandbox)
set(NEMI_NATIVE_DIR "${PROJECT_SOURCE_DIR}/games/voxel-sandbox/native")
set(_native_dir "${NEMI_NATIVE_DIR}")
set(NEMI_GAME_WITH_VOXEL_SYSTEMS ON)
function(check expected)
    nemi_headless_default(selected factory)
    if(NOT selected STREQUAL expected OR (selected AND NOT factory STREQUAL "sample"))
        message(FATAL_ERROR "Unexpected admission: ${selected} / ${factory}, expected ${expected}")
    endif()
endfunction()
foreach(NEMI_NUMERIC_MODE deterministic float)
    check("${EXPECTED}")
endforeach()
set(NEMI_NUMERIC_MODE deterministic)
set(NEMI_GAME_WITH_VOXEL_SYSTEMS OFF)
check(OFF)
set(NEMI_GAME_WITH_VOXEL_SYSTEMS ON)
set(NEMI_FLEDGE_RULES other)
check(OFF)
unset(NEMI_FLEDGE_RULES)
set(NEMI_NATIVE_HOT_RELOAD ON)
check(OFF)
unset(NEMI_NATIVE_HOT_RELOAD)
set(NEMI_CONTENT_DIR templates/skirmish)
check(OFF)
set(NEMI_CONTENT_DIR "${PROJECT_SOURCE_DIR}/games/voxel-sandbox")
check(OFF)
set(NEMI_CONTENT_DIR "${PROJECT_SOURCE_DIR}/copy")
set(NEMI_NATIVE_DIR "${NEMI_CONTENT_DIR}/native")
set(_native_dir "${NEMI_NATIVE_DIR}")
check(OFF)
"""


def cmake(*args, reject=False):
    p = subprocess.run(["cmake", *args], capture_output=True, timeout=360)
    if reject:
        assert p.returncode and b"Sample factory changed" in p.stderr
    elif p.returncode:
        raise SystemExit("Voxel CMake check failed: " + str(args[0]).split("=")[0])


def fixture(root):
    folder = root / SELECTOR
    folder.mkdir(parents=True)
    for name in ("Default.cmake", "Runtime.cmake"):
        shutil.copyfile(ROOT / SELECTOR / name, folder / name)
    native = root / HOST
    shutil.copytree(ROOT / HOST, native)
    shutil.copytree(native, root / "copy/native")
    script = root / "check.cmake"
    script.write_text(SCRIPT)

    def verify(expected):
        cmake("-DEXPECTED=" + expected, "-P", script)
        cmake(f"-DSAMPLE_NATIVE={native}", "-P", folder / "Default.cmake", reject=expected == "OFF")

    verify("ON")
    source = native / "VoxelGame.cpp"
    original = source.read_bytes()
    timestamp = source.stat().st_mtime_ns
    source.write_bytes(original.replace(b"VoxelGame", b"VoxelGone", 1))
    os.utime(source, ns=(timestamp, timestamp))
    verify("OFF")
    source.write_bytes(original)
    verify("ON")
    view = native / "view/VoxelView.h"
    data = view.read_bytes()
    view.write_bytes(data + b"// changed")
    verify("OFF")
    view.write_bytes(data)
    verify("ON")
    (native / "project_ai.fdg").touch()
    verify("OFF")


def full(build, checkout, templates):
    for mode in ("AUTO", "OFF"):
        out = build / mode
        cmake("-G", "Unix Makefiles", "-S", ROOT, "-B", out, "-DCMAKE_BUILD_TYPE=Release",
              "-DNEMI_BUILD_TESTS=ON", "-DNEMI_PORTABLE_PATHS=ON", f"-DNEMI_NATIVE_DIR={ROOT / HOST}",
              f"-DNEMI_TEMPLATES_DIR={templates}", f"-DNEMI_CONTENT_DIR={templates / 'voxel_sandbox'}",
              f"-DNEMI_FLEDGE_SOURCE={checkout}", f"-DNEMI_FLEDGE_HEADLESS={mode}")
        link = (out / "CMakeFiles/nemi_headless.dir/link.txt").read_text()
        assert ("program.c.o" in link) == (mode == "AUTO")
        for marker in ("main.cpp.o", "libnemi_voxelgame_core.a", "libnemi_game.a"):
            assert (marker in link) == (mode == "OFF"), marker
        for marker in ("libnemi_voxelgame.a", "libnemi_net.a", "VoxelSession.cpp.o"):
            assert marker not in link, marker
        # The native session consumer must still receive both simulation and transport.
        targets = out / "games/voxel-sandbox/CMakeFiles"
        core = (targets / "nemi_voxelgame_core.dir/link.txt").read_text()
        complete = (targets / "nemi_voxelgame.dir/link.txt").read_text()
        assert "VoxelGame.cpp.o" in core and "VoxelSession.cpp.o" not in core
        assert "VoxelGame.cpp.o" in complete and "VoxelSession.cpp.o" in complete
        session = (targets / "nemi_voxel_game_tests.dir/link.txt").read_text()
        for marker in ("libnemi_voxelgame.a", "libnemi_net.a"):
            assert marker in session, marker
        if mode == "AUTO":
            cmake("--build", out, "--target", "nemi_headless_factory_check")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("work", type=Path, help="empty fixture directory on the build volume")
    parser.add_argument("--full", nargs=2, metavar=("CHECKOUT", "TEMPLATES"), type=Path)
    args = parser.parse_args()
    work = args.work.resolve()
    fixture(work)
    if args.full:
        full(work, *(p.resolve() for p in args.full))
    print("Explicit voxel host checks passed.")
