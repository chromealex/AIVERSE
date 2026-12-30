"""Configure the actual native registry and AUTO selector in the same project."""
import argparse
from pathlib import Path
import subprocess
import tempfile

from fledge_headless_data import fixture

REPO = Path(__file__).resolve().parents[2]


def exercise(base, source):
    src, game, build = base / "engine", base / "game project", base / "build"
    fixture(game)
    native = game / "native"
    native.mkdir()
    # Only configure targets. No compiler invocation beyond CMake's toolchain probes.
    (src / "engine/game").mkdir(parents=True)
    for name in ("Native.cpp", "NativeRegistry.cpp"):
        (src / "engine/game" / name).write_text("")
    (src / "CMakeLists.txt").write_text("""
cmake_minimum_required(VERSION 3.22)
project(ExplicitNative LANGUAGES C CXX)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(PROJECT_SOURCE_DIR "${ENGINE_ROOT}")
set(NEMI_DESKTOP ON)
set(NEMI_BUILD_HEADLESS ON)
set(NEMI_FLEDGE_COMMUNITY_HOST OFF)
add_library(nemi_game STATIC engine/game/Native.cpp)
include("${PROJECT_SOURCE_DIR}/engine/game/native/Build.cmake")
include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Default.cmake")
nemi_select_headless(selected)
if(selected)
    include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Program.cmake")
else()
    add_executable(nemi_headless engine/game/Native.cpp)
    target_link_libraries(nemi_headless PRIVATE nemi_game)
endif()
if(TEST_OTHER_FACTORY)
    nemi_native_module(ID other VERSION 1 ENTRY create_other SOURCES engine/game/Native.cpp)
endif()
nemi_native_configure()
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/result.txt"
    CONTENT "${selected};$<TARGET_PROPERTY:nemi_headless,LINK_LIBRARIES>")
""")

    def configure(expected, *extra, directory=native, error="NEMI_NATIVE_DIR has no CMakeLists.txt"):
        result = subprocess.run([
            "cmake", "-S", src, "-B", build, f"-DENGINE_ROOT={REPO}", f"-DNEMI_CONTENT_DIR={game}",
            f"-DNEMI_FLEDGE_SOURCE:PATH={source}", f"-DNEMI_NATIVE_DIR:PATH={directory}",
            "-DNEMI_FLEDGE_HEADLESS=AUTO", "-DNEMI_NUMERIC_MODE=deterministic",
            "-DTEST_OTHER_FACTORY=OFF", "-DNEMI_NATIVE_HOT_RELOAD=OFF", "-DNEMI_PROTECT_CONTENT=OFF", *extra,
        ], text=True, capture_output=True, timeout=300)
        if expected == "reject":
            assert result.returncode and error in result.stderr, result.stderr
            return
        assert not result.returncode, result.stderr
        selected, *links = (build / "result.txt").read_text().split(";")
        assert selected == expected, selected
        assert ("nemi_native_modules" in links) == (expected == "OFF"), links
        registry = build / "gen/NativeRegistry.cpp"
        if expected == "OFF":
            assert "create_local" in registry.read_text()
        else:
            assert not registry.exists()

    configure("reject")
    ai = native / "project_ai.fdg"
    ai.write_bytes((REPO / "engine/fledge/project_ai.fdg").read_bytes())
    configure("ON")
    configure("reject", "-DTEST_OTHER_FACTORY=ON", error="conflicts with C++ modules")
    configure("reject", "-DNEMI_FLEDGE_HEADLESS=OFF")
    configure("reject", "-DNEMI_PROTECT_CONTENT=ON")
    configure("reject", "-DNEMI_NATIVE_HOT_RELOAD=ON")
    configure("reject", f"-DNEMI_FLEDGE_SOURCE:PATH={base / 'absent'}")
    other = base / "other"
    other.mkdir()
    (other / ai.name).write_bytes(ai.read_bytes())
    configure("reject", directory=other)
    second = game / "maps/b.json"
    original = second.read_bytes()
    second.write_text('{"scripts":["foreign.lua"]}')
    configure("reject")
    second.write_bytes(original)
    installer = native / "project_native.fdg"
    pulse = REPO / "tests/fledge/pulse"
    installer.write_bytes((pulse / "native/project_native.fdg").read_bytes())
    (game / "my rules.json").write_bytes((pulse / "rules.json").read_bytes())
    configure("ON", "-DNEMI_NUMERIC_MODE=float")
    subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_data_check"],
                   check=True, capture_output=True, timeout=300)
    ai.rename(base / ai.name)
    configure("ON")
    # An unregistered C++ source must not disappear behind the Fledge host.
    (native / "local.cpp").write_text("")
    configure("reject")
    (native / "CMakeLists.txt").write_text(
        "nemi_native_module(ID local VERSION 1 ENTRY create_local SOURCES local.cpp)\n")
    configure("OFF")
    (native / "local.cpp").rename(base / "local.cpp")
    (native / "CMakeLists.txt").rename(base / "local.cmake")
    configure("ON")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    with tempfile.TemporaryDirectory() as work:
        exercise(Path(work), parser.parse_args().source.resolve(strict=True))
    print("Explicit native directory and C++ registry checks passed")
