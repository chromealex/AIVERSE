"""CMake AUTO eligibility for a project with data and an optional Fledge installer."""
from pathlib import Path
import argparse
import hashlib
import re
import struct
import sys

from tools.fledge.build_battle import _document, _registrations, rule_fragments


# Script.cpp reads these files as viewScripts only. Keep the exception
# local to the checked-in projects, including during build-time rechecks.
_DEMOS = Path(__file__).resolve().parents[2] / "demos"
_VIEWS = {
    "client-command-controls": "controls.fdg",
    "material-techniques": "distance.fdg",
    "model-triplanar": "gallery.fdg",
    "voce-speech": "speech.fdg",
}


def inputs(root, *, bound=False, rules_map=None, index=None, view_only=False, lab=False, catalog=False):
    view_name = None
    if view_only:
        if (bound or root.parent != _DEMOS or root.name not in _VIEWS
                or root.resolve(strict=True) != root):
            raise ValueError("unapproved view project")
        view_name = "scripts/view/" + _VIEWS[root.name]
    root = root.resolve(strict=True)
    if index is not None and (not bound or rules_map is not None):
        raise ValueError("invalid project rules index")
    if rules_map is not None and not bound:
        raise ValueError("map without binding")
    scripts = root / "scripts"
    if view_only:
        view = scripts / "view"
        file = root / view_name
        if (scripts.is_symlink() or view.is_symlink() or file.is_symlink()
                or not file.is_file() or list(scripts.iterdir()) != [view]
                or list(view.iterdir()) != [file] or (root / "native").exists()):
            raise ValueError("unexpected view demo inputs")
    elif not bound and scripts.exists():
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
    view_sources = set()

    if bound:
        if not scripts.is_dir() or scripts.is_symlink():
            raise ValueError("missing scripts")
        for source in scripts.rglob("*"):
            name = source.relative_to(root).as_posix()
            if source.is_symlink() or not re.fullmatch(r"[\w./ -]+", name):
                raise ValueError("unsupported script input")
            if source.is_file() and source.suffix == ".lua":
                names[name] = None

    def read(name, *, rules=False, map_entry=False):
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
        if doc.get("scripts"):
            entries = doc["scripts"]
            if not bound or not (rules or map_entry) or not isinstance(entries, list) or any(
                    not isinstance(n, str) or not n.startswith("scripts/") or not n.endswith(".lua") or n not in names
                    for n in entries):
                raise ValueError("expected bound local Lua entries")
        if any(doc.get(key) for key in ("extends", "$scriptSources", "plugins", "generate")):
            raise ValueError("requires additional project inputs")
        if doc.get("viewScripts"):
            views = doc["viewScripts"]
            if view_only:
                if name != "rules.json" or views != [view_name]:
                    raise ValueError("unexpected view entry")
            elif not bound or not isinstance(views, list):
                raise ValueError("untracked view scripts")
            for view in views:
                if not isinstance(view, str) or not re.fullmatch(r"scripts/[\w./ -]+[.](lua|fdg)", view):
                    raise ValueError("unsupported view input")
                if ".." in Path(view).parts or not (root / view).is_file():
                    raise ValueError("missing view input")
                names[view] = None
                if view.startswith("scripts/view/"):
                    view_sources.add(view)
        names[name] = None
        return doc

    manifest = read("game.json")
    maps = manifest.get("maps")
    if manifest.get("module", "game") not in ("game", "voxel", "actor") or not isinstance(maps, list) or not maps:
        raise ValueError("unsupported manifest")
    # Only the actor world has a standalone pack reader. This is format
    # selection. The runtime verifies the directory and every payload.
    pack = root / "content.rpak"
    if pack.is_symlink():
        raise ValueError("linked pack")
    if pack.exists():
        if manifest.get("module") != "actor" or not pack.is_file():
            raise ValueError("unsupported content pack")
        with pack.open("rb") as stream:
            header = stream.read(64)
        if len(header) != 64:
            raise ValueError("short pack header")
        magic, version, flags = struct.unpack_from("<4sII", header)
        # Pack.h versions 1 and 2, plain or Zstd directory only.
        if magic != b"RPAK" or version not in (1, 2) or flags not in (0, 1):
            raise ValueError("unsupported actor pack")
        names[pack.name] = None
    first = manifest.get("rules", "rules.json")
    if not isinstance(first, str) or not first:
        raise ValueError("missing rules name")
    fragments = rule_fragments(Path(first), lambda path: read(path.as_posix(), rules=True))
    docs = [doc for _, doc in fragments]
    if view_only and (manifest.get("module") != "game" or view_name not in names):
        raise ValueError("expected the demo view")
    base = [name for doc in docs for name in doc.get("scripts") or []]
    sequences = {}
    for entry in maps:
        if not isinstance(entry, dict):
            raise ValueError("expected a map entry")
        name = entry.get("file")
        doc = read(name, map_entry=rules_map is not None or index is not None)
        # Script.cpp scriptFiles keeps the first occurrence across both lists.
        sequences[name] = tuple(dict.fromkeys(base + (doc.get("scripts") or [])))
    if lab or catalog:
        if manifest.get("module", "game") != "game":
            raise ValueError("unexpected scripted module")
        # game.json need not list every CLI map. Check any extra map before
        # selecting the built-in registration and again at build time.
        maps_dir = root / "maps"
        if maps_dir.is_symlink():
            raise ValueError("linked project maps")
        for path in maps_dir.rglob("*"):
            if path.is_symlink():
                raise ValueError("linked project map input")
            name = path.relative_to(root).as_posix()
            if path.suffix == ".json" and name not in sequences:
                read(name)
    if rules_map is not None:
        if rules_map not in sequences or len(set(sequences.values())) != 1:
            raise ValueError("maps need different bindings")
    if index is not None:
        _registrations(index, sequences)
    elif bound and not all(sequences.values()):
        raise ValueError("missing script entries")
    if lab or catalog:
        from tools.fledge.headless_lab import check_lab, check_catalog
        if not bound or rules_map is not None or index is not None or native.exists():
            raise ValueError("unexpected lab binding")
        if catalog:
            if lab:
                raise ValueError("conflicting registrations")
            check_catalog(root, names, sequences, view_sources)
        else:
            check_lab(root, names, sequences)
    return list(names)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project", type=Path)
    parser.add_argument("--rules-map")
    parser.add_argument("--index", type=Path)
    parser.add_argument("--index-hash")
    for flag in ("bound", "check", "installer", "ai", "view-only", "lab", "catalog"):
        parser.add_argument("--" + flag, action="store_true")
    args = parser.parse_args()
    try:
        project = args.project
        if args.index_hash and (not args.index or hashlib.sha256(args.index.read_bytes()).hexdigest() != args.index_hash):
            raise ValueError("rule index changed")
        names = inputs(project, bound=args.bound, rules_map=args.rules_map, index=args.index,
                       view_only=args.view_only, lab=args.lab, catalog=args.catalog)
        if args.check:
            for name, enabled in (("project_native.fdg", args.installer), ("project_ai.fdg", args.ai)):
                if (project / "native" / name).is_file() != enabled:
                    raise ValueError("project binding changed")
        if not args.check:
            print(";".join(names))
    except (OSError, ValueError, RecursionError, RuntimeError):
        if args.check:
            print("Project inputs changed. Reconfigure to select the native runner.", file=sys.stderr)
        sys.exit(1)
