"""Check both staged Pulse installers or compare matching C++ and Fledge runners.

Use --float with two same-platform runners to check float replay and saves.
Use --modules for installer tests, --parity for CLI twin checks or --live
for live edits and restore. With two desktop binaries, build C++ with
NEMI_FLEDGE_HEADLESS=OFF and NEMI_NATIVE_DIR=tests/fledge/pulse/native.
Use --app headless --native tests/fledge/pulse/native/project_native.fdg for
Fledge. Version 2 uses NEMI_TEST_PULSE_V2=ON or --pulse-v2 for build_battle.py.
"""
import argparse
import json
import shutil
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
PROJECT = ROOT / "tests/fledge/pulse"


def modules(parity=False, live=False):
    sys.path.insert(0, str(ROOT))
    from tools.fledge.build_battle import ENGINE, stage, stage_sources

    with tempfile.TemporaryDirectory() as temp:
        stage_dir = Path(temp)
        stage_sources(stage_dir, native=PROJECT / "native/project_native.fdg")
        for manifest in ("fledge.toml", "fledge.lock"):
            stage(ENGINE / manifest, stage_dir)
        stage(PROJECT, stage_dir)
        if parity or live:
            stage(ROOT / "tests/livepatch/twins", stage_dir)
        if live:
            case, test = "live_test.fdg", "pulse live"
        elif parity:
            case, test = "parity_test.fdg", "pulse parity command"
        else:
            case, test = "pulse_test.fdg", "pulse project"
        stage(PROJECT / case, stage_dir)
        for numeric in ([], ["--feature", "float"]):
            for logic in ([], ["--feature", "pulse_v2"]):
                subprocess.run([os.environ.get("FLEDGE", "fledge"), "test", "--interpret",
                                "--filter", test, *numeric, *logic, case],
                               cwd=stage_dir, env={**os.environ, "TMPDIR": temp}, check=True)


def compiled(exe, version, interpreter=False):
    """Check that changing the CMake option actually rebuilt the installer."""
    with tempfile.TemporaryDirectory() as temp:
        project = Path(temp)
        (project / "native").mkdir()
        for name in ("game.json", "rules.json", "map.json"):
            shutil.copyfile(PROJECT / name, project / name)
        language, suffix = ("fledge", "fdg") if interpreter else ("lua", "lua")
        compiled_key, script_key = ("compiled", "interpreted") if interpreter else ("cpp", "lua")
        for twin, name in enumerate(("pulse", "pulse_v2"), 1):
            shutil.copyfile(ROOT / "tests/livepatch/twins" / f"{name}.twin.{suffix}", project / f"native/pulse.twin.{suffix}")
            result = subprocess.run([exe, "--project", project, f"--{language}-twin-parity", "--require-twins",
                                     "--seed", "5", "--twin-ticks", "300"],
                                    cwd=temp, capture_output=True, text=True, timeout=60)
            prefix = f"{language.upper()} TWIN PARITY "
            assert result.stdout.startswith(prefix), result.stderr
            report = json.loads(result.stdout[len(prefix):])
            assert report["twinned"] == ["pulse"] and not report["errors"] and not report["refused"]
            same = twin == version
            assert result.returncode == int(not same) and report["ok"] == same
            assert report["ticks"] == (300 if same else 1)
            assert report["firstDivergence"] == (-1 if same else 1)
            if not same:
                diff, = report["differences"]
                assert diff["key"] == "pulse" and int(diff[compiled_key]) == version * 98304
                assert int(diff[script_key]) == twin * 98304


def compare(native, fledge):
    with tempfile.TemporaryDirectory() as temp:
        def run(exe, *args):
            result = subprocess.run([exe, "--project", PROJECT, "--quiet", *args],
                                    cwd=temp, capture_output=True, text=True, timeout=60, check=True)
            return result.stdout

        for exe, tag in [(native, "cpp"), (fledge, "fdg")]:
            run(exe, "--max-seconds", "2", "--seed", "5", "--record", tag + ".rpl",
                "--save", tag + ".sav", "--save-at", "1", "--checksum-log", tag + ".txt")
        for ext in (".sav", ".txt"):
            expected = (Path(temp) / ("cpp" + ext)).read_bytes()
            assert expected and expected == (Path(temp) / ("fdg" + ext)).read_bytes(), ext

        # The CLI's ordinary log samples once per second. Read each individual
        # replay tick from both runtimes, including the state before tick zero.
        def checksum(exe, replay, tick):
            text = run(exe, "--replay", replay, "--desync-report", "tick.bin", "--at", str(tick))
            found = re.search(r"Desync report: tick (\d+), checksum ([0-9a-f]{16}),", text)
            assert found and int(found[1]) == tick, (tick, text)
            return found[2]

        for tick in range(41):
            cpp = checksum(native, "fdg.rpl", tick)
            fdg = checksum(fledge, "cpp.rpl", tick)
            assert cpp == fdg, (tick, cpp, fdg)
        print("Pulse cross-replay checksums agree at 0..40, save bytes and logs agree.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--float", action="store_true")
    mode.add_argument("--modules", action="store_true")
    mode.add_argument("--parity", action="store_true")
    mode.add_argument("--version", type=int, choices=(1, 2))
    mode.add_argument("--live", action="store_true")
    parser.add_argument("--interpreter", action="store_true")
    parser.add_argument("native", type=Path, nargs="?")
    parser.add_argument("fledge", type=Path, nargs="?")
    a = parser.parse_args()
    if a.float:
        if not (a.native and a.fledge):
            parser.error("--float requires the native and standalone executables")
        from fledge_headless_float_catalog import compare as compare_float
        with tempfile.TemporaryDirectory() as work:
            print("Pulse float", compare_float(a.native.resolve(), a.fledge.resolve(), PROJECT, Path(work)))
    elif a.version and a.native and not a.fledge:
        compiled(a.native.resolve(), a.version, a.interpreter)
    elif a.version:
        parser.error("--version needs one compiled runner")
    elif (a.modules or a.parity or a.live) and a.native is None:
        modules(a.parity, a.live)
    elif not (a.modules or a.parity or a.live) and a.native and a.fledge:
        compare(a.native.resolve(), a.fledge.resolve())
    else:
        parser.error("use --modules, --parity, --live or pass the native and Fledge binaries")
