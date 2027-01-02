"""Check AUTO and rebuild guards for exact Income copies with and without interpretation."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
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
    fixture = ROOT / "tests/tools/fledge_headless_targets"
    runtime = source / "target/release/libfledge.a"
    arch = []
    if sys.platform == "darwin" and runtime.is_file():
        slices = subprocess.check_output(["lipo", "-archs", runtime], text=True, timeout=10).split()
        arch = [f"-DCMAKE_OSX_ARCHITECTURES={slices[0]}"]

    def select(expected, mode="deterministic", explicit=False, enabled=True):
        cmd = ["cmake", "-S", fixture, "-B", build, *arch, "-DEXPECT=TRACK",
               f"-DNEMI_FLEDGE_SOURCE={source}", f"-DNEMI_CONTENT_DIR={project}",
               f"-DNEMI_NATIVE_DIR={native if explicit else ''}", f"-DNEMI_NUMERIC_MODE={mode}",
               f"-DNEMI_FLEDGE_INTERPRETER={'ON' if enabled else 'OFF'}"]
        subprocess.run(cmd, check=True, stdout=subprocess.DEVNULL, timeout=90)
        actual = (build / "selection.txt").read_text().strip()
        assert actual == expected, (actual, expected, mode, explicit, enabled)

    def inventory():
        def check(ok):
            cmd = [sys.executable, "-B", "-m", "tools.fledge.headless_data", project,
                   "--sample=income", "--interpreter"]
            result = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=30)
            assert result.returncode == (0 if ok else 1), result.stderr[:200]
            if ok:
                assert result.stdout.split(";").count("native/income.twin.fdg") == 1

        check(True)
        original = config.read_bytes()
        duplicate = original.replace(b'"id": "income"', b'"id": "other", "id": "income"')
        assert duplicate != original
        config.write_bytes(duplicate)
        check(False)
        config.write_bytes(original)
        alias = base / "alias.fdg"
        os.link(script, alias)
        check(False)
        alias.unlink()
        check(True)

    def automatic(with_lua):
        if (sys.platform not in ("darwin", "linux") or not runtime.is_file()
                or not (source / "include/fledge.h").is_file()):
            return
        folder = base / "script-selection"
        saved = base / "held.twin.fdg"

        def configure(expected, *extra, cached=None):
            cmd = ["cmake", "-S", fixture, "-B", folder, *arch, "-DEXPECT=ON",
                   "-DNEMI_FLEDGE_HEADLESS=AUTO", f"-DEXPECT_SCRIPT={expected}",
                   f"-DNEMI_FLEDGE_SOURCE:PATH={source}", f"-DNEMI_CONTENT_DIR:PATH={project}",
                   f"-DNEMI_NATIVE_DIR:PATH={native if with_lua else ''}",
                   f"-DNEMI_NUMERIC_MODE={mode}", *extra]
            subprocess.run(cmd, check=True, stdout=subprocess.DEVNULL, timeout=90)
            entries = (folder / "CMakeCache.txt").read_text().splitlines()
            values = [line.split("=", 1)[1] for line in entries if line.startswith("NEMI_FLEDGE_INTERPRETER:")]
            assert values == ([] if cached is None else [cached]), (values, cached, mode, with_lua)

        for mode in ("deterministic", "float"):
            # Only the user's explicit preference may survive reconfiguration.
            configure("ON")
            script.rename(saved)
            configure("OFF")
            saved.rename(script)
            configure("ON")
            configure("OFF", "-DNEMI_FLEDGE_INTERPRETER:BOOL=OFF", cached="OFF")
            configure("OFF", cached="OFF")
            configure("ON", "-DNEMI_FLEDGE_INTERPRETER:BOOL=ON", cached="ON")
            script.rename(saved)
            configure("ON", cached="ON")
            configure("OFF", "-UNEMI_FLEDGE_INTERPRETER")
            saved.rename(script)
            configure("ON")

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
        inventory()
        automatic(with_lua)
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
