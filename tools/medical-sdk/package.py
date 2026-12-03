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
TARGET = platform.system().lower() + "-" + platform.machine().lower()
FILES = {"medical.module": 256 << 20, "panel.js": 4 << 20, "panel.css": 1 << 20, "NOTICE.md": 65536}


def home():
    override = os.environ.get("AIVERSE_STUDIO_PLUGIN_HOME")
    if override is not None:
        path = Path(override)
        if not path.is_absolute():
            raise ValueError("Plugin home must be absolute")
        return path
    base = Path(os.environ["LOCALAPPDATA"]) / "AIVERSE" if os.name == "nt" else Path.home() / ".aiverse"
    return base / "StudioPlugins"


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


def build(module, web, output):
    files = {"medical.module": module, "panel.js": web / "panel.js", "panel.css": web / "panel.css",
             "NOTICE.md": Path(__file__).resolve().parents[1] / "modeling/assets/NOTICE.md"}
    info = dict(id=ID, abi=ABI, target=TARGET, version="1.0.0",
                files={key: digest(path.read_bytes()) for key, path in files.items()})
    output.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED) as archive:
        for name, file in files.items():
            archive.write(file, ID + "/" + name)
        archive.writestr(ID + "/plugin.json", json.dumps(info, indent=2))
        archive.write(__file__, "package.py")
        archive.writestr("README.txt", "AIVERSE Medical SDK " + TARGET +
                         "\nQuit Studio and MCP. Run python3 package.py install here. Restart Studio.\n"
                         "Use python3 package.py status or python3 package.py remove.\n"
                         "Install only from a trusted source. This package contains native code.\n")
        if platform.system() == "Darwin":
            for action in ["install", "remove"]:
                item = zipfile.ZipInfo(action + ".command")
                item.external_attr = 0o100755 << 16
                archive.writestr(item, '#!/bin/sh\ncd "$(dirname "$0")" || exit 1\nexec python3 package.py ' + action + '\n')
    print(output, digest(output.read_bytes()))


def install(source):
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
        (stage / "medical.module").chmod(0o755)
        if target.is_symlink():
            raise ValueError("Unexpected link in installation")
        if target.exists():
            if check(target) == info:
                print("Already installed", target)
                return
            raise ValueError("Remove the previous version first")
        stage.rename(target)
    print("Installed", target, "Restart Studio and MCP.")


def remove():
    target = home() / ID
    if not target.exists():
        print("Not installed")
        return
    # Never recursively delete a user-controlled directory or unrelated files.
    if target.is_symlink() or not target.is_dir():
        raise ValueError("Unexpected installation path")
    names = {*FILES, "plugin.json"}
    if any(f.name not in names or f.is_symlink() or not f.is_file() for f in target.iterdir()):
        raise ValueError("Unrecognized files in installation")
    for name in ["medical.module", "panel.js", "panel.css", "NOTICE.md", "plugin.json"]:
        (target / name).unlink(missing_ok=True)
    target.rmdir()
    print("Removed", target, "Restart Studio and MCP.")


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
