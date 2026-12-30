"""Automatic deterministic lab selection and stale-input rejection."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

from fledge_headless_binding import LAB


def test_auto(base, compiler):
    repo = LAB.parents[3]
    build = base / "selection"
    for mode, expected in (("deterministic", "ON"), ("float", "OFF")):
        subprocess.run(["cmake", "-S", repo / "tests/tools/fledge_headless_targets",
                        "-B", build, f"-DNEMI_CONTENT_DIR={LAB}", "-DEXPECT=TRACK",
                        f"-DNEMI_FLEDGE_SOURCE={compiler}", f"-DNEMI_NUMERIC_MODE={mode}"],
                       check=True, stdout=subprocess.DEVNULL)
        assert (build / "selection.txt").read_text() == expected, mode
    root = base / "copy"
    shutil.copytree(LAB, root)

    def verify(expected):
        p = subprocess.run([sys.executable, "-B", "-m", "tools.fledge.headless_data", root,
                            "--bound", "--lab", "--check"], cwd=repo, capture_output=True)
        assert p.returncode == expected, p.stderr
        if expected:
            assert b"Project inputs changed" in p.stderr

    verify(0)
    for name in ("scripts/fire.lua", "scripts/lib/grid.lua", "rules.json"):
        path = root / name
        original = path.read_bytes()
        if name == "rules.json":
            path.write_bytes(original.replace(b"scripts/fire.lua", b"scripts/bounty.lua"))
        else:
            path.write_bytes(original + b"\n-- changed")
        verify(1)
        path.write_bytes(original)
    for eol in (b"\n", b"\r\n"):
        for path in (root / "scripts").rglob("*.lua"):
            path.write_bytes(path.read_bytes().replace(b"\r\n", b"\n").replace(b"\n", eol))
        verify(0)
    (root / "scripts/extra.lua").write_text("-- extra")
    verify(1)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        test_auto(Path(temp), sys.argv[1])
    print("lua_lab AUTO selection and stale inputs OK")
