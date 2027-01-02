"""Configure the production root without a C++ compiler, including cache transitions."""
import json
import os
import re
from pathlib import Path
import subprocess
import sys
import tempfile

from fledge_headless_data import fixture

ROOT = Path(__file__).resolve().parents[2]


def exercise(base, source):
    game, build = base / "local game", base / "build"
    fixture(game)
    env = dict(os.environ, CXX=str(base / "missing-cxx"))
    args = ["cmake", "-S", ROOT, "-B", build, "-DNEMI_HEADLESS_ONLY=ON",
            "-DNEMI_FETCH_TEMPLATES=OFF", "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON",
            "-DNEMI_BUILD_TESTS=OFF", f"-DNEMI_FLEDGE_SOURCE:PATH={source}",
            f"-DNEMI_CONTENT_DIR:PATH={game}", "-DNEMI_PROTECT_CONTENT=OFF",
            "-DNEMI_NATIVE_HOT_RELOAD=OFF", "-DNEMI_FLEDGE_HEADLESS=AUTO"]

    def configure(expected, *extra, diagnostic=None):
        run = subprocess.run([*args, *extra], env=env, text=True, capture_output=True, timeout=180)
        if not expected:
            assert run.returncode and "NEMI_HEADLESS_ONLY" in run.stderr, "expected selection failure"
            if diagnostic:
                assert diagnostic in run.stderr and "packaged clients" in run.stderr, diagnostic
            return
        assert run.returncode == 0, "root configure failed"
        cache = (build / "CMakeCache.txt").read_text()
        assert "CMAKE_CXX_COMPILER:" not in cache
        assert "NEMI_TEMPLATES_DIR" not in (build / "compile_commands.json").read_text()
        commands = json.loads((build / "compile_commands.json").read_text())
        names = sorted(Path(row["file"]).name for row in commands)
        assert names == ["deflate.c", "gpu.c", "jpeg.c", "png.c", "program.c", "stb.c"], names

    configure(True)
    custom = base / "installed games"
    custom.mkdir()
    fixture(custom / "skirmish")
    for mode in ("deterministic", "float"):
        configure(True, "-DNEMI_PORTABLE_PATHS=OFF", f"-DNEMI_NUMERIC_MODE={mode}",
                  f"-DNEMI_TEMPLATES_DIR:PATH={custom}", f"-DNEMI_CONTENT_DIR:PATH={custom}/skirmish")
        # Selecting a different installation must not bypass module checks.
        configure(False, f"-DNEMI_TEMPLATES_DIR:PATH={custom}",
                  f"-DNEMI_NATIVE_DIR:PATH={ROOT}/tests/fledge/pulse/native")
        configure(True, "-UNEMI_NATIVE_DIR")
    configure(True, "-UNEMI_NATIVE_DIR", "-UNEMI_TEMPLATES_DIR")
    configure(False, "-DNEMI_FLEDGE_HEADLESS=OFF")
    configure(False, "-DNEMI_PROTECT_CONTENT=ON")
    configure(False, "-DNEMI_NATIVE_HOT_RELOAD=ON")
    configure(True, "-DNEMI_NUMERIC_MODE=float")
    native = game / "native"
    native.mkdir()
    (native / "CMakeLists.txt").write_text('message(FATAL_ERROR "must not run project CMake")\n')
    configure(False)
    configure(False, "-DNEMI_FLEDGE_HEADLESS=ON")
    configure(True, f"-DNEMI_CONTENT_DIR:PATH={ROOT}/tests/fledge/pulse")

    # Discover the full build's module set so future switches cannot
    # silently bypass validation when C++ is unavailable.
    definition = (ROOT / "CMakeLists.txt").read_text()
    modules = sorted(set(re.findall(r"(?:option|nemi_game_module)\((NEMI_GAME_WITH_\w+)", definition)))
    assert len(modules) >= 16
    for module in modules:
        configure(False, "-UNEMI_GAME_WITH_*", f"-D{module}=OFF", diagnostic=module + "=OFF")
    configure(True, f"-DNEMI_CONTENT_DIR:PATH={ROOT}/tests/fledge/pulse", *(f"-D{module}=ON" for module in modules))

    voxel = ROOT / "games/voxel-sandbox/native"
    if (voxel / "CMakeLists.txt").is_file():
        templates = base / "templates"
        templates.mkdir()
        fixture(templates / "voxel_sandbox")
        args.extend(["-DNEMI_PORTABLE_PATHS=ON", f"-DNEMI_TEMPLATES_DIR:PATH={templates}",
                     f"-DNEMI_NATIVE_DIR:PATH={voxel}", f"-DNEMI_CONTENT_DIR:PATH={templates}/voxel_sandbox"])
        configure(True, "-UNEMI_GAME_WITH_*")
        configure(False, "-DNEMI_GAME_WITH_VOXEL_SYSTEMS=OFF", diagnostic="NEMI_GAME_WITH_VOXEL_SYSTEMS=OFF")
        configure(True, "-DNEMI_GAME_WITH_VOXEL_SYSTEMS=ON", "-DNEMI_NUMERIC_MODE=deterministic")
        subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_factory_check"],
                       env=env, capture_output=True, check=True, timeout=180)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        exercise(Path(work), Path(sys.argv[1]).resolve())
    print("C-only headless root passed")
