"""Configure the actual voxel subdirectory and inspect its make rules without building."""
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]

PROJECT = r"""
cmake_minimum_required(VERSION 3.21)
project(VoxelSelection LANGUAGES C CXX)
enable_testing()
set(PROJECT_SOURCE_DIR "${ROOT}")
set(NEMI_DESKTOP ON)
set(NEMI_BUILD_SERVER ON)
set(NEMI_BUILD_TESTS ON)
set(NEMI_GAME_WITH_VOXEL_SYSTEMS ON)
set(NEMI_TEMPLATES_DIR "${CMAKE_SOURCE_DIR}/templates")
set(NEMI_CONTENT_DIR "${NEMI_TEMPLATES_DIR}/skirmish")
set(NEMI_FLEDGE_SOURCE "${CMAKE_SOURCE_DIR}/compiler")
foreach(part world light mesh gen ticks nav replication)
    add_library(NEMI::lib_voxel_${part} INTERFACE IMPORTED)
endforeach()
add_library(nemi_game INTERFACE)
include("${ROOT}/apps/server/fledge/Default.cmake")
nemi_select_network(_standalone_network)
if(_standalone_network)
    # The independent community host can include Standalone in a function first.
    function(prime)
        include("${ROOT}/apps/headless/fledge/Standalone.cmake")
    endfunction()
    prime()
    include("${ROOT}/apps/server/fledge/Programs.cmake")
    if(NOT _work OR NOT TARGET nemi_battle)
        message(FATAL_ERROR "Parent standalone configuration missing")
    endif()
    set(_script_args --rules unrelated)
endif()
add_subdirectory("${ROOT}/games/voxel-sandbox/native" games/voxel-sandbox)
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/server.txt"
     CONTENT "$<TARGET_PROPERTY:nemi_voxel_server,SOURCES>\n$<TARGET_PROPERTY:nemi_voxel_server,LINK_LIBRARIES>")
"""


def check(folder):
    (folder / "CMakeLists.txt").write_text(PROJECT)
    game = folder / "templates/skirmish/game.json"
    game.parent.mkdir(parents=True)
    game.write_text("{}")
    compiler = folder / "compiler"
    (compiler / "vendor").mkdir(parents=True)
    (compiler / "std/lib").mkdir(parents=True)
    for codec in ("jpeg", "png", "stb", "deflate"):
        (compiler / f"std/lib/{codec}.c").touch()
    pin = (ROOT / "engine/fledge/generated/VERSION").read_text().splitlines()[0]
    exe = compiler / "target/release/fledge"
    exe.parent.mkdir(parents=True)
    exe.write_text('#!/bin/sh\n[ "$1" = --version ] || exit 1\necho ' + shlex.quote(pin) + '\n')
    exe.chmod(0o700)
    build = folder / "build"
    sub = build / "games/voxel-sandbox"
    cases = [("OFF", "deterministic", False, ""), ("ON", "deterministic", True, ""),
             ("AUTO", "deterministic", True, ""), ("AUTO", "float", False, "")]
    if sys.platform == "darwin":
        cases += [("AUTO", "deterministic", True, "arm64;x86_64"),
                  ("AUTO", "deterministic", True, "x86_64;arm64"),
                  ("OFF", "deterministic", False, "x86_64;arm64"),
                  ("AUTO", "float", False, "x86_64;arm64")]
    for mode, numeric, standalone, arches in cases:
        result = subprocess.run(["cmake", "-G", "Unix Makefiles", "-S", folder, "-B", build,
                                 f"-DROOT={ROOT}", f"-DPython3_EXECUTABLE={sys.executable}",
                                 f"-DCMAKE_OSX_ARCHITECTURES={arches}",
                                 f"-DNEMI_FLEDGE_NETWORK={mode}", f"-DNEMI_NUMERIC_MODE={numeric}"],
                                capture_output=True)
        if result.returncode:
            raise SystemExit(f"CMake configuration failed for {mode} {numeric}")
        target = (build / "server.txt").read_text()
        assert ("nemi_voxelgame" in target) != standalone
        assert ("apps/server.cpp" in target) != standalone
        assert ("voxel_server.c" in target) == standalone
        tests = (sub / "CTestTestfile.cmake").read_text()
        line = next(s for s in tests.splitlines() if s.startswith("add_test") and "voxel_server" in s and "--ticks" in s)
        assert all(arg in line for arg in ("nemi_voxel_server", "--project", "voxel_sandbox",
                                           "--ticks", "100", "--loopback", "--port", "27290"))
        assert ("fledge_voxel_live" in tests) == standalone
        universal = standalone and bool(arches)
        assert ("fledge_voxel_universal" in tests) == universal
        assert ("fledge_network_universal" in (build / "CTestTestfile.cmake").read_text()) == universal
        if universal:
            for app in ("server", "netbot", "battle", "voxel_server"):
                base = sub if app == "voxel_server" else build
                make = (base / f"CMakeFiles/nemi_{app}.dir/build.make").read_text()
                for cpu in ("arm64", "x86_64"):
                    assert f"--target-arch {cpu} " in make and f"/{cpu}/{app}.pending.c" in make
        if standalone:
            make = (sub / "CMakeFiles/nemi_voxel_server.dir/build.make").read_text()
            for source in ("SocketHost.c", "NativeCall.c", "AppleCalls.c"):
                assert "engine/system/fledge/" + source in target
            for dep in ("games/voxel-sandbox/apps/fledge/server.fdg", "engine/fledge/game/voxel_server.fdg",
                        "engine/fledge/game/voxel_session.fdg", "engine/system/fledge/net_ways.fdg",
                        "engine/fledge/generated/VERSION", "tools/fledge/build_battle.py"):
                assert dep in make, dep
            assert "--app voxel-server --release" in make and "--emit-c-only" in make
            assert "--rules" not in make and "--server-extensions" not in make
        print("voxel_server", mode, numeric, "Fledge" if standalone else "native")


if __name__ == "__main__":
    if sys.platform not in ("darwin", "linux"):
        raise SystemExit("Requires a Linux or macOS network host")
    with tempfile.TemporaryDirectory(prefix="voxel-target-") as work:
        check(Path(work).resolve())
