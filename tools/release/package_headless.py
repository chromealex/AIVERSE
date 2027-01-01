"""Write trusted generic headless and paired community or planet kits into an engine ZIP."""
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
DEST = "apps/headless/fledge/distribution"
PLATFORMS = {"macos": "darwin", "linux": "linux", "windows": "win32"}


def produce(args, root, cache):
    """Build only the current generic CMake targets. Never glob a producer tree."""
    planet = getattr(args, "headless_planet", False)
    if args.headless_kit or args.no_headless_kits:
        if planet:
            raise SystemExit("Use --headless-planet with a generic producer")
        if args.headless_community:
            raise SystemExit("Use --headless-community with a generic producer")
        return args.headless_kit
    build = Path(args.headless_producer or args.bin).absolute()
    config = cache(build)
    slices = config.get("NEMI_HEADLESS_DISTRIBUTION_ARCHES", "")
    if not slices:
        if args.headless_producer or args.headless_community or planet:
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
    if args.headless_community:
        targets.append("nemi_community_distribution")
        suffixes.append("-community")
    if planet:
        targets.append("nemi_planet_distribution")
        suffixes.append("-planet")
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


def _planet(archive, root, manifest, excluded):
    # Only the engine's own pinned factory may be distributed. Never run
    # project CMake or resolve a source path supplied by a kit.
    native = Path(root).resolve() / PLANET_NATIVE
    if native.resolve(strict=True) != native or manifest.get("pulse_v2") is not False:
        raise ValueError("unexpected project binding")
    policy = Path(__file__).resolve().parents[2] / "apps/headless/fledge/Default.cmake"
    subprocess.run(["cmake", f"-DSAMPLE_NATIVE={native}", "-DEXPECT_FACTORY=copy_planet_demo",
                    "-P", policy], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    # The installer is recorded separately from manifest.inputs. Verify
    # all five factory files in the release tree as well as the checkout.
    prefix = PLANET_NATIVE + "/"
    names = {path.name for path in native.iterdir()}
    if {m.name[len(prefix):] for m in archive.getmembers() if m.name.startswith(prefix)} != names:
        raise ValueError("planet factory inventory mismatch")
    for name in names:
        path = native / name
        member = archive.getmember(prefix + name)
        if (path.is_symlink() or not path.is_file() or not member.isfile()
                or member.name.startswith(excluded) or not 0 < member.size <= 65536):
            raise ValueError("invalid planet source")
        raw = archive.extractfile(member).read()
        current = path.read_bytes()
        if name == "project_native.fdg" and manifest["project"] != {name: hashlib.sha256(raw).hexdigest()}:
            raise ValueError("planet installer mismatch")
        if raw != current:
            lf = current.replace(b"\r\n", b"\n")
            if name.endswith(".fdg") or raw not in (lf, lf.replace(b"\n", b"\r\n")):
                raise ValueError("planet factory changed")
    return native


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
                verify.extend(["--native-dir", _planet(archive, root, manifest, excluded)])
                required.add(dest)
                dest += "-planet"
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
