"""Configure the production root without a C++ compiler, including cache transitions."""
import json
import os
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

    def configure(expected, *extra):
        run = subprocess.run([*args, *extra], env=env, text=True, capture_output=True, timeout=180)
        if not expected:
            assert run.returncode and "NEMI_HEADLESS_ONLY" in run.stderr, "expected selection failure"
            return
        assert run.returncode == 0, "root configure failed"
        cache = (build / "CMakeCache.txt").read_text()
        assert "CMAKE_CXX_COMPILER:" not in cache
        commands = json.loads((build / "compile_commands.json").read_text())
        names = sorted(Path(row["file"]).name for row in commands)
        assert names == ["deflate.c", "gpu.c", "jpeg.c", "png.c", "program.c", "stb.c"], names

    configure(True)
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


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        exercise(Path(work), Path(sys.argv[1]).resolve())
    print("C-only headless root passed")
