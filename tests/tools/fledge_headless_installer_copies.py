"""Verify AUTO for documented copies of built-in native factories."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def exercise_installer_copies(work, source):
    build = work / "installer-config"
    fixture = Path(__file__).with_name("fledge_headless_targets")

    def configure(expected, mode="deterministic", explicit=False, *options):
        cmd = ["cmake", "-S", fixture, "-B", build, "-DEXPECT=TRACK", f"-DNEMI_CONTENT_DIR={project}",
               f"-DNEMI_NATIVE_DIR:PATH={native if explicit else ''}", f"-DNEMI_FLEDGE_SOURCE={source}",
               f"-DNEMI_NUMERIC_MODE={mode}", "-DNEMI_FLEDGE_HEADLESS=AUTO", "-DNEMI_NATIVE_HOT_RELOAD=OFF",
               *options]
        subprocess.run(cmd, check=True, stdout=subprocess.DEVNULL, timeout=90)
        selected = (build / "selection.txt").read_text()
        assert selected == expected, (example, mode, explicit, selected, expected)
        if expected == "ON":
            # Program.cmake hashes the exact builder arguments and dependencies.
            # A staged --native or --ai override changes the generic key.
            keys = list((build / "headless-fledge" / mode).glob("*/binding.key"))
            assert len(keys) == 1
            binding = ";;" + mode
            if example == "planet-demo":
                installer = (native / "project_native.fdg").as_posix()
                binding = f"--native;{installer};{installer};{mode}"
            if example == "bw_ai":
                owner = ROOT / "games/bunker-wars"
                entry = owner / "native/project_native.fdg"
                policy = owner / "native/project_ai.fdg"
                decisions = sorted((owner / "native/../fledge").glob("*.fdg"))
                binding = ";".join(map(str, ["--native", entry, "--ai", policy,
                                             entry, policy, *decisions, mode]))
            assert keys[0].read_text().strip() == hashlib.sha256(binding.encode()).hexdigest()

    def check(target, expected=None):
        p = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_"+target+"_check"],
                           capture_output=True, timeout=90)
        if expected is None:
            assert p.returncode == 0, (example, target)
        else:
            assert p.returncode and expected in p.stderr, (example, target)

    def replace_preserving_stamp(path, body):
        stamp = path.stat()
        path.write_bytes(body)
        os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))

    # The desktop registry can live outside the content directory. A
    # separate native tree in the project would also affect twin lookup.
    for example, module in (("income", "income"), ("strategy", "strategy_demo"),
                            ("libraries", "library_demo"), ("world_processes", "world_processes")):
        project = work / ("Detached " + example)
        project.mkdir()
        (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
        (project / "a.json").write_text('{"size":[8,8],"players":[{"team":1}]}')
        rules = project / "rules.json"
        rules.write_text(json.dumps({"nativeModules": [{"id": module}]}))
        native = ROOT / "examples/native" / example
        configure("ON", "deterministic", True)
        check("factory")
        check("data")
        original = rules.read_bytes()
        replace_preserving_stamp(rules, original.replace(module.encode(), b"unknown"))
        check("data", b"Project inputs changed")
        configure("OFF", "deterministic", True)
        replace_preserving_stamp(rules, original)
        configure("ON", "float", True)
        (project / "native").mkdir()
        # Generators with glob verification can reconfigure first. In
        # that case the native target replaces the standalone data check.
        changed = subprocess.run(["cmake", "--build", build, "--target", "nemi_headless_data_check"],
                                 capture_output=True, timeout=90)
        assert changed.returncode and (b"Project inputs changed" in changed.stderr
                                       or (build / "selection.txt").read_text() == "OFF")
        configure("OFF", "float", True)
        (project / "native").rmdir()
        configure("OFF")
    example = "income"
    native = work / "separate module"
    shutil.copytree(ROOT / "examples/native/income", native)
    project = work / "Detached income"
    twin = native / "income.twin.fdg"
    assert twin.is_file()
    for mode in ("deterministic", "float"):
        configure("ON", mode, True)
        check("factory")
        check("data")
        for path in (twin, native / "Income.cpp"):
            original = path.read_bytes()
            replace_preserving_stamp(path, original + b" ")
            check("factory", b"Sample factory changed")
            configure("OFF", mode, True)
            replace_preserving_stamp(path, original)
            configure("ON", mode, True)
    declaration = native / "CMakeLists.txt"
    original = declaration.read_bytes()
    replace_preserving_stamp(declaration, original.replace(b"createIncomeModule", b"createTypedIncomeModule"))
    check("factory", b"Sample factory changed")
    configure("OFF", "float", True)
    replace_preserving_stamp(declaration, original)
    # Catalog-bound Lua edits must never select this generic registration.
    (native / "income.twin.lua").write_text("function tick(s) end\n")
    configure("OFF", "float", True)
    twin.rename(work / twin.name)
    configure("OFF", "float", True)

    for example, module, cpp in (("libraries", "library_demo", "LibraryDemo.cpp"),
                                 ("strategy", "strategy_demo", "Strategy.cpp"),
                                 ("world_processes", "world_processes", "WorldProcessesModule.cpp")):
        project = work / ("Renamed " + example)
        native = project / "native"
        shipped = ROOT / "examples/native" / example
        ordinary = example == "world_processes"
        if ordinary:
            native.mkdir(parents=True)
            for name in ("CMakeLists.txt", cpp):
                shutil.copyfile(shipped / name, native / name)
        else:
            shutil.copytree(shipped, native)
        (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
        (project / "a.json").write_text('{"size":[8,8],"players":[{"team":1}]}')
        (project / "rules.json").write_text('{"include":["fragment.json"]}')
        fragment = project / "fragment.json"
        fragment.write_text(json.dumps({"nativeModules": [{"id": module, "config": {}}]}))
        for mode in ("deterministic", "float"):
            for explicit in (False, True):
                configure("ON", mode, explicit)
                check("factory")
                check("data")

        original = fragment.read_bytes()
        replace_preserving_stamp(fragment, original.replace(module.encode(), b"income"))
        check("data", b"Project inputs changed")
        configure("OFF")
        replace_preserving_stamp(fragment, original)
        inputs = ["CMakeLists.txt", cpp]
        if not ordinary:
            inputs += ["project_native.fdg", "systems-settings.json" if example == "libraries" else "Definitions.h"]
        for name in inputs:
            configure("ON")
            path = native / name
            original = path.read_bytes()
            replace_preserving_stamp(path, original + b" ")
            check("factory", b"Sample factory changed")
            configure("OFF")
            replace_preserving_stamp(path, original)

        configure("OFF", "float", True, "-DNEMI_NATIVE_HOT_RELOAD=ON")
        configure("OFF", "float", False, "-DNEMI_FLEDGE_HEADLESS=OFF")
        configure("ON")
        extra = native / "project_ai.fdg"
        extra.write_text("extra")
        configure("OFF")
        extra.rename(project / extra.name)
        configure("ON")
        if ordinary:
            # Even the shipped planet host cannot replace the ordinary factory.
            native.rename(project / "ordinary")
            shutil.copytree(shipped / "planet-demo/native", native)
            configure("OFF")
            native.rename(project / "planet")
            shutil.copytree(shipped, native)
            configure("OFF")
            native.rename(project / "all")
            (project / "ordinary").rename(native)
            configure("ON")
            extra = native / "unregistered.cpp"
            extra.write_text("// extra")
            # A new filename triggers CONFIGURE_DEPENDS. A generator may
            # reconfigure and remove the factory target before running it.
            # Exercise the configured guard itself, then check AUTO again.
            guard = ROOT / "apps/headless/fledge/Default.cmake"
            refused = subprocess.run(["cmake", f"-DSAMPLE_NATIVE={native}",
                                      "-DEXPECT_FACTORY=copy_world_processes", "-P", guard],
                                     capture_output=True, timeout=90)
            assert refused.returncode and b"Sample factory changed" in refused.stderr
            configure("OFF")
            extra.rename(project / extra.name)
        installer = native / (cpp if ordinary else "project_native.fdg")
        moved = project / installer.name
        installer.rename(moved)
        configure("OFF")
        installer.symlink_to(moved)
        configure("OFF")
        print(example, "generic installer and copy guards OK", flush=True)

    # Same registration ID as the flat module, but never a generic binding.
    example = "planet-demo"
    project = work / "Planet relocated"
    native = project / "native"
    shutil.copytree(ROOT / "examples/native/world_processes/planet-demo", project)
    for mode in ("deterministic", "float"):
        for explicit in (False, True):
            configure("ON", mode, explicit)
            check("factory")
            check("data")
    for path in native.iterdir():
        original = path.read_bytes()
        replace_preserving_stamp(path, original + b" ")
        check("factory", b"Sample factory changed")
        configure("OFF")
        replace_preserving_stamp(path, original)
        configure("ON")
    level = project / "maps/planet.json"
    original = level.read_bytes()
    replace_preserving_stamp(level, b'{"size":[8,8]}')
    check("data", b"Project inputs changed")
    configure("OFF")
    replace_preserving_stamp(level, original)
    configure("ON")
    configure("OFF", mode, True, "-DNEMI_NATIVE_HOT_RELOAD=ON")
    print("Planet copy with dedicated installer OK", flush=True)

    example = "bw_ai"
    project = work / "BW registration"
    native = project / "native"
    native.mkdir(parents=True)
    entry = native / "CMakeLists.txt"
    declaration = b'add_subdirectory("${NEMI_NATIVE_ENGINE_ROOT}/games/bunker-wars/native/bw-ai" bw-ai)\r\n'
    entry.write_bytes(declaration)
    (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
    (project / "a.json").write_text('{"size":[8,8],"players":[{"team":1}]}')
    rules = project / "rules.json"
    rules.write_text('{"ai":{"controller":"bw"}}')
    configure("ON", "deterministic", True, "-DNEMI_FLEDGE_HEADLESS=ON")
    check("factory")
    for mode in ("deterministic", "float"):
        for explicit in (False, True):
            configure("ON", mode, explicit)
            check("factory")
            check("data")
    replace_preserving_stamp(rules, b'{"nativeModules":[{"id":"bw_ai","config":{}}]}')
    check("data")
    replace_preserving_stamp(rules, b'{"nativeModules":[{"id":"income"}]}')
    check("data", b"Project inputs changed")
    configure("OFF")
    rules.write_text('{}')
    configure("ON")
    replace_preserving_stamp(entry, declaration + b'add_subdirectory(other)\n')
    check("factory", b"Sample factory changed")
    configure("OFF")
    entry.write_bytes(declaration)
    configure("OFF", mode, True, "-DNEMI_NATIVE_HOT_RELOAD=ON")
    (native / "project_ai.fdg").write_text("// custom")
    configure("OFF")
    print("BW registration, optional archive and policy guards OK", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        exercise_installer_copies(Path(work), args.source.resolve())
