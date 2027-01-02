"""Check external interpreted projects with the real AUTO selector and its build guards."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
FIXTURE = ROOT / "tests/tools/fledge_headless_targets"
PULSE = ROOT / "tests/fledge/pulse"


def exercise(base, source, kit, runtime, income_kit=None):
    project = base / "External game"
    native = project / "native"
    installer = native / "project_native.fdg"
    pulse = native / "pulse.twin.fdg"
    income = native / "income/income.twin.fdg"
    income.parent.mkdir(parents=True)
    for name in ("game.json", "map.json", "rules.json"):
        shutil.copyfile(PULSE / name, project / name)
    shutil.copyfile(PULSE / "native/project_native.fdg", installer)
    shutil.copyfile(ROOT / "tests/livepatch/twins/pulse.twin.fdg", pulse)
    shutil.copyfile(ROOT / "examples/native/income/income.twin.fdg", income)
    rules = project / "rules.json"
    config = json.loads(rules.read_bytes())
    config["nativeModules"].append({"id": "income"})
    config["resources"] = {"gold": {"kind": "stock", "start": 0}}
    rules.write_text(json.dumps(config), encoding="utf-8")
    env = dict(os.environ)
    for key in ("FLEDGE", "NEMI_FLEDGE_HEADLESS_KIT", "NEMI_FLEDGE_SOURCE", "NEMI_FLEDGE_INTERPRETER_RUNTIME"):
        env.pop(key, None)

    def invoke(command, ok=True):
        result = subprocess.run(command, cwd=ROOT, env=env, capture_output=True, timeout=120)
        output = result.stdout + result.stderr
        assert (result.returncode == 0) == ok, (command[0], result.returncode, output[-600:])
        return output

    def select(on, *, enabled=True, offline=False, explicit=False, mode="deterministic"):
        build = base / ("offline" if offline else "checkout")
        # A translated CMake process may default to another CPU.
        target = []
        if offline and sys.platform == "darwin":
            arch = json.loads((kit / "manifest.json").read_bytes())["arch"]
            target.append(f"-DCMAKE_OSX_ARCHITECTURES={arch}")
        invoke(["cmake", "-S", FIXTURE, "-B", build, *target, "-DNEMI_FLEDGE_HEADLESS=AUTO",
                "-DEXPECT=" + ("ON" if on else "OFF"), f"-DNEMI_CONTENT_DIR:PATH={project}",
                f"-DNEMI_NATIVE_DIR:PATH={native if explicit else ''}", f"-DNEMI_NUMERIC_MODE={mode}",
                f"-DNEMI_FLEDGE_SOURCE:PATH={'' if offline else source}",
                f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit if offline else ''}",
                f"-DNEMI_FLEDGE_INTERPRETER_RUNTIME:PATH={runtime if offline else ''}",
                "-DNEMI_FLEDGE_INTERPRETER=" + ("ON" if enabled else "OFF")])
        return build

    slices = []
    if sys.platform == "darwin":
        slices = invoke(["lipo", "-archs", source / "target/release/libfledge.a"]).decode().split()

    def automatic(*, offline=None, plain=False, expected=True, cpu=None,
                  native_dir="", mode="deterministic"):
        # Never pass the interpreter option. Reuse this cache across games.
        build = base / ("auto-kit" if offline else "auto")
        game = base / "plain" if plain else project
        manifest = json.loads((offline / "manifest.json").read_bytes()) if offline else {}
        arch = []
        if slices:
            target = manifest["arch"] if offline else slices[0]
            arch = [f"-DCMAKE_OSX_ARCHITECTURES={cpu or target}"]
        invoke(["cmake", "-S", FIXTURE, "-B", build, *arch, "-DNEMI_FLEDGE_HEADLESS=AUTO",
                "-DEXPECT=" + ("ON" if expected else "OFF"), "-DEXPECT_SCRIPT=" + ("OFF" if plain else "ON"),
                f"-DNEMI_CONTENT_DIR:PATH={game}", f"-DNEMI_FLEDGE_SOURCE:PATH={'' if offline else source}",
                f"-DNEMI_NATIVE_DIR:PATH={native_dir}",
                f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={offline or ''}",
                f"-DNEMI_FLEDGE_INTERPRETER_RUNTIME:PATH={runtime if offline else ''}",
                "-DNEMI_NUMERIC_MODE=" + (manifest["mode"] if offline else mode)])
        return build

    def guard(build, ok=True, *, require_income=False):
        extra = ["--verbose"] if require_income else []
        output = invoke(["cmake", "--build", build, "--target", "nemi_headless_data_check", *extra], ok)
        if require_income:
            assert b"--require-income-twin" in output and b"--check" in output, output[-400:]
        if not ok:
            assert b"Project inputs changed" in output, output[-400:]

    def hot_loader(mode, explicit):
        # Reconfigure one cache. The desktop client may hot-load C++ modules,
        # but the headless target must use only the verified project installer.
        build = base / "hot-loader"
        arch = [f"-DCMAKE_OSX_ARCHITECTURES={slices[0]}"] if slices else []

        def configure(expected=True, *, loader=True, sources="", frameworks=""):
            invoke(["cmake", "-S", FIXTURE, "-B", build, *arch,
                    "-DNEMI_FLEDGE_HEADLESS=AUTO", "-DNEMI_NATIVE_HOT_RELOAD=ON",
                    "-DEXPECT_SCRIPT=ON", "-DEXPECT=" + ("ON" if expected else "OFF"),
                    "-DTEST_CLIENT_LOADER=" + ("ON" if loader else "OFF"),
                    f"-DNEMI_PLUGIN_SOURCES:STRING={sources}", f"-DNEMI_PLUGIN_FRAMEWORKS:STRING={frameworks}",
                    f"-DNEMI_NUMERIC_MODE={mode}", f"-DNEMI_FLEDGE_SOURCE:PATH={source}",
                    f"-DNEMI_CONTENT_DIR:PATH={project}", f"-DNEMI_NATIVE_DIR:PATH={native if explicit else ''}"])

        reload_check = ["cmake", "--build", build, "--target", "nemi_headless_reload_check"]
        configure()
        invoke(reload_check)
        guard(build)
        raw = income.read_bytes()
        replace(income, raw[:-1] + b"\0")
        guard(build, False)
        replace(income, raw)
        guard(build)

        registry = native / "CMakeLists.txt"
        registry.write_text("# Unverified project factory\n", encoding="utf-8")
        # Check the precise guard before the generator can refresh its globs.
        output = invoke(["cmake", f"-DCHECK_NO_PROJECT_NATIVE={registry}",
                         f"-DCHECK_EXPORTED_FACTORY={ROOT / 'native/CMakeLists.txt'}",
                         "-P", ROOT / "apps/headless/fledge/Default.cmake"], False)
        assert b"Native inputs appeared" in output, output[-400:]
        # The fixture still expects ON. A normal rebuild must either trip the
        # guard or re-run selection and see the newly required native runner.
        output = invoke(reload_check, False)
        assert b"Native inputs appeared" in output or b"Headless selection OFF" in output, output[-400:]
        configure(False)
        registry.rename(base / f"registry-{mode}-{explicit}")
        configure()
        invoke(reload_check)
        configure(False, loader=False)
        configure(False, sources="extension.cpp")
        configure(False, frameworks="Foundation")
        configure()
        guard(build)
        invoke(reload_check)

    def replace(path, raw):
        stamp = path.stat()
        path.write_bytes(raw)
        os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))

    def verify_inputs(*flags, ok=True):
        return invoke([sys.executable, "-B", "-m", "tools.fledge.headless_data", project,
                       "--interpreter", *flags], ok).decode().strip().split(";")

    names = verify_inputs()
    assert names.index("native/pulse.twin.fdg") < names.index("native/income/income.twin.fdg")
    verify_inputs("--check", "--installer")
    verify_inputs("--check", ok=False)
    verify_inputs("--check", "--installer", "--ai", ok=False)
    ai = native / "project_ai.fdg"
    shutil.copyfile(ROOT / "engine/fledge/project_ai.fdg", ai)
    verify_inputs("--check", "--installer", ok=False)
    verify_inputs("--check", "--installer", "--ai")
    ai.rename(base / ai.name)

    plain = base / "plain"
    plain.mkdir()
    for name in ("game.json", "map.json"):
        shutil.copyfile(project / name, plain / name)
    ordinary = dict(config)
    del ordinary["nativeModules"]
    (plain / "rules.json").write_text(json.dumps(ordinary), encoding="utf-8")
    automatic(plain=True)
    guard(automatic())
    automatic(plain=True)
    guard(automatic())
    if len(slices) == 1:
        automatic(cpu="arm64" if slices[0] == "x86_64" else "x86_64", expected=False)
        guard(automatic())
    original = rules.read_bytes()
    for mode in ("deterministic", "float"):
        for explicit in (False, True):
            hot_loader(mode, explicit)
        select(False, enabled=False, mode=mode)
        build = select(True, explicit=mode == "float", mode=mode)
        guard(build)
        # No new path or timestamp to trigger CMake's glob/reconfigure machinery.
        for path in (pulse, income):
            raw = path.read_bytes()
            replace(path, raw[:-1] + b"\0")
            guard(build, False)
            replace(path, raw)
            guard(build)
        stale = original.replace(b'"income"', b'"incomx"')
        assert stale != original and len(stale) == len(original)
        replace(rules, stale)
        guard(build, False)
        replace(rules, original)
        guard(build)

    if kit:
        mode = json.loads((kit / "manifest.json").read_bytes())["mode"]
        guard(automatic(offline=kit))
        select(False, offline=True, mode=mode, enabled=False)
        build = select(True, offline=True, mode=mode)
        guard(build)
        invoke(["cmake", "--build", build, "--target", "nemi_headless_kit_check"])
        raw = income.read_bytes()
        replace(income, b"\xff" + raw[1:])
        guard(build, False)
        replace(income, raw)
        guard(build)
        saved = installer.read_bytes()
        replace(installer, saved + b" ")
        select(False, offline=True, mode=mode)
        replace(installer, saved)
        select(True, offline=True, mode=mode)
    if income_kit:
        # A generic interpreter kit must not silently omit the Pulse installer.
        automatic(offline=income_kit, native_dir=native, expected=False)

    raw = income.read_bytes()
    for bad in (b"", b"static", b"\xff", b"source\0tail", b"x" * 262145):
        replace(income, bad)
        select(False)
    replace(income, raw)
    for i, leaf in enumerate(("income.twin.fdg", "other.twin.fdg", "income/pulse.twin.fdg",
                              "income/extra.fdg", "module.cpp", "CMakeLists.txt")):
        path = native / leaf
        path.write_bytes(raw)
        automatic(expected=False)
        select(False)
        path.rename(base / f"extra-{i}")
    for i, path in enumerate((pulse, income, income.parent, installer)):
        moved = path.rename(base / f"linked-{i}")
        path.symlink_to(moved, target_is_directory=moved.is_dir())
        select(False)
        path.rename(base / f"link-{i}")
        moved.rename(path)
    os.link(pulse, base / "same inode")
    select(False)
    moved = pulse.rename(base / "original")
    shutil.copyfile(moved, pulse)
    for bad in ("..", "bad/id", "a" * 58, "pulse"):
        rules.write_text(json.dumps(dict(config, nativeModules=[*config["nativeModules"], {"id": bad}])),
                         encoding="utf-8")
        select(False)
    for key in (b'"nativeModules":', b'"id":'):
        rules.write_bytes(original.replace(key, key + b'null, ' + key, 1))
        select(False)
    part = project / "other.json"
    modules = config["nativeModules"]
    rules.write_text(json.dumps(dict(config, nativeModules=modules[1:], include=[part.name])), encoding="utf-8")
    part.write_text(json.dumps({"nativeModules": modules[:1]}), encoding="utf-8")
    names = verify_inputs()
    assert names.index("native/income/income.twin.fdg") < names.index("native/pulse.twin.fdg")
    guard(select(True))
    part.write_text(json.dumps({"nativeModules": modules}), encoding="utf-8")
    select(False)
    rules.write_bytes(original)
    guard(select(True))

    # The built-in Income registration requires no project installer. Pulse does.
    def local_income(path):
        relative = path.relative_to(project).as_posix()
        assert relative in verify_inputs()
        verify_inputs("--check", "--require-income-twin")
        verify_inputs("--require-income-twin", ok=False)
        for mode in ("deterministic", "float"):
            build = automatic(native_dir=native, mode=mode)
            guard(build, require_income=True)
            select(False, explicit=True, enabled=False, mode=mode)
            guard(select(True, explicit=True, mode=mode))
        if kit:
            automatic(offline=kit, native_dir=native, expected=False)
        if income_kit:
            build = automatic(offline=income_kit, native_dir=native)
            guard(build, require_income=True)
            invoke(["cmake", "--build", build, "--target", "nemi_headless_kit_check"])
        original_script = path.read_bytes()
        replace(path, original_script[:-1] + b"\0")
        guard(build, False)
        automatic(native_dir=native, expected=False)
        replace(path, original_script)
        guard(automatic(native_dir=native))

        # Losing both the directory and its declaration is a valid plain game,
        # but cannot satisfy an already configured explicit interpreter binding.
        saved = native.rename(base / "saved-native")
        rules.write_text(json.dumps(ordinary), encoding="utf-8")
        verify_inputs("--check")
        verify_inputs("--check", "--require-income-twin", ok=False)
        automatic(native_dir=native, expected=False)
        automatic(native_dir=saved, expected=False)
        saved.rename(native)
        rules.write_text(json.dumps(config), encoding="utf-8")
        guard(automatic(native_dir=native))

    installer.rename(base / installer.name)
    select(False)
    automatic(native_dir=native, expected=False)
    pulse.rename(base / pulse.name)
    select(False)
    config["nativeModules"] = [{"id": "income"}]
    rules.write_text(json.dumps(config), encoding="utf-8")
    select(False, enabled=False)
    guard(select(True))
    guard(automatic())
    verify_inputs("--check")
    verify_inputs("--check", "--installer", ok=False)
    local_income(income)
    shutil.copyfile(income, native / income.name)
    automatic(native_dir=native, expected=False)
    (native / income.name).rename(base / "duplicate")
    income.rename(native / income.name)
    select(False)  # Empty nested directory left next to the flat script.
    income.parent.rename(base / "empty")
    guard(select(True))
    guard(automatic())
    local_income(native / income.name)
    (native / income.name).rename(base / income.name)
    select(False)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("--kit", type=Path, help="Pulse interpreter kit, or a single generic interpreter kit")
    parser.add_argument("--income-kit", type=Path, help="generic interpreter kit without a project installer")
    parser.add_argument("--runtime", type=Path)
    args = parser.parse_args()
    if bool(args.kit or args.income_kit) != bool(args.runtime):
        parser.error("supply --runtime with one or both interpreter kits")
    if args.kit and "project" not in json.loads((args.kit / "manifest.json").read_bytes()):
        if args.income_kit:
            parser.error("--kit must be bound to Pulse when also supplying --income-kit")
        args.income_kit, args.kit = args.kit, None
    with tempfile.TemporaryDirectory() as work:
        exercise(Path(work).resolve(), args.source.resolve(strict=True),
                 args.kit and args.kit.resolve(strict=True), args.runtime and args.runtime.resolve(strict=True),
                 args.income_kit and args.income_kit.resolve(strict=True))
    print("Interpreter project AUTO, module layouts, installer selection and rebuild guards passed.")
