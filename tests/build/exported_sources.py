"""Paths of the engine that go with the sources of a game: read from game_sources.fdg of nemibuild itself, so tests follow it."""
import re
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def exported_paths():
    text = (ROOT / "tools/nemibuild/fledge/game_sources.fdg").read_text(encoding="utf-8")
    paths = []
    for name in ("_always", "_if_there"):
        found = re.search(r"^let %s = \[(.*?)\]" % name, text, re.S | re.M)
        assert found, f"game_sources.fdg: no list {name}"
        paths += [p for p in re.findall(r'"([^"]+)"', found.group(1)) if name == "_always" or (ROOT / p).exists()]
    for need in ("engine", "CMakeLists.txt", "tools/ecs/check_ecs.py"):
        assert need in paths, f"game_sources.fdg: {need} is not copied: {paths}"
    return paths


def copy_to(folder):
    for path in exported_paths():
        to = Path(folder) / path
        to.parent.mkdir(parents=True, exist_ok=True)
        (shutil.copytree if (ROOT / path).is_dir() else shutil.copy2)(ROOT / path, to)
