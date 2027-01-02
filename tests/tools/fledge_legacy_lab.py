"""Read the last Lua Lab checkout for compatibility tests only.

A shallow checkout can use NEMI_LEGACY_LAB pointing at the old project.
Normal game builds and direct headless runs need neither Git nor that copy.
"""
from functools import lru_cache
from io import BytesIO
import os
from pathlib import Path
import subprocess
from zipfile import ZipFile

ROOT = Path(__file__).resolve().parents[2]
BASE = "10adc1132bb7fd48940dd259a9b0462e97386a11"
PROJECT = "tests/checksums/games/lua_lab"


@lru_cache(maxsize=1)
def _files():
    if supplied := os.environ.get("NEMI_LEGACY_LAB"):
        root = Path(supplied).resolve(strict=True)
        if not (root / "scripts/fire.lua").is_file() or not (root / "bench/scripts/bench.lua").is_file():
            raise ValueError("NEMI_LEGACY_LAB must contain the original Lab and bench projects")
        return {p.relative_to(root).as_posix(): p.read_bytes() for p in root.rglob("*")
                if p.is_file() and not p.is_symlink() and not p.name.startswith(".")}
    try:
        archive = subprocess.check_output(["git", "archive", "--format=zip", f"{BASE}:{PROJECT}"],
                                          cwd=ROOT, stderr=subprocess.PIPE)
    except (OSError, subprocess.CalledProcessError) as exc:
        raise RuntimeError(f"Historical Lab comparison requires Git object {BASE} or NEMI_LEGACY_LAB") from exc
    with ZipFile(BytesIO(archive)) as files:
        return {item.filename: files.read(item) for item in files.infolist() if not item.is_dir()}


def legacy_bytes(name):
    return _files()[name]


def materialize(target):
    files = _files()
    target.mkdir(parents=True, exist_ok=False)
    for name, contents in files.items():
        path = target / name
        if not path.resolve().is_relative_to(target.resolve()):
            raise ValueError("invalid historical Lab path")
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(contents)
    return target
