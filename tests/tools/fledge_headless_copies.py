"""Use the same CMake cache for renamed, restored and edited sample projects."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from fledge_headless_examples import check
from fledge_headless_installer_copies import exercise_installer_copies

ROOT = Path(__file__).resolve().parents[2]
PROJECTS = ["demos/" + name for name in ("campaign-encounter", "fog-memory", "order-upgrade", "selection-targeting")]
PROJECTS += ["examples/genres/rts/" + name for name in (
    "action-rpg", "city-builder", "colony", "idle", "moba", "survival", "survivors", "tower-defense")]
PROJECTS += ["examples/native/" + name for name in (
    "mechanics520", "universal_ai", "universal_ai_director", "universal_ai_gather")]


def exercise(d, source, runners, income_runners):
    exercise_installer_copies(d, source)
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

    # A project may copy the registered Income source alone or include its
    # standard twin. Unsupported Lua edits must stay on the native host.
    income = d / "Income project"
    native = income / "native"
    # Exercise the historical Lua-only inventory independently of the shipped .fdg pin.
    oracle = ROOT / "tests/livepatch/twins/income.twin.lua"
    shutil.copytree(ROOT / "examples/native/income", native, ignore=shutil.ignore_patterns("income.twin.fdg"))
    twin = native / oracle.name
    shutil.copyfile(oracle, twin)
    (income / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
    (income / "a.json").write_text(json.dumps({
        "size": [12, 12], "players": [{"name": "Ann"}, {"name": "Bob"}],
        "entities": [{"type": "pawn", "pos": [3, 3], "owner": 1}]}))
    rules = income / "rules.json"
    rules.write_text(json.dumps({
        "types": {"pawn": {"health": {"max": 40}}},
        "victory": {"mode": "survive", "seconds": 600},
        "resources": {"gold": {"kind": "stock", "start": 0}},
        "nativeModules": [{"id": "income", "config": {"amount": 9}}]}))
    configure("ON", income)
    verify("factory")
    verify("data")
    if income_runners:
        saves = d / "income-saves"
        saves.mkdir()
        check(income_runners, income.name, "", None, saves, root=d)
    stamp = twin.stat()
    twin.write_bytes(twin.read_bytes().replace(b"game.give", b"game.take"))
    os.utime(twin, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify("factory", b"Sample factory changed")
    configure("OFF", income)
    # A supported single tick changes the native state by exactly one
    # raw fixed-point unit. The loader checks it without invoking the hook.
    original = oracle.read_text()
    edited = original.replace("function tick(s)", "function tick(s)\n  s.v.amount = s.v.amount + 1")
    twin.write_text(edited)
    configure("ON", income, True)
    verify("factory")
    verify("data")
    if income_runners:
        results = []
        for program in income_runners:
            run = subprocess.run([program, "--project", ".", "--lua-twin-parity", "--require-twins",
                                  "--seed", "37", "--twin-ticks", "42"], cwd=income, timeout=30,
                                 capture_output=True, text=True)
            data = json.loads(run.stdout.removeprefix("LUA TWIN PARITY "))
            assert run.returncode == 1 and data["firstDivergence"] == 1, data
            assert data["differences"] == [{"module": "income", "key": "amount",
                                             "cpp": "589824", "lua": "589825"}], data
            results.append((data, run.stderr))
        assert results[0] == results[1], results
    # Even another admissible source must pass configuration again.
    stamp = twin.stat()
    twin.write_text(edited.replace("amount + 1", "amount + 2"))
    os.utime(twin, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
    verify("factory", b"Sample factory changed")
    configure("ON", income, False, "-DNEMI_NUMERIC_MODE=float")
    verify("factory")
    # A wrapper must keep its original callback and its local bindings.
    helper = original.replace("function tick(s)", "local function pay(s)") + "\ntick=pay\n"
    wrapper = original + "\nlocal previous=tick\nfunction tick(s) previous(s) end\n"
    literals = """local enabled <const>, offset, label, missing = true, -2, "pay", nil
local step <const> = 0x2
""" + original.replace("fx.raw(s.v.amount)", "fx.raw(s.v.amount + offset + step)").replace(
        "if game.player_alive(p)", "if enabled and missing == nil and label == 'pay' and game.player_alive(p)")
    for script in (helper, wrapper, literals, "local extra = 1, false\n" + helper):
        twin.write_text(script)
        configure("ON", income)
        verify("factory")
        if income_runners:
            reports = []
            for program in income_runners:
                result = subprocess.run([program, "--project", ".", "--lua-twin-parity", "--require-twins",
                                         "--seed", "37", "--twin-ticks", "42"], cwd=income, timeout=30,
                                        capture_output=True, text=True, check=True)
                data = json.loads(result.stdout.removeprefix("LUA TWIN PARITY "))
                assert data["ok"] and data["ticks"] == 42 and data["twinned"] == ["income"], data
                reports.append((data, result.stderr))
            assert reports[0] == reports[1], reports
    for extra in ("local init=pay()", "function command(s,c) end",
                  "local a,b=1,pay()", "local a=1,pay()", "local a=-pay()",
                  "local a=1,fx.raw(0)", "local a=1,game.tick()", "local a=1,2+3",
                  "local a=" + ",".join(["0"] * 255),
                  "local a <close> = nil", "local a=1 global_value=1",
                  "local function overflow() " + "local a,b=1,2 " * 101 + "end"):
        twin.write_text(helper + extra)
        configure("OFF", income)
    twin.write_text("function tick(s) s.v.amount = unknown end")
    configure("OFF", income)
    twin.write_text("function tick(s) " + "local n=0 " * 200 + "end")
    configure("OFF", income)
    twin.write_text("while true do end")
    configure("OFF", income)
    twin.write_text(edited)
    source_file = native / "Income.cpp"
    source_file.write_text(source_file.read_text() + "\n// edited\n")
    configure("OFF", income)
    shutil.copyfile(ROOT / "examples/native/income/Income.cpp", source_file)
    twin.rename(d / twin.name)
    configure("ON", income, True, "-DNEMI_NUMERIC_MODE=float")
    verify("factory")
    if income_runners:
        check(income_runners, income.name, "", None, saves, root=d)
    declaration = native / "CMakeLists.txt"
    declaration.write_text(declaration.read_text().replace("createIncomeModule", "createTypedIncomeModule"))
    configure("ON", income)
    verify("factory")
    verify("data")
    shutil.copyfile(oracle, twin)
    configure("ON", income, True, "-DNEMI_NUMERIC_MODE=deterministic")
    verify("factory")
    twin.write_text(edited)
    verify("factory", b"Sample factory changed")
    configure("OFF", income)
    twin.unlink()
    shutil.copyfile(ROOT / "examples/native/income/CMakeLists.txt", declaration)
    rules.write_text(rules.read_text().replace("income", "other"))
    configure("OFF", income, False, "-DNEMI_NUMERIC_MODE=deterministic")
    configure("ON", Path("templates/skirmish"), False,
              f"-DNEMI_NATIVE_DIR:PATH={ROOT / 'examples/native/income'}")
    verify("factory")
    print("Income copies and fallback OK", flush=True)

    exercise_detached(d, source, runners)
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


def exercise_detached(work, source, runners):
    build = work / "separate-config"
    fixture = Path(__file__).with_name("fledge_headless_targets")

    def select(folder, registry, mode, expected):
        subprocess.run(["cmake", "-S", fixture, "-B", build, "-DEXPECT=TRACK",
                        f"-DNEMI_CONTENT_DIR={folder}", f"-DNEMI_NATIVE_DIR:PATH={registry}",
                        f"-DNEMI_FLEDGE_SOURCE={source}", f"-DNEMI_NUMERIC_MODE={mode}",
                        "-DNEMI_FLEDGE_HEADLESS=AUTO", "-DNEMI_NATIVE_HOT_RELOAD=OFF"],
                       stdout=subprocess.DEVNULL, check=True, timeout=90)
        actual = (build / "selection.txt").read_text()
        assert actual == expected, (folder.name, mode, actual, expected)

    for i, name in enumerate(PROJECTS):
        folder = work / f"separate game {i}"
        shutil.copytree(ROOT / name, folder, ignore=shutil.ignore_patterns("native"))
        registry = ROOT / name / "native"
        for mode in ("deterministic", "float"):
            select(folder, registry, mode, "ON")
        subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_factory_check",
                        "nemi_headless_data_check"], check=True, stdout=subprocess.DEVNULL, timeout=90)
        if runners:
            saves = work / f"detached-saves{i}"
            saves.mkdir()
            check(runners, folder.name, "", None, saves, root=work)
        select(folder, ROOT / PROJECTS[i - 1] / "native", "float", "OFF")

    copied = work / "separate gather"
    shutil.copytree(registry, copied)
    select(folder, copied, "deterministic", "ON")
    header = copied / "CommunityStory.h"
    st = header.stat()
    header.write_bytes(header.read_bytes() + b" ")
    os.utime(header, ns=(st.st_atime_ns, st.st_mtime_ns))
    stale = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_factory_check"],
                           capture_output=True, timeout=90)
    assert stale.returncode and b"Sample factory changed" in stale.stderr
    select(folder, copied, "deterministic", "OFF")
    (folder / "native").mkdir()
    select(folder, registry, "deterministic", "OFF")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("--compare", type=Path, nargs=2)
    parser.add_argument("--compare-income", type=Path, nargs=2)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        exercise(Path(work), args.source.resolve(), [p.resolve() for p in args.compare or []],
                 [p.resolve() for p in args.compare_income or []])
