"""Build and install the optional Medical SDK. Python standard library only."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import shutil
import tempfile
import zipfile

ID = "medical-sdk"
ABI = "aiverse-medical-1"
VERSION = "1.5.3"
TARGET = platform.system().lower() + "-" + platform.machine().lower()
FILES = {"medical.module": 256 << 20, "panel.js": 4 << 20, "panel.css": 1 << 20, "NOTICE.md": 65536}


def home():
    override = os.environ.get("NEMI_STUDIO_PLUGIN_HOME")
    if override is not None:
        path = Path(override)
        if not path.is_absolute():
            raise ValueError("Plugin home must be absolute")
        return path
    root, names = (Path(os.environ["LOCALAPPDATA"]), ("Nemi", "AIVERSE")) if os.name == "nt" else (Path.home(), (".nemi", ".aiverse"))
    current, legacy = (root / name / "StudioPlugins" for name in names)
    return legacy if not current.exists() and legacy.exists() else current   # plugins installed before 6.0 stay in use


def digest(data):
    return hashlib.sha256(data).hexdigest()


def check(directory):
    manifest = directory / "plugin.json"
    if directory.is_symlink() or manifest.is_symlink() or manifest.stat().st_size > 16384:
        raise ValueError("Invalid installation")
    info = json.loads(manifest.read_bytes())
    if (info["id"], info["abi"], info["target"]) != (ID, ABI, TARGET) or set(info["files"]) != set(FILES):
        raise ValueError("Incompatible SDK for " + TARGET)
    for name, maximum in FILES.items():
        file = directory / name
        if file.is_symlink() or not file.is_file() or not 0 < file.stat().st_size <= maximum:
            raise ValueError("Invalid " + name)
        if digest(file.read_bytes()) != info["files"][name]:
            raise ValueError("Checksum mismatch for " + name)
    return info


def check_portable(data, member):
    """Catch build-machine paths, including those embedded by C/C++ __FILE__."""
    roots = ["/" + part + "/" for part in ("Users", "Volumes", "home", "private/var/folders", "private/tmp")]
    roots.append(chr(92) + "Users" + chr(92))
    for prefix in roots:
        for encoding in ("utf-8", "utf-16-le", "utf-16-be"):
            if prefix.encode(encoding) in data:
                raise ValueError("Local path in " + member + ". Rebuild with compiler prefix maps.")


def build(module, web, output):
    files = {"medical.module": module, "panel.js": web / "panel.js", "panel.css": web / "panel.css",
             "NOTICE.md": Path(__file__).resolve().parents[1] / "modeling/assets/NOTICE.md"}
    notice = files["NOTICE.md"].read_bytes() + b"\n\n## Box3D\n\n" + (
        Path(__file__).resolve().parents[2] / "third_party/box3d/LICENSE").read_bytes() + b"\n\n## LZ4\n\n" + (Path(__file__).with_name("LZ4-LICENSE")).read_bytes()
    info = dict(id=ID, abi=ABI, target=TARGET, version=VERSION,
                files={key: digest(notice if key == "NOTICE.md" else path.read_bytes()) for key, path in files.items()})
    output.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED) as archive:
        for name, file in files.items():
            if name == "NOTICE.md":
                archive.writestr(ID + "/" + name, notice)
            else:
                archive.write(file, ID + "/" + name)
        archive.writestr(ID + "/plugin.json", json.dumps(info, indent=2))
        archive.write(__file__, "package.py")
        archive.writestr("README.txt", "Nemi Medical SDK " + TARGET +
                         "\nQuit Studio and MCP. Run python3 package.py install here. Restart Studio.\n"
                         "Use python3 package.py status or python3 package.py remove.\n"
                         "Install only from a trusted source. This package contains native code.\n")
        if platform.system() == "Darwin":
            for action in ["install", "remove"]:
                item = zipfile.ZipInfo(action + ".command")
                item.external_attr = 0o100755 << 16
                archive.writestr(item, '#!/bin/sh\ncd "$(dirname "$0")" || exit 1\nexec python3 package.py ' + action + '\n')
    try:
        with zipfile.ZipFile(output) as archive:
            for member in archive.namelist():
                check_portable(archive.read(member), member)
    except ValueError:
        output.unlink()
        raise
    checksum = digest(output.read_bytes())
    item = dict(version=VERSION, archive=output.name, size=output.stat().st_size, sha256=checksum)
    catalog = dict(id=ID, abi=ABI, builds={TARGET: item})
    output.with_suffix(".catalog.json").write_text(json.dumps(catalog, indent=2) + "\n", encoding="utf-8")
    print(output.name, checksum)


def install(source, *, expected_version=None, replace_version=None):
    root = home()
    root.mkdir(parents=True, exist_ok=True)
    target = root / ID
    with tempfile.TemporaryDirectory(dir=root) as temp:
        stage = Path(temp) / ID
        stage.mkdir()
        if source.is_file():
            with zipfile.ZipFile(source) as archive:
                for name, limit in {**FILES, "plugin.json": 16384}.items():
                    item = archive.getinfo(ID + "/" + name)
                    if not 0 < item.file_size <= limit:
                        raise ValueError("Invalid package size")
                    (stage / name).write_bytes(archive.read(item))
        else:
            check(source)
            for name in [*FILES, "plugin.json"]:
                shutil.copyfile(source / name, stage / name)
        info = check(stage)
        if expected_version is not None and info["version"] != expected_version:
            raise ValueError("Catalog and plugin versions differ")
        (stage / "medical.module").chmod(0o755)
        if target.is_symlink():
            raise ValueError("Unexpected link in installation")
        if target.exists():
            if check(target) == info:
                print("Already installed", target)
                return
            if replace_version is None or check(target)["version"] != replace_version:
                raise ValueError("Remove the previous version first")
            check_owned(target)
            backup = root / (ID + ".previous")
            if backup.exists() or backup.is_symlink():
                raise ValueError("Previous installation needs recovery")
            target.rename(backup)
            try:
                stage.rename(target)
            except BaseException:
                backup.rename(target)
                raise
            remove_owned(backup)
        else:
            if replace_version is not None:
                raise ValueError("Installation changed during update")
            stage.rename(target)
    print("Installed", target, "Restart Studio and MCP.")


def remove():
    if (home() / "hospital-sdk").exists():
        raise ValueError("Hospital SDK requires Medical SDK. Remove Hospital SDK first.")
    target = home() / ID
    if not target.exists():
        print("Not installed")
        return
    remove_owned(target)
    print("Removed", target, "Restart Studio and MCP.")


def check_owned(target):
    # Never recursively delete a user-controlled directory or unrelated files.
    if target.is_symlink() or not target.is_dir():
        raise ValueError("Unexpected installation path")
    names = {*FILES, "plugin.json"}
    if any(f.name not in names or f.is_symlink() or not f.is_file() for f in target.iterdir()):
        raise ValueError("Unrecognized files in installation")


def remove_owned(target):
    check_owned(target)
    for name in ["medical.module", "panel.js", "panel.css", "NOTICE.md", "plugin.json"]:
        (target / name).unlink(missing_ok=True)
    target.rmdir()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    pack = commands.add_parser("build")
    for name in ("module", "web", "output"):
        pack.add_argument(name, type=Path)
    commands.add_parser("install").add_argument("source", nargs="?", type=Path, default=Path(__file__).resolve().parent / ID)
    commands.add_parser("remove")
    commands.add_parser("status")
    args = parser.parse_args()
    try:
        if args.command == "build":
            build(args.module, args.web, args.output)
        elif args.command == "install":
            install(args.source)
        elif args.command == "remove":
            remove()
        else:
            path = home() / ID
            print(check(path)["version"] if path.exists() else "Not installed", path)
    except (OSError, KeyError, ValueError, zipfile.BadZipFile) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
