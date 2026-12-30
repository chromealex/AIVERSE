"""CMake AUTO eligibility for a project with data and an optional Fledge installer."""
from pathlib import Path
import re
import sys

from tools.fledge.build_battle import _document


def inputs(root):
    root = root.resolve(strict=True)
    if any((root / marker).exists() for marker in ("scripts", "content.rpak")):
        raise ValueError("project extensions")
    native = root / "native"
    installer = native / "project_native.fdg"
    ai = native / "project_ai.fdg"
    if native.is_symlink():
        raise ValueError("linked native directory")
    if native.exists():
        entries = list(native.iterdir())
        if not entries or any(path not in (installer, ai) or path.is_symlink() or not path.is_file()
                              for path in entries):
            raise ValueError("unsupported native inputs")
    if ai.is_file():
        # stage_ai_modules copies the project's sibling decision modules.
        decisions = root / "fledge"
        if decisions.is_symlink() or any(
                path.is_symlink() or not path.is_file() or not re.fullmatch(r"[a-zA-Z0-9_]+[.]fdg", path.name)
                for path in decisions.glob("*.fdg")):
            raise ValueError("unsupported AI module")
    names = {}

    def read(name, *, rules=False):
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
        if doc.get("nativeModules") and not installer.is_file():
            raise ValueError("missing project installer")
        if "include" in doc and not rules:
            raise ValueError("only rules use composition")
        if any(doc.get(key) for key in ("scripts", "viewScripts", "extends",
                                       "$scriptSources", "plugins", "generate")):
            raise ValueError("requires additional project inputs")
        names[name] = None
        return doc

    manifest = read("game.json")
    maps = manifest.get("maps")
    if manifest.get("module", "game") not in ("game", "voxel", "actor") or not isinstance(maps, list) or not maps:
        raise ValueError("unsupported manifest")
    # Match game_data._joined relative to each including document.
    # Only collect dependencies here. The runtime owns merge and extends.
    seen = set()

    def visit(name):
        doc = read(name, rules=True)
        path = Path(name)
        if path in seen:
            raise ValueError("repeated rules fragment")
        seen.add(path)
        includes = doc.get("include", [])
        if isinstance(includes, str):
            includes = [includes]
        if not isinstance(includes, list):
            raise ValueError("expected include list")
        for item in includes:
            if not isinstance(item, str) or not item or Path(item).is_absolute():
                raise ValueError("expected relative include")
            visit(str(path.parent / item))

    visit(manifest.get("rules", "rules.json"))
    for entry in maps:
        if not isinstance(entry, dict):
            raise ValueError("expected a map entry")
        read(entry.get("file"))
    return list(names)


if __name__ == "__main__":
    try:
        project = Path(sys.argv[1])
        names = inputs(project)
        if "--check" in sys.argv:
            for name, flag in (("project_native.fdg", "--installer"), ("project_ai.fdg", "--ai")):
                if (project / "native" / name).is_file() != (flag in sys.argv):
                    raise ValueError("project binding changed")
        if "--check" not in sys.argv:
            print(";".join(names))
    except (OSError, ValueError, RecursionError, RuntimeError):
        if "--check" in sys.argv:
            print("Project inputs changed. Reconfigure to select the native runner.", file=sys.stderr)
        sys.exit(1)
