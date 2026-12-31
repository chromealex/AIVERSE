"""Use the same CMake cache for renamed, restored and edited sample projects."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from fledge_headless_examples import check

ROOT = Path(__file__).resolve().parents[2]
PROJECTS = ["demos/" + name for name in ("campaign-encounter", "fog-memory", "order-upgrade", "selection-targeting")]
PROJECTS += ["examples/genres/rts/" + name for name in (
    "action-rpg", "city-builder", "colony", "idle", "moba", "survival", "survivors", "tower-defense")]
PROJECTS += ["examples/native/" + name for name in (
    "mechanics520", "universal_ai", "universal_ai_director", "universal_ai_gather")]


def exercise(d, source, runners):
    build = d / "build"
    fixture = Path(__file__).with_name("fledge_headless_targets")

    def configure(expected, directory, explicit=False, *options):
        cmd = ["cmake", "-S", fixture, "-B", build, "-DEXPECT=TRACK", f"-DNEMI_CONTENT_DIR={directory}",
               f"-DNEMI_NATIVE_DIR={directory / 'native' if explicit else ''}",
               f"-DNEMI_FLEDGE_SOURCE={source}", *options]
        subprocess.run(cmd, check=True, stdout=subprocess.DEVNULL, timeout=90)
        actual = (build / "selection.txt").read_text()
        assert actual == expected, (directory.name, expected, actual)

    def verify(target, error=None):
        p = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_"+target+"_check"],
                           capture_output=True, timeout=90)
        if error is None:
            assert p.returncode == 0, target
        else:
            assert p.returncode and error in p.stderr, target

    for i, project in enumerate(PROJECTS):
        copy = d / f"game {i}"
        shutil.copytree(ROOT / project, copy)
        configure("ON", copy, i % 2 == 0)
        if runners:
            saves = d / f"saves{i}"
            saves.mkdir()
            check(runners, copy.name, "", None, saves, root=d)
        print(project, "selected", flush=True)
    verify("factory")
    verify("data")
    native = copy / "native"
    for path, target, reason in ((native / "CommunityStory.h", "factory", b"Sample factory changed"),
                                 (copy / "rules.json", "data", b"Project inputs changed")):
        old, st = path.read_bytes(), path.stat()
        path.write_bytes(old + b" " if target == "factory" else old.replace(b"ai_gather_lab", b"ai_waypoints"))
        os.utime(path, ns=(st.st_atime_ns, st.st_mtime_ns))
        verify(target, reason)
        configure("OFF", copy)
        path.write_bytes(old)
        configure("ON", copy, True)
    configure("OFF", copy, True, "-DNEMI_NATIVE_HOT_RELOAD=ON")
    configure("ON", copy, False, "-DNEMI_NATIVE_HOT_RELOAD=OFF", "-DNEMI_NUMERIC_MODE=float")
    (native / "extra.h").write_text("extra")
    configure("OFF", copy)
    (native / "extra.h").rename(copy / "extra.h")
    configure("ON", copy)
    (native / "CommunityStory.h").rename(copy / "original.h")
    (native / "CommunityStory.h").symlink_to(copy / "original.h")
    configure("OFF", copy)
    configure("OFF", d / "game 1", False, f"-DNEMI_NATIVE_DIR={d / 'game 2/native'}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("--compare", type=Path, nargs=2)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        exercise(Path(work), args.source.resolve(), [p.resolve() for p in args.compare or []])
