"""Copy a stock simulation to standalone headless with direct Fledge registrations."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import tempfile

from tools.fledge.build_battle import _document
from tools.fledge.headless_data import inputs
from tools.fledge.headless_lab import _catalog_pins, _check_sources, _registrations
from tools.fledge.wizard_export import inventory_project

# Only byte-verified stock views may be replaced or explicitly omitted.
PORTS = {"scripts/view/notices.lua": "scripts/view/notices.fdg"}
VIEWS = {
    "scripts/view/notices.lua": "3d9fe2fd3a23b02769442f9613a98016e4b966bdd560ecfd0eab2d265c7c158f",
    "scripts/view/levelup.lua": "75b82ed9bc3281d0541ad75fe00d83c15f0a5caef26e7578551ea1ada4ca4cdb",
}
SINGLES = {"scripts/boss.lua": "boss_arena", "scripts/raid.lua": "extraction",
           "scripts/perks.lua": "perk_arena"}


def registrations(names):
    # _catalog_pins has already checked the complete ordered sequence.
    if names and names[0] == "scripts/abilities.lua":
        return ["lab"]
    if names == ("scripts/bench.lua",):
        return ["bench"]
    result = []
    while names:
        if names[:2] == ("scripts/rules.lua", "scripts/abilities.lua"):
            result.append("scripted")
            names = names[2:]
        elif names[0] in SINGLES:
            result.append(SINGLES[names[0]])
            names = names[1:]
        else:
            raise ValueError("unrecognized registration")
    return result


def _copy(root, files, rules, maps, output, omit_stock_views):
    # The lab ships a second independent game below bench. Never fold a
    # subproject's sources into the parent registration or leave a Lua copy.
    nested = {path.parent for path in files if path.name == "game.json" and len(path.parts) > 1}
    for path in sorted(nested):
        if any(parent in nested for parent in path.parents):
            continue
        if any(path in Path(name).parents for name in rules + maps):
            raise ValueError("cross-project document")
        (output / path).parent.mkdir(parents=True, exist_ok=True)
        sub, _, inventory, parts, levels = inventory_project(root / path, output / path)
        _copy(sub, inventory, parts, levels, output / path, omit_stock_views)
        files = {item for item in files if path not in item.parents}

    documents = {name: _document(root / name) for name in rules + maps}
    converted = set()
    replacements = {}
    occupied = {path.as_posix().casefold() for path in files}
    changed = set()
    for name, doc in documents.items():
        if any(key in doc for key in ("fledgeRules", "wizardData", "$scriptSources")):
            raise ValueError("mixed or previously registered rules")
        for key in ("scripts", "viewScripts"):
            entries = doc.get(key, [])
            if not isinstance(entries, list) or not all(isinstance(item, str) for item in entries):
                raise ValueError("invalid script list")
        views = []
        for view in doc.get("viewScripts", []):
            if not view.endswith(".lua"):
                views.append(view)
                continue
            if view not in VIEWS or Path(view) not in files:
                raise ValueError("unknown or missing presentation script")
            source = (root / view).read_bytes().replace(b"\r\n", b"\n")
            if hashlib.sha256(source).hexdigest() != VIEWS[view]:
                raise ValueError("modified view")
            if not omit_stock_views:
                if view not in PORTS:
                    raise ValueError("stock Lua presentation requires --omit-stock-views for a headless copy")
                target = PORTS[view]
                if target.casefold() in occupied:
                    raise ValueError("view replacement already exists")
                replacements[target] = Path(__file__).with_name("views") / Path(target).name
                views.append(target)
            converted.add(view)
            changed.add(name)
        if name in changed:
            doc["viewScripts"] = views

    source = _registrations()
    base = tuple(dict.fromkeys(s for name in rules for s in documents[name].get("scripts", [])))
    common = registrations(base) if base else []
    pins = {}
    for name in dict.fromkeys(maps):
        doc = documents[name]
        sequence = tuple(dict.fromkeys((*base, *doc.get("scripts", []))))
        if not sequence:
            continue
        pins.update(_catalog_pins(source, sequence))
        selected = registrations(sequence)
        if selected[:len(common)] != common:
            raise ValueError("registration split across rules and map")
        if len(selected) > len(common):
            doc["fledgeRules"] = selected[len(common):]
            changed.add(name)
    if not pins:
        raise ValueError("missing stock simulation")
    lua = {path.as_posix() for path in files if path.suffix.lower() == ".lua"}
    if lua != set(pins) | converted:
        raise ValueError("unregistered or missing Lua source")
    _check_sources(root, lua - converted, pins)
    if common:
        documents[rules[0]]["fledgeRules"] = common
        changed.add(rules[0])
    for name, doc in documents.items():
        if doc.pop("scripts", None) is not None:
            changed.add(name)
    for path in sorted(files):
        if path.as_posix() in lua:
            continue
        target = output / path
        target.parent.mkdir(parents=True, exist_ok=True)
        if path.as_posix() in changed:
            text = json.dumps(documents[path.as_posix()], ensure_ascii=False, indent=2, allow_nan=False)
            target.write_bytes(text.encode("utf-8") + b"\n")
        else:
            shutil.copyfile(root / path, target)
    for name, source in replacements.items():
        target = output / name
        target.parent.mkdir(parents=True, exist_ok=True)
        with target.open("xb") as stream:
            stream.write(source.read_bytes().replace(b"\r\n", b"\n"))
    inputs(output, view_only=(output / "scripts").exists())


def migrate(project, destination, *, omit_stock_views=False):
    root, target, files, rules, maps = inventory_project(project, destination)
    with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
        output = Path(tmp) / "project"
        output.mkdir()
        _copy(root, files, rules, maps, output, omit_stock_views)
        if target.exists() or target.is_symlink():
            raise ValueError("destination already exists")
        output.rename(target)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--omit-stock-views", action="store_true",
                        help="exclude the pinned Lua notices and level-up views in this headless copy")
    args = parser.parse_args()
    try:
        migrate(args.project, args.destination, omit_stock_views=args.omit_stock_views)
    except ValueError as error:
        parser.error(str(error))
    except (OSError, KeyError, TypeError):
        parser.error("check project documents and the output directory")
