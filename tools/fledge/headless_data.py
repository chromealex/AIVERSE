"""CMake AUTO eligibility for a project with no compiled game extensions."""
from pathlib import Path
import re
import sys

from tools.fledge.build_battle import _document


def inputs(root):
    root = root.resolve(strict=True)
    if any((root / marker).exists() for marker in ("native", "scripts", "content.rpak")):
        raise ValueError("project extensions")
    names = {}

    def read(name):
        # Output is a CMake list of project-relative dependencies. Never
        # interpolate user-provided CMake syntax or follow external inputs.
        if not isinstance(name, str) or not re.fullmatch(r"[\w./ -]+\.json", name):
            raise ValueError("untracked input")
        path = Path(name)
        if path.is_absolute() or ".." in path.parts or (root / path).resolve() != root / path:
            raise ValueError("non-local input")
        if not (root / path).is_file():
            raise ValueError("missing input")
        doc = _document(root / path)
        if not isinstance(doc, dict):
            raise ValueError("expected object")
        if any(doc.get(key) for key in ("nativeModules", "scripts", "viewScripts", "include", "extends",
                                       "$scriptSources", "plugins", "generate")):
            raise ValueError("requires additional project inputs")
        names[name] = None
        return doc

    manifest = read("game.json")
    maps = manifest.get("maps")
    if manifest.get("module", "game") not in ("game", "voxel", "actor") or not isinstance(maps, list) or not maps:
        raise ValueError("unsupported manifest")
    read(manifest.get("rules", "rules.json"))
    for entry in maps:
        if not isinstance(entry, dict):
            raise ValueError("expected a map entry")
        read(entry.get("file"))
    return list(names)


if __name__ == "__main__":
    try:
        names = inputs(Path(sys.argv[1]))
        if "--check" not in sys.argv:
            print(";".join(names))
    except (OSError, ValueError, RecursionError, RuntimeError):
        if "--check" in sys.argv:
            print("Project inputs changed. Reconfigure to select the native runner.", file=sys.stderr)
        sys.exit(1)
