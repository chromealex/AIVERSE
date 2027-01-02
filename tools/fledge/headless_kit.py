#!/usr/bin/env python3
"""Create or verify a generic or project-specific headless source kit for a trusted local build.

The manifest detects stale inputs and accidental changes. It does not authenticate
the producer. Never use an untrusted kit as a build input.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ENGINE = ROOT / "engine/fledge"
BUILDER = ROOT / "tools/fledge/build_battle.py"
RELEASE = ROOT / "tools/release/release_assets.py"
CODECS = ("std/lib/jpeg.c", "std/lib/png.c", "std/lib/stb.c", "std/lib/deflate.c")
WINDOWS_CODECS = ("std/lib/pngsmall.c", "std/lib/deflate_compress.c")
LICENSES = ("LICENSE", "THIRD-PARTY-NOTICES")
VENDORS = ("vendor/libdeflate", "vendor/stb")
REQUIRED = {"program.c", *CODECS, *LICENSES, "vendor/libdeflate/COPYING",
            "vendor/libdeflate/libdeflate.h", "vendor/stb/LICENSE.txt",
            "vendor/stb/stb_image.h", "vendor/stb/stb_image_write.h"}


class KitError(Exception):
    """Only fixed, path-free diagnostics are safe for callers."""


def digest(path):
    if path.is_symlink() or not path.is_file():
        raise KitError("expected a regular file")
    checksum = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            checksum.update(chunk)
    return checksum.hexdigest()


def files(directory):
    if directory.is_symlink() or not directory.is_dir():
        raise KitError("expected a real directory")
    for path in directory.iterdir():
        if path.is_symlink():
            raise KitError("linked inputs are unsupported")
        if path.is_dir():
            yield from files(path)
        elif path.is_file():
            # Finder may add metadata while generating or inspecting a local kit.
            # Never include it in a copy or let it hide a symlink.
            if sys.platform == "darwin" and path.name == ".DS_Store":
                continue
            yield path
        else:
            raise KitError("unexpected file type")


def release(*args):
    return subprocess.check_output([sys.executable, "-B", RELEASE, *args], cwd=ROOT,
                                   stderr=subprocess.DEVNULL, text=True).strip()


def source_digest(path):
    # Several checked-in modules link to a shared source in the repository.
    target = path.resolve(strict=True)
    target.relative_to(ROOT)
    return digest(target)


def bindings(native, pulse_v2):
    if native is None:
        if pulse_v2:
            raise KitError("Pulse v2 requires the test installer")
        return {}, []
    # These two factories are selected explicitly for Skirmish. Their
    # installers live directly in the example, without a native subfolder.
    example = native in (ROOT / "examples/native/libraries", ROOT / "examples/native/strategy")
    if (native.name != "native" and not example) or native.is_symlink() or not native.is_dir():
        raise KitError("expected a project native directory")
    sources = {}
    args = []
    for kind in ("native", "ai"):
        path = native / f"project_{kind}.fdg"
        if path.exists() or path.is_symlink():
            sources[path.name] = digest(path)
            args.extend(["--" + kind, path])
    if not sources:
        raise KitError("no project installers")
    if not example:
        from tools.fledge.build_battle import installer_modules
        try:
            for path in installer_modules(native / "project_native.fdg"):
                sources["fledge/" + path.name] = digest(path)
        except ValueError as exc:
            raise KitError("invalid project installer modules") from exc
    if "project_ai.fdg" in sources:
        if example:
            raise KitError("example factories only provide a native installer")
        # Match build_battle.stage_ai_modules, including additions and removals.
        shared = native.resolve().parent / "fledge"
        if shared.is_symlink():
            raise KitError("linked AI directory")
        for path in shared.glob("*.fdg"):
            if path.name != "real.fdg" and not path.name.endswith("_fdg.fdg"):
                sources["fledge/" + path.name] = digest(path)
    if pulse_v2:
        if native.resolve() != ROOT / "tests/fledge/pulse/native" or "project_native.fdg" not in sources:
            raise KitError("Pulse v2 requires the test installer")
        args.append("--pulse-v2")
    return {"project": sources, "pulse_v2": pulse_v2}, args


def selection(options):
    if options.app == "community":
        if any((options.native_dir, options.pulse_v2, options.rules_project, options.rules, options.rules_map)):
            raise KitError("the community host uses only the built-in Gather installer")
        return {"app": "community"}, []
    project, flags = bindings(options.native_dir, options.pulse_v2)
    root, module, name = options.rules_project, options.rules, options.rules_map
    if not (root or module or name):
        return project, flags
    if not root or not module or module.suffix not in (".fdg", ".json"):
        raise KitError("pair --rules-project with --rules")
    root = root.resolve(strict=True)
    if (root / "native").exists() and (not options.native_dir or
            options.native_dir.resolve() != root / "native"):
        raise KitError("include the project installers")
    from tools.fledge.headless_data import inputs
    from tools.fledge.build_battle import rule_inputs

    index = module if module.suffix == ".json" else None
    names = inputs(root, bound=True, rules_map=name, index=index)
    # Store only digests. The same kit works after moving a complete project.
    # Preserve the registration order and repeated module contents.
    records = [(entry, digest(root / entry)) for entry in sorted(names)]
    ports = [digest(path) for path in rule_inputs(root, module)] if index else []
    identity = [name, module.suffix, digest(module), records, ports]
    project["rules"] = hashlib.sha256(json.dumps(identity).encode()).hexdigest()
    flags.extend(["--rules-project", root, "--rules", module])
    if name:
        flags.extend(["--rules-map", name])
    return project, flags


def metadata(arch, mode, app):
    # Mirror build_battle.stage_sources and stage_host without staging or
    # importing the compiler. Replay build identity uses the CMake version.
    entry = "community.fdg" if app == "community" else "main.fdg"
    paths = [BUILDER, RELEASE, ROOT / "apps/headless/fledge" / entry,
             ENGINE / "fledge.toml", ENGINE / "fledge.lock", ENGINE / "generated/VERSION"]
    paths.extend(p for p in ENGINE.glob("*.fdg")
                 if not p.name.endswith("_test.fdg") and not p.match("test_process_*.fdg"))
    paths.extend(ENGINE.glob("*.c"))
    paths.extend(files(ENGINE / "game"))
    return {"schema": 1, "arch": arch, "mode": mode, "platform": sys.platform,
            "engine": release("version"),
            "fledge": (ENGINE / "generated/VERSION").read_text(encoding="utf-8").strip(),
            "inputs": {p.relative_to(ROOT).as_posix(): source_digest(p) for p in paths}}


def factory_catalog(root, mode, compiler, info):
    # The exact native registration and implementation are checked by the
    # same CMake policy as live AUTO. Only the producer interprets the
    # engine checker. The Lua source itself is always an input file.
    from tools.fledge.headless_data import inputs

    native = root / "native"
    policy = ROOT / "apps/headless/fledge/Default.cmake"
    # The documented BW registration consists solely of a declaration.
    # Validate that exact declaration and the complete engine factory
    # without evaluating any project-supplied CMake commands.
    if not (native / "Income.cpp").exists():
        inputs(root, sample="bw_ai")
        subprocess.run(["cmake", f"-DSAMPLE_NATIVE={native}", "-DEXPECT_FACTORY=copy_bw_ai",
                        "-P", policy], check=True, capture_output=True, timeout=30)
        project, flags = bindings(ROOT / "games/bunker-wars/native", False)
        info.update(project)
        declaration = digest(native / "CMakeLists.txt")
        info["catalog"] = hashlib.sha256(b"bw-ai-v1\0" + declaration.encode("ascii")).hexdigest()
        return flags
    inputs(root, sample="income")
    # The static factory has no Lua owner. Its optional shipped twin is an
    # input to discovery, but is never admitted as a replacement callback.
    typed = subprocess.run(["cmake", f"-DSAMPLE_NATIVE={native}", "-DEXPECT_FACTORY=copy_typed_income",
                            "-P", policy], capture_output=True, timeout=30)
    if typed.returncode == 0:
        installer = ENGINE / "game/income_typed.fdg"
        sources = {p.name: digest(p) for p in sorted(native.iterdir())}
        info["catalog"] = hashlib.sha256(b"typed-income-v1\0" + json.dumps(sources, sort_keys=True).encode()).hexdigest()
        info["project"] = {"project_native.fdg": digest(installer)}
        return ["--native", installer]
    twin = native / "income.twin.lua"
    if twin.is_symlink() or not twin.is_file() or twin.stat().st_size > 16384:
        raise KitError("expected a regular Income tick")
    raw = digest(twin)
    subprocess.run(["cmake", f"-DSAMPLE_NATIVE={native}", f"-DEXPECT_FACTORY=copy_income_{raw}",
                    "-P", policy], check=True, capture_output=True, timeout=30)
    checker = ENGINE / "tools/income_catalog.fdg"
    info["inputs"][checker.relative_to(ROOT).as_posix()] = source_digest(checker)
    if compiler is not None:
        flags = ["--feature", "float"] if mode == "float" else []
        accepted = subprocess.check_output([compiler, "run", "--interpret", *flags,
                                            "tools/income_catalog.fdg", twin], cwd=ENGINE,
                                           stdin=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=60)
        if accepted.strip() != raw.encode("ascii"):
            raise KitError("Income source changed during validation")
    info["catalog"] = raw
    return []


def interpreter_inputs(info, runtime):
    # Pin only the inputs used to rebuild nemi_script locally. The producer's
    # shared library is needed by the compiler's link step, never by the kit.
    info["interpreter"] = {name: digest(runtime / name) for name in
                           ("include/fledge.h", "target/release/libfledge.a")}
    for name in ("Interpreter.c", "Interpreter.h"):
        path = ENGINE / "scripts" / name
        info["inputs"][path.relative_to(ROOT).as_posix()] = source_digest(path)


def identity(arch, mode, options, *, compiler=None, pin=None, runtime=None):
    info = metadata(arch, mode, options.app)
    if options.target_platform:
        info["platform"] = options.target_platform
    if runtime is not None:
        interpreter_inputs(info, runtime)
    catalog = options.catalog_project
    if catalog is not None:
        if (options.app != "headless" or options.pulse_v2 or options.rules_project is not None
                or options.rules is not None or options.rules_map is not None):
            raise KitError("catalog projects cannot use other rule bindings or hosts")
        if catalog.is_symlink() or not catalog.is_dir():
            raise KitError("expected a catalog project directory")
        root = catalog.resolve(strict=True)
        native = root / "native"
        if compiler is None:
            if not isinstance(pin, str) or not re.fullmatch("[0-9a-f]{64}", pin):
                raise KitError("expected a catalog digest")
        elif subprocess.check_output([compiler, "--version"], text=True,
                                     stderr=subprocess.DEVNULL).strip() != info["fledge"]:
            raise KitError("catalog validation requires the pinned compiler")
        if not options.native_dir and (native / "CMakeLists.txt").is_file():
            flags = factory_catalog(root, mode, compiler, info)
            return info, flags
        if (native.exists() != bool(options.native_dir)
                or options.native_dir and options.native_dir.resolve(strict=True) != native):
            raise KitError("include only the catalog project installers")
        checker = ENGINE / "tools/wizard_catalog.fdg"
        info["inputs"][checker.relative_to(ROOT).as_posix()] = source_digest(checker)
        from tools.fledge.headless_data import inputs

        # Only creation runs the interpreter. Recheck the same ordered map
        # registrations and source bytes offline, including after generation.
        wizard = argparse.Namespace(check=compiler is None, wizard_compiler=compiler,
                                    wizard_work=options.directory.absolute().parent,
                                    wizard_float=mode == "float", wizard_digest=pin)
        inputs(root, bound=True, catalog=True, wizard=wizard)
        if not wizard.wizard_digest:
            raise KitError("built-in registrations use a generic kit")
        info["catalog"] = wizard.wizard_digest
    project, flags = selection(options)
    return info | project, flags


def payload(directory, target_platform=sys.platform):
    required = REQUIRED | set(WINDOWS_CODECS) if target_platform == "win32" else REQUIRED
    result = {}
    for path in files(directory):
        name = path.relative_to(directory).as_posix()
        if name == "manifest.json":
            continue
        if name not in required and not name.startswith(("vendor/libdeflate/", "vendor/stb/")):
            raise KitError("unexpected kit file")
        result[name] = digest(path)
    if not required.issubset(result) or not (directory / "program.c").stat().st_size:
        raise KitError("incomplete kit")
    return result


def create(directory, arch, mode, options):
    executable = shutil.which(os.environ.get("FLEDGE", ""))
    if not executable:
        raise KitError("set FLEDGE to the pinned release compiler")
    compiler = Path(executable).resolve(strict=True)
    checkout = compiler.parent.parent.parent
    if compiler.parent != checkout / "target/release":
        raise KitError("expected the release compiler in a Fledge checkout")
    if directory.exists() or directory.is_symlink():
        raise FileExistsError
    directory.parent.mkdir(parents=True, exist_ok=True)
    runtime = checkout if options.interpreter else None
    before, flags = identity(arch, mode, options, compiler=compiler, runtime=runtime)
    if options.target_platform == "win32":
        # Replay build IDs and path handling use Fledge's compile-time OS.
        flags.extend(["--target-os", "windows"])
    if options.interpreter:
        flags.extend(["--interpreter", options.interpreter])
    # The compiler writes scratch data adjacent to its output. Only expose
    # the translation unit after a successful locked build.
    with tempfile.TemporaryDirectory(dir=directory.parent, prefix=".nemi-kit-") as work:
        program = Path(work) / "program.c"
        subprocess.run([sys.executable, "-B", BUILDER, "--app", options.app, "--emit-c-only",
                        "--release", "--numeric-mode", mode, "--target-arch", arch, *flags, program],
                       cwd=ROOT, env=dict(os.environ, FLEDGE=str(compiler)), check=True,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        directory.mkdir()
        program.rename(directory / "program.c")
    codecs = CODECS + WINDOWS_CODECS if before["platform"] == "win32" else CODECS
    for name in (*codecs, *LICENSES):
        target = directory / name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(checkout / name, target, follow_symlinks=False)
    for name in VENDORS:
        for path in files(checkout / name):
            target = directory / path.relative_to(checkout)
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(path, target)
    if before != identity(arch, mode, options, pin=before.get("catalog"), runtime=runtime)[0]:
        raise KitError("headless inputs changed during generation")
    before["files"] = payload(directory, before["platform"])
    release("scan-paths", "--root", ROOT, "--root", checkout, "--root", directory, directory)
    # No manifest on a failed or partial generation.
    with (directory / "manifest.json").open("x", encoding="utf-8", newline="\n") as out:
        json.dump(before, out, sort_keys=True, indent=2)
        out.write("\n")


def verify(directory, arch, mode, options):
    path = directory / "manifest.json"
    if directory.is_symlink() or path.is_symlink() or not path.is_file():
        raise KitError("missing or linked manifest")
    raw = path.read_bytes()
    if options.manifest_sha256 is not None and hashlib.sha256(raw).hexdigest() != options.manifest_sha256:
        raise KitError("distribution manifest mismatch")
    manifest = json.loads(raw.decode("utf-8"))
    if not isinstance(manifest, dict):
        raise KitError("unexpected manifest structure")
    expected, _ = identity(arch, mode, options, pin=manifest.get("catalog"),
                           runtime=options.interpreter_runtime)
    if set(manifest) != set(expected) | {"files"}:
        raise KitError("unexpected manifest structure")
    # Git may convert the sole VERSION line on checkout. Match the exact
    # bytes of either terminated form of this pin. No other input, payload
    # or manifest digest is normalized.
    pin = "engine/fledge/generated/VERSION"
    inputs = manifest.get("inputs")
    if isinstance(inputs, dict) and inputs.get(pin) != expected["inputs"][pin]:
        version = expected["fledge"].encode("utf-8")
        if version and b"\n" not in version and b"\r" not in version:
            pins = {hashlib.sha256(version + eol).hexdigest() for eol in (b"\n", b"\r\n")}
            if expected["inputs"][pin] in pins and isinstance(inputs.get(pin), str) and inputs[pin] in pins:
                expected["inputs"][pin] = inputs[pin]
    for key, value in expected.items():
        if type(manifest[key]) is not type(value) or manifest[key] != value:
            raise KitError("stale or incompatible " + key)
    if manifest["files"] != payload(directory, expected["platform"]):
        raise KitError("kit file mismatch")


class Parser(argparse.ArgumentParser):
    def error(self, message):
        self.exit(2, "Invalid kit arguments. See --help.\n")


def main():
    parser = Parser(description=__doc__, prog="headless_kit.py")
    parser.add_argument("command", choices=("create", "verify"))
    parser.add_argument("directory", type=Path)
    parser.add_argument("--app", choices=("headless", "community"), default="headless")
    parser.add_argument("--arch", required=True, choices=("arm64", "x86_64"))
    parser.add_argument("--target-platform", choices=("win32",), help="target Windows from a non-Windows producer")
    parser.add_argument("--mode", required=True, choices=("deterministic", "float"))
    parser.add_argument("--native-dir", type=Path, help="project native folder with Fledge installers")
    parser.add_argument("--pulse-v2", action="store_true", help="use the alternate Pulse test logic")
    parser.add_argument("--catalog-project", type=Path, help="project with validated scripts or a pinned Income or BW factory")
    parser.add_argument("--rules-project", type=Path, help="project with the original simulation scripts")
    parser.add_argument("--rules", type=Path, help="Fledge registration module or JSON map index")
    parser.add_argument("--rules-map", help="relative map adding script entries")
    parser.add_argument("--interpreter", type=Path, help="create with the local nemi_script shared library")
    parser.add_argument("--interpreter-runtime", type=Path, help="verify against a local Fledge runtime root")
    parser.add_argument("--manifest-sha256", help="expected manifest digest from the source distribution")
    args = parser.parse_args()
    if args.target_platform == "win32":
        if (args.app != "headless" or args.arch != "x86_64" or args.mode != "deterministic"
                or args.pulse_v2 or any(value is not None for value in (
                    args.native_dir, args.catalog_project, args.rules_project, args.rules, args.rules_map,
                    args.interpreter, args.interpreter_runtime))):
            parser.error("Windows kits require generic deterministic x86_64 headless")
    if args.command == "create" and args.manifest_sha256 is not None:
        parser.error("manifest digests are for verification only")
    if args.interpreter or args.interpreter_runtime:
        # Creation links a temporary native executable. At verification the
        # requested CMake slice and manifest must agree, even when Python
        # itself runs under translation (for example via Intel CMake).
        machine = platform.machine().lower()
        if (sys.platform not in ("darwin", "linux") or args.app != "headless"
                or (args.command == "create" and args.arch != ("arm64" if machine == "aarch64" else machine))
                or args.catalog_project):
            parser.error("interpreter kits require native headless without catalog bindings")
        if args.interpreter:
            library = "libnemi_script.dylib" if sys.platform == "darwin" else "libnemi_script.so"
            if (args.command != "create" or args.interpreter.name != library
                    or args.interpreter.is_symlink() or not args.interpreter.is_file()):
                parser.error("expected a local interpreter library for creation")
        if args.interpreter_runtime and args.command != "verify":
            parser.error("runtime roots are for verification only")
    sys.path.insert(0, str(ROOT))
    for key in ("native_dir", "rules", "rules_project", "catalog_project", "interpreter", "interpreter_runtime"):
        path = getattr(args, key)
        if path:
            setattr(args, key, path.absolute())
    try:
        action = create if args.command == "create" else verify
        action(args.directory.absolute(), args.arch, args.mode, args)
    except KitError as error:
        sys.exit("Headless kit: " + str(error))
    except FileExistsError:
        sys.exit("Headless kit: expected a new directory")
    except (OSError, ValueError, RecursionError, RuntimeError, subprocess.SubprocessError):
        sys.exit("Headless kit: cannot " + args.command + " with these inputs")


if __name__ == "__main__":
    main()
