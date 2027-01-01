"""Recognize Wizard data through the same Fledge binding used at match start."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.headless_data import inputs


def exercise(folder, checkout, templates):
    project, build = folder / "wizard example", folder / "build"
    scripts = project / "scripts/wizard"
    scripts.mkdir(parents=True)
    kit = ROOT / "tools/wizard/kit/scripts/wizard"
    for file in ("meta_bonus.lua", "tutorial.lua"):
        # Simulate both line endings, even on a checkout using autocrlf.
        text = (kit / file).read_text(encoding="utf-8")
        (scripts / file).write_bytes((text if file == "meta_bonus.lua" else text.replace("\n", "\r\n")).encode())
    bonus = "scripts/wizard/meta_bonus.lua"
    tutorial = "scripts/wizard/tutorial.lua"
    raid = "scripts/raid.lua"
    shutil.copyfile(templates / "extraction" / raid, project / raid)
    (scripts / "meta_config.lua").write_text('return {player=1,upgrades={{id="start",resource="gold",amount=50}}}')
    steps = scripts / "tutorial_steps.lua"
    steps.write_text('return {player=1,mode="hard",skippable=true,dim=true,always={"stop"},'
                     'steps={{id="hello",text="tut.hello",done={next=true}}}}')
    maps = [[], [bonus], [tutorial], [raid, bonus, tutorial]]
    (project / "game.json").write_text(json.dumps({"maps": [{"file": f"{i}.json"} for i in range(len(maps))]}))
    (project / "rules.json").write_text("{}")
    for i, row in enumerate(maps):
        (project / f"{i}.json").write_text(json.dumps({"scripts": row}))

    def configure(expected, mode="deterministic"):
        before = time.monotonic()
        subprocess.run(["cmake", "-S", ROOT / "tests/tools/fledge_headless_targets",
                        "-B", build, "-DEXPECT=TRACK", f"-DNEMI_CONTENT_DIR={project}",
                        f"-DNEMI_FLEDGE_SOURCE={checkout}", f"-DNEMI_NUMERIC_MODE={mode}"],
                       check=True, stdout=subprocess.DEVNULL)
        actual = (build / "selection.txt").read_text()
        print(mode, actual, round(time.monotonic()-before, 2), flush=True)
        assert actual == expected, (actual, expected)

    # A generic kit without a compiler cannot verify these data tables.
    try:
        inputs(project, bound=True, catalog=True)
    except ValueError:
        pass
    else:
        raise AssertionError("unvalidated wizard accepted")

    configure("ON")
    configure("ON", "float")
    command = ["cmake", "--build", build, "--target", "nemi_headless_data_check"]
    before = time.monotonic()
    subprocess.run(command, check=True, stdout=subprocess.DEVNULL)
    print("build recheck", round(time.monotonic()-before, 2), flush=True)
    original, stamp = steps.read_bytes(), steps.stat()
    steps.write_bytes(b"return require('custom')")
    os.utime(steps, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    result = subprocess.run(command, capture_output=True)
    assert result.returncode and b"Project inputs changed" in result.stderr
    configure("OFF")
    steps.write_bytes(original)

    for file in (project / raid, project / bonus):
        source = file.read_bytes()
        file.write_bytes(source + b"\n-- custom")
        configure("OFF")
        file.write_bytes(source)
    (project / "3.json").write_text(json.dumps({"scripts": [tutorial, bonus, raid]}))
    configure("OFF")
    (project / "3.json").write_text(json.dumps({"scripts": maps[-1]}))
    configure("ON")
    (scripts / "unused.lua").write_text("return {}")
    configure("OFF")

    # Standalone JSON layers use no Lua runtime or config file. A require
    # marker inside tutorial text must never pull in another source.
    project = folder / "wizard data"
    build = folder / "data build"
    meta = "scripts/wizard/meta_config.json"
    lesson = "scripts/wizard/tutorial_steps.json"
    (project / meta).parent.mkdir(parents=True)
    (project / "game.json").write_text(json.dumps({"maps": [{"file": "a.json"}, {"file": "b.json"}]}))
    rules = project / "rules.json"
    first, second = project / "a.json", project / "b.json"
    rules.write_text(json.dumps({"wizardData": [meta]}))
    first.write_text("{}")
    second.write_text(json.dumps({"wizardData": [lesson]}))
    (project / meta).write_text(json.dumps({"player": 1, "upgrades": [
        {"id": "start", "resource": "gold", "amount": 50}]}))
    (project / lesson).write_text(json.dumps({"player": 1, "steps": [
        {"text": "require('ignored')", "done": {"next": True}}]}))

    def guard_change(path, edited):
        original, stamp = path.read_bytes(), path.stat()
        assert edited != original
        try:
            path.write_bytes(edited)
            os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
            result = subprocess.run(command, capture_output=True)
            assert result.returncode and b"Project inputs changed" in result.stderr, result.stderr[:240]
        finally:
            path.write_bytes(original)
            os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))

    command = ["cmake", "--build", build, "--target", "nemi_headless_data_check"]
    for mode in ("deterministic", "float"):
        configure("ON", mode)
        subprocess.run(command, check=True, stdout=subprocess.DEVNULL)
        guard_change(project / meta, (project / meta).read_bytes().replace(b"50", b"51"))
        guard_change(project / lesson, (project / lesson).read_bytes().replace(b"ignored", b"changed"))
        guard_change(second, b"{}")
        subprocess.run(command, check=True, stdout=subprocess.DEVNULL)

    # Reconfigure with a single tutorial, then with both layers on a map.
    rules.write_text("{}")
    configure("ON")
    second.write_text(json.dumps({"wizardData": [meta, lesson]}))
    configure("ON")
    for bad in ([lesson, meta], [meta, meta], ["scripts/wizard/custom.json"], [1], meta):
        second.write_text(json.dumps({"wizardData": bad}))
        configure("OFF")
    second.write_text('{"wizardData":[],"wizardData":["scripts/wizard/tutorial_steps.json"]}')
    configure("OFF")
    second.write_text(json.dumps({"scripts": [meta]}))
    configure("OFF")
    rules.write_text(json.dumps({"wizardData": [meta]}))
    second.write_text(json.dumps({"wizardData": [meta, lesson]}))
    configure("OFF")
    second.write_text(json.dumps({"wizardData": [lesson]}))
    tutorial_data = project / lesson
    original = tutorial_data.read_bytes()
    for bad in (b"{", b'{"steps":[]}', b'{"steps":[{"done":{"next":true,"count":1.5}}]}'):
        tutorial_data.write_bytes(bad)
        configure("OFF")
    tutorial_data.write_bytes(original)
    tutorial_data.rename(folder / "outside.json")
    configure("OFF")
    tutorial_data.symlink_to(folder / "outside.json")
    configure("OFF")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        exercise(Path(temp), Path(sys.argv[1]), Path(sys.argv[2]))
