"""Check AUTO and rebuild guards for exact Income copies with and without interpretation."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
FACTORY = ROOT / "examples/native/income"
SCRIPT = ROOT / "examples/native/income/income.twin.fdg"
PULSE = ROOT / "tests/fledge/pulse"


def exercise(base, source):
    project = base / "Income project"
    native = project / "native"
    native.mkdir(parents=True)
    for name in ("game.json", "map.json"):
        shutil.copyfile(PULSE / name, project / name)
    rules = json.loads((PULSE / "rules.json").read_text(encoding="utf-8"))
    rules["nativeModules"] = [{"id": "income"}]
    rules["resources"] = {"gold": {"kind": "stock", "start": 0}}
    config = project / "rules.json"
    config.write_text(json.dumps(rules), encoding="utf-8")
    for name in ("CMakeLists.txt", "Income.cpp"):
        shutil.copyfile(FACTORY / name, native / name)
    script = native / SCRIPT.name
    shutil.copyfile(SCRIPT, script)
    lua = native / "income.twin.lua"
    build = base / "selection"

    def select(expected, mode="deterministic", explicit=False, enabled=True):
        fixture = ROOT / "tests/tools/fledge_headless_targets"
        cmd = ["cmake", "-S", fixture, "-B", build, "-DEXPECT=TRACK",
               f"-DNEMI_FLEDGE_SOURCE={source}", f"-DNEMI_CONTENT_DIR={project}",
               f"-DNEMI_NATIVE_DIR={native if explicit else ''}", f"-DNEMI_NUMERIC_MODE={mode}",
               f"-DNEMI_FLEDGE_INTERPRETER={'ON' if enabled else 'OFF'}"]
        subprocess.run(cmd, check=True, stdout=subprocess.DEVNULL, timeout=90)
        actual = (build / "selection.txt").read_text().strip()
        assert actual == expected, (actual, expected, mode, explicit, enabled)

    def verify(changed=False):
        targets = ["nemi_headless_factory_check"]
        if not changed:
            targets.append("nemi_headless_data_check")
        r = subprocess.run(["cmake", "--build", build, "--target", *targets],
                           capture_output=True, timeout=90)
        if changed:
            assert r.returncode and b"Sample factory changed" in r.stderr, r.stderr[:200]
        else:
            assert r.returncode == 0, r.stderr[:200]

    def replace_preserving_stamp(path, new):
        stamp = path.stat()
        path.write_bytes(new)
        os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))

    for with_lua in (False, True):
        if with_lua:
            shutil.copyfile(ROOT / "tests/livepatch/twins" / lua.name, lua)
        # A pinned .fdg may sit beside the compiled Income owner even in
        # ordinary builds. The pin must be enforced independently of the VM.
        raw = script.read_bytes()
        edited = raw.replace(b"return amount", b"return 123456")
        assert edited != raw and len(edited) == len(raw)
        for enabled in (False, True):
            for mode in ("deterministic", "float"):
                select("ON", mode, explicit=with_lua, enabled=enabled)
                verify()
                replace_preserving_stamp(script, edited)
                verify(changed=True)
                select("OFF", mode, explicit=with_lua, enabled=enabled)
                replace_preserving_stamp(script, raw)
        select("ON", enabled=with_lua)
        cpp = native / "Income.cpp"
        original = cpp.read_bytes()
        replace_preserving_stamp(cpp, original + b"\n// changed\n")
        verify(changed=True)
        select("OFF", enabled=with_lua)
        replace_preserving_stamp(cpp, original)

    select("ON", enabled=False)
    replace_preserving_stamp(lua, lua.read_bytes() + b"\n-- changed\n")
    verify(changed=True)
    select("OFF", enabled=False)
    select("OFF", enabled=True)
    shutil.copyfile(ROOT / "tests/livepatch/twins" / lua.name, lua)
    declaration = native / "CMakeLists.txt"
    original = declaration.read_bytes()
    declaration.write_bytes(original.replace(b"createIncomeModule", b"createTypedIncomeModule"))
    select("OFF")
    declaration.write_bytes(original)
    config.write_text(json.dumps({"nativeModules": [{"id": "other"}]}), encoding="utf-8")
    select("OFF")
    config.write_text(json.dumps(rules), encoding="utf-8")
    select("ON", enabled=False)
    verify()
    script.rename(base / script.name)
    script.symlink_to(base / script.name)
    verify(changed=True)
    select("OFF", enabled=False)
    select("OFF", enabled=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        exercise(Path(work).resolve(), args.source.resolve())
    print("Income Fledge twin AUTO copies and rebuild guards passed")
