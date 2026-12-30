"""AUTO must recognize copied simulations, including their imported helpers."""
from pathlib import Path
import os
import shutil
import subprocess
import sys
import tempfile


def exercise(base, compiler, templates):
    repo = Path(__file__).resolve().parents[2]
    build = base / "selection"

    def configure(expected, mode="deterministic"):
        subprocess.run(["cmake", "-S", repo / "tests/tools/fledge_headless_targets",
                        "-B", build, "-DEXPECT=TRACK", f"-DNEMI_CONTENT_DIR={project}",
                        f"-DNEMI_FLEDGE_SOURCE={compiler}", f"-DNEMI_NUMERIC_MODE={mode}"],
                       check=True, stdout=subprocess.DEVNULL)
        assert (build / "selection.txt").read_text() == expected, (name, mode, expected)

    def verify(ok):
        result = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_data_check"],
                                capture_output=True)
        assert (result.returncode == 0) == ok, name
        if not ok:
            assert b"Project inputs changed" in result.stderr

    for name in ("boss_arena", "extraction", "perk_arena", "scripted"):
        project = base / ("custom " + name)
        src = templates / name
        project.mkdir()
        for item in ("game.json", "rules.json"):
            shutil.copyfile(src / item, project / item)
        for folder in ("scripts", "maps"):
            shutil.copytree(src / folder, project / folder)
        configure("ON")
        configure("ON", "float")
        verify(True)

    helper = project / "scripts/lib/util.lua"
    original = helper.read_bytes()
    stamp = helper.stat()
    helper.write_bytes(original + b"\n-- edit")
    os.utime(helper, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify(False)
    configure("OFF")
    helper.write_bytes(original)
    configure("ON")
    # Views never enter Script.cpp's simulation list.
    (project / "scripts/view/notices.lua").write_text("-- changed view")
    configure("ON")
    extra = project / "maps/other.json"
    extra.write_text('{"scripts":["scripts/view/notices.lua"]}')
    configure("OFF")
    extra.write_text("{}")
    rules = project / "rules.json"
    raw = rules.read_bytes()
    rules.write_bytes(raw.replace(b"scripts/rules.lua", b"scripts/abilities.lua"))
    configure("OFF")
    rules.write_bytes(raw)
    configure("ON")
    (project / "native").mkdir()
    (project / "native/CMakeLists.txt").write_text("# custom factory")
    configure("OFF")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        exercise(Path(temp), sys.argv[1], Path(sys.argv[2]))
    print("Copied catalog registrations, map dependencies and build recheck OK")
