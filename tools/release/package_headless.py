"""Write trusted generic headless and paired application kits into an engine ZIP."""
import hashlib
import json
from pathlib import Path
import stat
import subprocess
import sys
import tempfile
import zipfile

from headless_sources import replacements

PLANET_NATIVE = "examples/native/world_processes/planet-demo/native"
BW_NATIVE = "games/bunker-wars/native"
DEST = "apps/headless/fledge/distribution"
PLATFORMS = {"macos": "darwin", "linux": "linux", "windows": "win32"}


def produce(args, root, cache):
    """Build only the current generic CMake targets. Never glob a producer tree."""
    paired = [name for name in ("community", "planet", "bw") if getattr(args, "headless_" + name, False)]
    if args.headless_kit or args.no_headless_kits:
        if paired:
            raise SystemExit(f"Use --headless-{paired[0]} with a generic producer")
        return args.headless_kit
    build = Path(args.headless_producer or args.bin).absolute()
    config = cache(build)
    slices = config.get("NEMI_HEADLESS_DISTRIBUTION_ARCHES", "")
    if not slices:
        if args.headless_producer or paired:
            raise SystemExit("Expected a generic Fledge headless producer")
        return []
    mode = config.get("NEMI_NUMERIC_MODE")
    platform = PLATFORMS[args.platform]
    allowed = {"x86_64", "arm64"}
    if args.platform == "macos":
        allowed = {"arm64;x86_64"} if args.mac_arch == "universal" else {"arm64"}
    if platform != sys.platform or mode not in ("deterministic", "float") or slices not in allowed:
        raise SystemExit("Headless producer does not match the SDK platform, CPU or numeric mode")
    # Only the named trusted build of this checkout may supply targets. No
    # shell or executable paths from the CMake cache are used here.
    if (not config.get("CMAKE_HOME_DIRECTORY") or not config.get("CMAKE_CACHEFILE_DIR")
            or Path(config["CMAKE_HOME_DIRECTORY"]).resolve() != Path(root).resolve()
            or Path(config["CMAKE_CACHEFILE_DIR"]).resolve() != build.resolve()):
        raise SystemExit("Headless producer does not belong to this checkout and build")
    targets = ["nemi_headless_distribution"]
    suffixes = [""]
    for name in paired:
        targets.append(f"nemi_{name}_distribution")
        suffixes.append("-" + name)
    try:
        subprocess.run(["cmake", "--build", build, "--config", "Release", "--target", *targets],
                       check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    except (OSError, subprocess.SubprocessError) as error:
        raise SystemExit("Cannot build headless source kits. Check the distribution targets.") from error
    if cache(build) != config:
        raise SystemExit("Producer was reconfigured. Check the new configuration and package again.")
    directory = build / "headless-distribution"
    if directory.is_symlink():
        raise SystemExit("Linked headless distribution directory")
    return [directory / f"{platform}-{arch}-{mode}{suffix}"
            for arch in slices.split(";") for suffix in suffixes]


def _entry(name):
    info = zipfile.ZipInfo("Nemi/" + name)
    info.create_system = 3
    info.external_attr = (stat.S_IFREG | 0o644) << 16
    info.compress_type = zipfile.ZIP_DEFLATED
    return info


def _write(z, dest, directory, manifest, raw, pin):
    # Copy the exact inventory accepted by the verifier. Check the bytes
    # while streaming them to the temporary ZIP, including the large C file.
    for name, expected in sorted(manifest["files"].items()):
        if "\\" in name or ":" in name or any(part in ("", ".", "..") for part in name.split("/")):
            raise ValueError("invalid payload name")
        digest = hashlib.sha256()
        with (directory / name).open("rb") as src, z.open(_entry(dest + "/" + name), "w") as out:
            for chunk in iter(lambda: src.read(1024 * 1024), b""):
                digest.update(chunk)
                out.write(chunk)
        if digest.hexdigest() != expected:
            raise ValueError("payload changed during packaging")
    z.writestr(_entry(dest + "/manifest.json"), raw)
    z.writestr(_entry(dest + ".sha256"), pin + "\n")


def _unique(items):
    result = dict(items)
    if len(result) != len(items):
        raise ValueError("duplicate manifest field")
    return result


def _factory_files(native, bw):
    names = {path.name for path in native.iterdir()}
    if bw:
        controller = native / "bw-ai"
        if controller.is_symlink() or not controller.is_dir():
            raise ValueError("invalid controller directory")
        names.remove("bw-ai")
        names.update("bw-ai/" + path.name for path in controller.iterdir())
    return names


def _staged(name):
    # Same non-recursive selection as headless_kit.bindings.
    return "/" not in name and name.endswith(".fdg") and name != "real.fdg" and not name.endswith("_fdg.fdg")


def _same(raw, current, name):
    if raw != current:
        lf = current.replace(b"\r\n", b"\n")
        if name.endswith(".fdg") or raw not in (lf, lf.replace(b"\n", b"\r\n")):
            raise ValueError("factory changed")


def _source(archive, path, key, excluded):
    member = archive.getmember(key)
    if path.is_symlink() or not path.is_file() or not member.isfile() or member.name.startswith(excluded):
        raise ValueError("invalid project source")
    if key.endswith(".fdg"):
        if member.size != path.stat().st_size:
            raise ValueError("project source size mismatch")
    elif not 0 < member.size <= 65536:
        raise ValueError("invalid native factory input")
    raw = archive.extractfile(member).read()
    _same(raw, path.read_bytes(), key)
    return raw


def _project(archive, root, manifest, excluded):
    # Never run project CMake or resolve a source path supplied by a kit.
    project = manifest["project"]
    if not isinstance(project, dict) or manifest.get("pulse_v2") is not False:
        raise ValueError("unexpected project binding")
    bw = "project_ai.fdg" in project
    relative = BW_NATIVE if bw else PLANET_NATIVE
    native = Path(root).resolve() / relative
    if native.resolve(strict=True) != native:
        raise ValueError("linked native factory")
    # The BW policy recognizes only the sibling of the engine policy tree.
    # A separate source checkout must match that same pinned inventory.
    engine = Path(__file__).resolve().parents[2]
    canonical = engine / relative
    policy = engine / "apps/headless/fledge/Default.cmake"
    subprocess.run(["cmake", f"-DSAMPLE_NATIVE={canonical}", "-DEXPECT_FACTORY=ON",
                    "-P", policy], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    prefix = relative + "/"
    names = _factory_files(canonical, bw)
    archived = {m.name[len(prefix):] for m in archive.getmembers() if m.name.startswith(prefix)
                and not (bw and m.name == prefix + "bw-ai" and m.isdir())}
    if archived != names or _factory_files(native, bw) != names:
        raise ValueError("factory inventory mismatch")
    pins = {}
    for name in names:
        raw = _source(archive, native / name, prefix + name, excluded)
        if canonical != native:
            _same(raw, (canonical / name).read_bytes(), name)
        if name in ("project_native.fdg", "project_ai.fdg"):
            pins[name] = hashlib.sha256(raw).hexdigest()
    if bw:
        shared = native.parent / "fledge"
        if shared.is_symlink() or not shared.is_dir():
            raise ValueError("invalid shared source directory")
        prefix = shared.relative_to(Path(root).resolve()).as_posix() + "/"
        names = {path.name for path in shared.iterdir() if _staged(path.name)}
        archived = {m.name[len(prefix):] for m in archive.getmembers() if m.name.startswith(prefix)
                    and _staged(m.name[len(prefix):])}
        if not names or archived != names:
            raise ValueError("controller source inventory mismatch")
        for name in names:
            raw = _source(archive, shared / name, prefix + name, excluded)
            pins["fledge/" + name] = hashlib.sha256(raw).hexdigest()
    if project != pins:
        raise ValueError("project installer mismatch")
    return native, "-bw" if bw else "-planet"


def include(z, archive, args, root, excluded, version):
    """Return overrides for git archive members whose exact bytes the kit requires."""
    try:
        if any(m.name == DEST or m.name.startswith(DEST + "/") for m in archive.getmembers()):
            raise ValueError("duplicate distribution")
        cmake = archive.getmember("CMakeLists.txt")
        if not cmake.isfile() or f"project(NEMI VERSION {version} ".encode() not in archive.extractfile(cmake).read():
            raise ValueError("source version mismatch")
        tools = Path(root) / "tools"
        used = set()
        required = set()
        overrides = {}
        for folder in args.headless_kit:
            directory = Path(folder).absolute()
            raw = (directory / "manifest.json").read_bytes()
            manifest = json.loads(raw, object_pairs_hook=_unique)
            if not isinstance(manifest, dict):
                raise ValueError("invalid kit manifest")
            arch, mode = manifest["arch"], manifest["mode"]
            platform = PLATFORMS[args.platform]
            if platform != manifest["platform"] or version != manifest["engine"]:
                raise ValueError("incompatible kit")
            if args.platform == "macos" and args.mac_arch == "arm64" and arch != "arm64":
                raise ValueError("incompatible architecture")
            pin = hashlib.sha256(raw).hexdigest()
            app = manifest.get("app", "headless")
            if app not in ("headless", "community"):
                raise ValueError("unsupported application")
            verify = [sys.executable, "-B", tools / "fledge/headless_kit.py", "verify", directory,
                      "--arch", arch, "--mode", mode, "--app", app, "--manifest-sha256", pin]
            dest = f"{DEST}/{platform}-{arch}-{mode}"
            if "project" in manifest:
                if app != "headless":
                    raise ValueError("unexpected project host")
                native, suffix = _project(archive, root, manifest, excluded)
                verify.extend(["--native-dir", native])
                required.add(dest)
                dest += suffix
            elif app == "community":
                required.add(dest)
                dest += "-community"
            subprocess.run(verify, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            if dest in used:
                raise ValueError("duplicate kit")
            used.add(dest)
            for name, data in replacements(archive, manifest, excluded).items():
                if overrides.setdefault(name, data) != data:
                    raise ValueError("inconsistent sources")
            subprocess.run([sys.executable, "-B", tools / "release/release_assets.py", "scan-paths",
                            "--root", root, "--root", args.bin, "--root", directory,
                            "--root", directory.parent, "--root", tempfile.gettempdir(), directory],
                           check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            _write(z, dest, directory, manifest, raw, pin)
        if required - used:
            raise ValueError("paired kit requires a matching generic headless kit")
        return overrides
    except (OSError, KeyError, TypeError, ValueError, RecursionError, subprocess.SubprocessError) as error:
        raise SystemExit("Cannot include headless kit. Check source revision, target, payload and path privacy.") from error
