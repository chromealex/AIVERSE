#!/usr/bin/env python3
"""Build a standalone network or headless CLI with FLEDGE and the locked engine packages."""
import argparse
from contextlib import contextmanager
import errno
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ENGINE = ROOT / "engine/fledge"
SYSTEM = ROOT / "engine/system/fledge"
TRANSPORT = ("net_ways", "sockets", "lines", "native", "jni", "tls_apple",
             "tls_java", "tls_openssl", "tls_schannel")


@contextmanager
def staging_directory(parent):
    finished = False
    try:
        with tempfile.TemporaryDirectory(dir=parent, prefix=".nemi-stage-") as temp:
            yield Path(temp)
            finished = True
    except OSError as error:
        # Finder can write metadata between the last unlink and rmdir.
        if (not finished or sys.platform != "darwin" or error.errno != errno.ENOTEMPTY
                or error.filename != temp):
            raise
        folder = Path(temp)
        metadata = folder / ".DS_Store"
        if (folder.is_symlink() or list(folder.iterdir()) != [metadata]
                or metadata.is_symlink() or not metadata.is_file()):
            raise
        print("Finder metadata remained in the staging directory", file=sys.stderr)


def stage(source, folder):
    try:
        (folder / source.name).symlink_to(source, target_is_directory=source.is_dir())
    except OSError:
        # Windows hosts may lack the privilege to create symbolic links.
        if source.is_dir():
            shutil.copytree(source, folder / source.name)
        else:
            shutil.copyfile(source, folder / source.name)


def stage_ai_modules(folder, ai):
    # A project may share its Fledge decisions with its native bridge.
    # Keep the engine numeric module and omit generated C bridge entry points.
    source_dir = ai.resolve().parent.parent / "fledge"
    if ai.parent.name != "native" or not source_dir.is_dir():
        return
    for source in sorted(source_dir.glob("*.fdg")):
        if source.name == "real.fdg" or source.name.endswith("_fdg.fdg"):
            continue
        target = folder / source.name
        if target.exists():
            if target.samefile(source):
                continue
            raise ValueError(f"AI module conflicts with engine module: {source.name}")
        stage(source, folder)


def stage_sources(folder, rules=None, native=None, ai=None, server=None):
    overrides = {"project_native.fdg": native, "project_ai.fdg": ai, "project_server.fdg": server}
    for source in [*ENGINE.glob("*.fdg"), *ENGINE.glob("*.c"), ENGINE / "game"]:
        if source.name.endswith("_test.fdg") or source.match("test_process_*.fdg"):
            continue
        if rules and source.name == "headless_binding.fdg":
            continue
        if replacement := overrides.get(source.name):
            shutil.copyfile(replacement, folder / source.name)
        else:
            stage(source, folder)
    if ai:
        stage_ai_modules(folder, ai)


def _document(path):
    from tools.pkg.asset_packs import strip_comments

    return json.loads(strip_comments(path.read_text(encoding="utf-8-sig")))


def rules_document(project):
    """The build dependency and the staged rules must name the same file."""
    root = project.resolve()

    def inside(name):
        path = (root / name).resolve()
        if not path.is_relative_to(root):
            raise ValueError("rule document outside project")
        return path

    return inside(_document(inside("game.json")).get("rules", "rules.json"))


def rule_fragments(first, read):
    """Match game_data._add. Append each document before its children."""
    seen = set()

    def visit(path):
        key = Path(os.path.normpath(path))
        if key in seen:
            raise ValueError("repeated rules fragment")
        seen.add(key)
        doc = read(path)
        if not isinstance(doc, dict):
            raise ValueError("expected rules object")
        yield path, doc
        includes = doc.get("include", [])
        if isinstance(includes, str):
            includes = [includes]
        if not isinstance(includes, list):
            raise ValueError("expected include list")
        for item in includes:
            if not isinstance(item, str) or not item or Path(item).is_absolute():
                raise ValueError("expected relative include")
            yield from visit(path.parent / item)

    yield from visit(first)


def rules_documents(project):
    first = rules_document(project)

    def read(path):
        if not path.resolve().is_relative_to(first.parent) or any(c in str(path) for c in ";\n\r"):
            raise ValueError("invalid rules dependency")
        return _document(path)

    return dict(rule_fragments(first, read))


def _entries(docs):
    names = []
    for doc in docs:
        entries = doc.get("scripts", [])
        if isinstance(entries, list):
            names.extend(n for n in entries if isinstance(n, str))
    return tuple(dict.fromkeys(names))


def _registrations(index, sequences):
    # A replay carries script entries and bytes. It cannot disambiguate
    # two different ports of the same entries by project file name.
    files = _document(index)
    expected = {name for name, entries in sequences.items() if entries}
    if not expected or not isinstance(files, dict) or set(files) != expected:
        raise ValueError("register exactly the maps with simulation scripts")
    choices = {}
    for name in sorted(expected):
        value = files[name]
        if not isinstance(value, str) or Path(value).is_absolute():
            raise ValueError("expected relative Fledge module")
        module = (index.parent / value).resolve()
        if (not module.is_relative_to(index.parent.resolve()) or module.suffix != ".fdg"
                or not module.is_file() or any(c in str(module) for c in ";\r\n")):
            raise ValueError("invalid indexed Fledge module")
        entries = sequences[name]
        if choices.setdefault(entries, module) != module:
            raise ValueError("conflicting ports for identical scripts")
    return choices


def _map_documents(project):
    root = project.resolve()
    maps = _document(root / "game.json").get("maps")
    if not isinstance(maps, list):
        raise ValueError("expected project maps")
    for item in maps:
        name = item.get("file") if isinstance(item, dict) else None
        if not isinstance(name, str) or Path(name).is_absolute() or any(c in name for c in ";\r\n"):
            raise ValueError("expected project map file")
        path = (root / name).resolve()
        if not path.is_relative_to(root):
            raise ValueError("rule map outside project")
        yield name, path, _document(path)


def rule_inputs(project, module):
    docs = rules_documents(project)
    yield from docs
    if module.suffix == ".json":
        sequences = {}
        for name, path, doc in _map_documents(project):
            yield path
            sequences[name] = _entries([*docs.values(), doc])
        yield from _registrations(module, sequences).values()


def stage_rules(folder, module, project, rules_map=None):
    """Bind the compiled module to the ordered rules entries and their source bytes."""
    root = project.resolve()
    docs = list(rules_documents(root).values())
    if module.suffix == ".json":
        if rules_map is not None:
            raise ValueError("rules index cannot be combined with a single rules map")
        sequences = {name: _entries([*docs, doc]) for name, _, doc in _map_documents(root)}
        choices = _registrations(module, sequences)
    else:
        if rules_map is not None:
            path = (root / rules_map).resolve()
            if not path.is_relative_to(root):
                raise ValueError("rule map outside project")
            docs.append(_document(path))
        entries = _entries(docs)
        if not entries:
            raise ValueError("expected an ordered scripts list in the project rules or map")
        choices = {entries: module}
    hashes = {}
    for source in sorted((root / "scripts").rglob("*.lua")):
        if not source.resolve().is_relative_to(root):
            raise ValueError("rule source outside project")
        hashes[source.relative_to(root).as_posix()] = hashlib.sha256(source.read_bytes()).hexdigest()
    if any(n not in hashes for names in choices for n in names):
        raise ValueError("missing Lua entry under scripts/")
    # Never overwrite the generic source through a staging symlink.
    with (folder / "headless_binding.fdg").open("x", encoding="utf-8") as out:
        out.write("use game/headless_rules\n")
        imports = {}
        variants = []
        for names, source in choices.items():
            if source not in imports:
                name = "project_rules" if not imports else f"project_rules_{len(imports)}"
                imports[source] = name
                out.write(f"use {name}\n")
                with (folder / (name + ".fdg")).open("xb") as target:
                    target.write(source.read_bytes())
            variants.append("names: " + json.dumps(names, ensure_ascii=False) +
                            "\n\t\tregister: " + imports[source] + ".register")
        out.write("\nfn compiled() -> headless_rules.Binding? {\n")
        out.write("\treturn headless_rules.Binding {\n")
        out.write("\t\t" + variants[0] + "\n")
        out.write("\t\thashes: " + json.dumps(hashes, ensure_ascii=False) + "\n")
        out.write("\t\talternatives: [")
        out.write(", ".join("headless_rules.Registration {" + variant + "}" for variant in variants[1:]))
        out.write("]\n\t}\n}\n")


NETWORK = ("battle", "city", "server", "netbot", "voxel-server", "actor-server", "actor-probe")


def stage_host(folder, app):
    if app in NETWORK:
        modules = TRANSPORT + (("match_ports",) if app == "server" else ())
        for name in modules:
            stage(SYSTEM / (name + ".fdg"), folder)
        for name in ("SocketHost.c", "NativeCall.c", "AppleCalls.c"):
            stage(SYSTEM / name, folder)
    entry = ROOT / "apps" / app / "fledge/main.fdg"
    if app in ("actor-server", "actor-probe"):
        entry = ROOT / "apps/actor/fledge" / (app.split("-")[1] + ".fdg")
    if app == "voxel-server":
        entry = ROOT / "games/voxel-sandbox/apps/fledge/server.fdg"
    if app == "community":
        entry = ROOT / "apps/headless/fledge/community.fdg"
    shutil.copyfile(entry, folder / "main.fdg")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--app", choices=(*NETWORK, "headless", "community"), default="battle")
    parser.add_argument("--numeric-mode", choices=("deterministic", "float"), default="deterministic",
                        help="headless simulation number format")
    parser.add_argument("--emit-c-only", action="store_true", help="keep generated C for a standalone CMake target")
    parser.add_argument("--target-arch", help="architecture of the CMake executable for replay compatibility")
    parser.add_argument("--release", action="store_true", help="enable native optimizations")
    parser.add_argument("--rules", type=Path, help="Fledge register(s) module or JSON map-to-module index")
    parser.add_argument("--interpreter", type=Path, help="shared libnemi_script for native headless")
    parser.add_argument("--pulse-v2", action="store_true", help="use the second Pulse test installer")
    parser.add_argument("--native", type=Path, help="Fledge project installer, compiled into the headless runner")
    parser.add_argument("--server-extensions", type=Path, help="Fledge server extension registry for --app server")
    parser.add_argument("--ai", type=Path, help="Fledge module defining policies() for the headless runner")
    parser.add_argument("--rules-map", type=Path, help="map under --rules-project whose scripts follow the rules entries")
    parser.add_argument("--rules-project", type=Path, help="project whose Lua scripts were ported by --rules")
    args = parser.parse_args()
    if args.app in NETWORK and args.app not in ("voxel-server", "city") and args.numeric_mode == "float":
        parser.error("float mode requires --app headless, community, city or voxel-server")
    if args.emit_c_only and not args.release:
        parser.error("--emit-c-only requires --release")
    if args.target_arch and not args.emit_c_only:
        parser.error("--target-arch requires --emit-c-only")
    if args.interpreter:
        library = "libnemi_script.dylib" if sys.platform == "darwin" else "libnemi_script.so"
        if (args.app != "headless" or sys.platform not in ("darwin", "linux")
                or args.interpreter.name != library or not args.interpreter.is_file()):
            parser.error(f"--interpreter requires --app headless and an existing {library}")
    if args.rules or args.rules_project or args.rules_map:
        if args.app not in ("headless", "battle", "server", "netbot", "city") or not args.rules or not args.rules_project:
            parser.error("--rules and --rules-project must be paired with --app headless, battle, server, netbot or city")
        sys.path.insert(0, str(ROOT))
    if args.native and (args.app != "headless" or not args.native.is_file() or args.native.suffix != ".fdg"):
        parser.error("--native requires --app headless and an existing .fdg installer")
    if args.pulse_v2 and (not args.native or args.native.resolve() !=
                          ROOT / "tests/fledge/pulse/native/project_native.fdg"):
        parser.error("--pulse-v2 requires the Pulse test installer")
    if args.ai and (args.app != "headless" or not args.ai.is_file() or args.ai.suffix != ".fdg"):
        parser.error("--ai requires --app headless and an existing .fdg policy module")
    registry = args.server_extensions
    if registry and (args.app != "server" or not registry.is_file() or registry.suffix != ".fdg"):
        parser.error("--server-extensions requires --app server and a Fledge registry")
    output = args.output.resolve()
    compiler = shutil.which(os.environ.get("FLEDGE", "fledge"))
    if not compiler:
        parser.error("set FLEDGE to the pinned compiler")
    compiler = Path(compiler).resolve()
    expected = (ENGINE / "generated/VERSION").read_text(encoding="utf-8").strip()
    version = subprocess.check_output([compiler, "--version"], text=True).strip()
    if version != expected:
        parser.error(f"engine/fledge/generated/VERSION requires {expected}, found {version}")
    output.parent.mkdir(parents=True, exist_ok=True)
    with staging_directory(output.parent) as folder:
        stage_sources(folder, args.rules, args.native, args.ai, registry)
        if args.rules:
            try:
                stage_rules(folder, args.rules, args.rules_project, args.rules_map)
            except (OSError, ValueError) as error:
                parser.error(str(error))
        stage_host(folder, args.app)
        if args.app not in ("battle", "netbot", "voxel-server", "city"):
            # Replay::currentBuildId takes the same engine version as the CMake project.
            release = ROOT / "tools/release/release_assets.py"
            engine = subprocess.check_output([sys.executable, "-B", release, "version"], text=True).strip()
            prefix = f"nemi-{engine}|{version.replace(' ', '_')}|"
            (folder / "standalone_build.fdg").write_text(
                f"const PREFIX = {json.dumps(prefix)}\n", encoding="utf-8")
        for path in (ENGINE / "fledge.toml", ENGINE / "fledge.lock"):
            shutil.copyfile(path, folder / path.name)
        env = dict(os.environ, TMPDIR=str(folder))
        home = Path(os.environ.get("FLEDGE_HOME", Path.home() / ".fledge")).resolve()
        env["FLEDGE_HOME"] = str(home)
        subprocess.run([compiler, "fetch", "--locked"], cwd=folder, env=env, check=True)
        # Runtime diagnostics include package filenames. Refer to the verified
        # package cache by a relative path to keep user directories out of them.
        (folder / "packages").mkdir()
        stage(home / "pkg", folder / "packages")
        env["FLEDGE_HOME"] = "packages"
        flags = ["--release"] if args.release else []
        if args.interpreter:
            stage(args.interpreter.absolute(), folder)
            loader = "DYLD_LIBRARY_PATH" if sys.platform == "darwin" else "LD_LIBRARY_PATH"
            for key in ("LIBRARY_PATH", loader):
                env[key] = str(folder) + (os.pathsep + env[key] if env.get(key) else "")
            flags.extend(("--feature", "interpreter"))
        if args.numeric_mode == "float":
            flags.extend(("--feature", "float"))
        if args.pulse_v2:
            flags.extend(("--feature", "pulse_v2"))
        if args.emit_c_only:
            # Fledge also links a host binary. It may have a different CPU
            # from the replay ID specified for CMake, so keep it temporary.
            env["FLEDGE_EMIT_C"] = str(output)
            output = folder / ("reference.exe" if os.name == "nt" else "reference")
            if args.target_arch:
                flags.extend(("--target-arch", args.target_arch))
        subprocess.run([compiler, "build", *flags, "main.fdg", "-o", output],
                       cwd=folder, env=env, check=True)


if __name__ == "__main__":
    main()
