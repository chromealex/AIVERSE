"""CMake AUTO eligibility for a project with data and an optional Fledge installer."""
from pathlib import Path
import argparse
import hashlib
import json
import re
import struct
import sys

from tools.fledge.build_battle import _registrations, installer_modules, rule_fragments
from tools.pkg.asset_packs import strip_comments


# CMake pins the entire native directory for these copies, including
# project_native.fdg. The generic runner supplies both registrations.
BUILTIN_COPIES = {"library_demo", "strategy_demo"}

# Generic registrations available without any files under project/native.
# Keep separate from BUILTIN_COPIES, which ship project_native.fdg as well.
EXTERNAL_SAMPLES = BUILTIN_COPIES | {
    "income", "world_processes", "encounter", "fogtour", "courtyard", "selection_range",
    "action_rpg_rules", "city_builder_rules", "colony_rules", "idle_rules", "moba_rules",
    "survival_rules", "survivors_rules", "tower_defense_rules", "project_mechanics",
    "ai_waypoints", "ai_director_lab", "ai_gather_lab",
}


# Only these data entries are handlers in wizard_binding.fdg. They never
# make arbitrary JSON files in scripts/ into simulation inputs.
WIZARD_DATA = ("scripts/wizard/meta_config.json", "scripts/wizard/tutorial_steps.json")
WIZARD_LUA = {"scripts/wizard/meta_bonus.lua", "scripts/wizard/tutorial.lua"}


# These registrations are compiled into the standalone game. As in
# direct_rules.fdg, validate the combination after composing rules and map.
DIRECT_RULES = {"lab", "bench", "boss_arena", "extraction", "perk_arena", "scripted"}


def _direct_names(ids):
    chosen = set(ids)
    if (len(chosen) != len(ids) or (len(ids) > 1 and chosen & {"lab", "bench"})
            or {"extraction", "scripted"} <= chosen):
        raise ValueError("conflicting Fledge rules")
    return tuple("fledge:" + name for name in ids)


def _project_object(pairs):
    # json.loads normally keeps only the last occurrence, which would let
    # a duplicate registration key bypass the ordered-list check.
    doc = dict(pairs)
    if len(doc) != len(pairs) and ("wizardData" in doc or "fledgeRules" in doc):
        raise ValueError("ambiguous rule registration")
    return doc


def _twin_object(pairs):
    doc = _project_object(pairs)
    if len(doc) != len(pairs) and ("nativeModules" in doc or "id" in doc):
        raise ValueError("ambiguous native registration")
    return doc


def _twin_dependencies(root, entries, docs, installer):
    # game_data._add appends nativeModules in fragment order. project_modules
    # rejects duplicate IDs, even if only one of them supplies a twin.
    ids = {}
    for doc in docs:
        modules = doc.get("nativeModules", [])
        if not isinstance(modules, list):
            raise ValueError("expected nativeModules array")
        for item in modules:
            name = item.get("id") if isinstance(item, dict) else None
            if (not isinstance(name, str) or not re.fullmatch(r"[A-Za-z0-9_.-]{1,57}", name)
                    or name in (".", "..") or name in ids):
                raise ValueError("invalid or duplicate Fledge twin module")
            ids[name] = None
    if not installer.is_file() and list(ids) != ["income"]:
        raise ValueError("missing project installer")

    # Exactly the two layouts used by interpreted_twins.find. Inspect actual
    # directory entries so case-insensitive lookups cannot add aliases.
    for entry in entries:
        if entry.is_symlink():
            raise ValueError("linked Fledge twin input")
        if entry.is_dir():
            name = entry.name
            children = list(entry.iterdir())
            if len(children) != 1 or children[0].name != name + ".twin.fdg":
                raise ValueError("unexpected nested Fledge twin inputs")
            entry = children[0]
        else:
            name = entry.name.removesuffix(".twin.fdg")
            if name == entry.name:
                raise ValueError("unexpected native file")
        if name not in ids or ids[name] is not None:
            raise ValueError("undeclared or ambiguous Fledge twin")
        if entry.is_symlink() or not entry.is_file() or entry.stat().st_nlink != 1:
            raise ValueError("expected a regular Fledge twin")
        with entry.open("rb") as stream:
            source = stream.read(262145)
        if not source or len(source) > 262144 or b"\0" in source or source == b"static":
            raise ValueError("invalid Fledge script source")
        source.decode("utf-8")
        ids[name] = entry.relative_to(root).as_posix()
    return [path for path in ids.values() if path is not None]


def _view_dependencies(root, declared, files, names, interpreter=False):
    # Match Script.cpp requiredFiles and battle_project._required. The
    # headless runner embeds these texts, it does not run view code.
    pending = sorted(declared)
    seen = set()
    while pending:
        name = pending.pop()
        if name in seen:
            continue
        if name not in files:
            raise ValueError("non-local or missing view dependency")
        seen.add(name)
        names[name] = None
        if interpreter:
            # The interpreter only embeds declared Fledge views. A quoted
            # require in their comments or string literals is not an import.
            continue
        text = (root / name).read_text(encoding="utf-8")
        for match in re.finditer(r"""require[ (]*(["'])""", text):
            end = text.find(match[1], match.end())
            if end < 0:
                raise ValueError("unterminated view dependency")
            path = text[match.end():end]
            if not path.endswith(".lua"):
                path = path.replace(".", "/") + ".lua"
            pending.append(path if path.startswith("scripts/") else "scripts/" + path)
    if not seen or seen != files:
        raise ValueError("unreferenced or missing views")


def inputs(root, *, bound=False, rules_map=None, index=None, view_only=False, lab=False, catalog=False, wizard=None,
           sample=None, external_sample=False, interpreter=False, generated_twins=False):
    if view_only and (bound or root.resolve(strict=True) != root):
        raise ValueError("unexpected view project")
    root = root.resolve(strict=True)
    if index is not None and (not bound or rules_map is not None):
        raise ValueError("invalid project rules index")
    if rules_map is not None and not bound:
        raise ValueError("map without binding")
    scripts = root / "scripts"
    view_files = set()
    if view_only:
        # Script.cpp scriptFiles keeps views separate from simulation hooks.
        view = scripts / "view"
        if (scripts.is_symlink() or view.is_symlink() or not view.is_dir()
                or list(scripts.iterdir()) != [view]):
            raise ValueError("unexpected view project inputs")
        for file in view.rglob("*"):
            name = file.relative_to(root).as_posix()
            if file.is_symlink() or not re.fullmatch(r"[\w./ -]+", name):
                raise ValueError("unsupported view path")
            if file.is_dir():
                continue
            if not file.is_file() or file.suffix not in ((".fdg",) if interpreter else (".fdg", ".lua")):
                raise ValueError("unsupported view source")
            view_files.add(name)
    elif not bound and scripts.exists():
        raise ValueError("project extensions")
    native = root / "native"
    installer = native / "project_native.fdg"
    ai = native / "project_ai.fdg"
    twins = []
    if native.is_symlink():
        raise ValueError("linked native directory")
    # The BW policy registers at link time. Rules can also request its
    # empty versioned module for save compatibility (BwAIModule.cpp).
    bw = sample == "bw_ai"
    planet = sample == "planet_demo"
    if planet:
        sample = "world_processes"
    if external_sample:
        # CMake pins the separate registry and checks it on every build.
        # A local tree could supply additional installers or Lua twins.
        if native.exists() or planet or sample not in EXTERNAL_SAMPLES:
            raise ValueError("unexpected external factory")
    elif sample:
        # CMake verifies the complete factory against its source pins on
        # configure and every build. The data must request that exact owner.
        if (not (native / "CMakeLists.txt").is_file() or ai.exists() or ai.is_symlink()
                or installer.is_symlink() or installer.is_file() != (planet or sample in BUILTIN_COPIES)
                or (installer.exists() and not installer.is_file())):
            raise ValueError("sample factory changed")
        if interpreter and sample == "income":
            # Only the two pinned flat Income layouts supply a live twin.
            # Leave static and typed factories to their existing CMake pins.
            files = {path.name: path for path in native.iterdir()}
            if any(name.lower().endswith(".twin.fdg") or name.lower() == "income" for name in files):
                required = {"CMakeLists.txt", "Income.cpp", "income.twin.fdg"}
                if (set(files) not in (required, required | {"income.twin.lua"})
                        or any(p.is_symlink() or not p.is_file() or p.stat().st_nlink != 1
                               for p in files.values())):
                    raise ValueError("unexpected Income twin inputs")
                twins.append(files["income.twin.fdg"])
    elif native.exists():
        entries = list(native.iterdir())
        if not entries:
            raise ValueError("unsupported native inputs")
        for path in entries:
            if (interpreter or generated_twins) and path not in (installer, ai):
                twins.append(path)
            elif path not in (installer, ai) or path.is_symlink() or not path.is_file():
                raise ValueError("unsupported native inputs")
    if generated_twins:
        if interpreter or sample or external_sample or not twins or not installer.is_file():
            raise ValueError("expected a compiled Fledge project with editable twins")
        # No script VM or C/C++ provider here. Only the generator's own
        # complete layout may keep editable twins beside a compiled tick.
        from tools.agent_bridge import fledge_module, native_module
        _, modules = native_module._layout(root, None, fledge_module)
        if not modules or any(fledge_module.bound_tick(text) is not None for text in modules.values()):
            raise ValueError("expected generated Fledge tick implementations")
    parts = [] if sample else installer_modules(installer)
    if ai.is_file():
        # stage_ai_modules copies the project's sibling decision modules.
        decisions = root / "fledge"
        if decisions.is_symlink() or any(
                path.is_symlink() or not path.is_file() or not re.fullmatch(r"[a-zA-Z0-9_]+[.]fdg", path.name)
                for path in decisions.glob("*.fdg")):
            raise ValueError("unsupported AI module")
    names = {}
    view_sources = set()
    # ActorRunner never calls embedScripts. Keep the exception local to a
    # generic, unbound actor host and retain every file as a build input.
    loose_actor = (bound and catalog and not lab and not native.exists() and not sample
                   and not (wizard and wizard.wizard_digest))
    loose_files = set()
    loose_entries = set()

    def actor_object(pairs):
        nonlocal loose_actor
        doc = _project_object(pairs)
        if len(doc) != len(pairs):
            loose_actor = False
        return doc

    if interpreter and bound and not catalog:
        raise ValueError("migrate legacy script bindings to fledgeRules")
    if bound:
        if not scripts.is_dir() or scripts.is_symlink():
            raise ValueError("missing scripts")
        for source in scripts.rglob("*"):
            name = source.relative_to(root).as_posix()
            if source.is_symlink() or not re.fullmatch(r"[\w./ -]+", name):
                raise ValueError("unsupported script input")
            if interpreter and source.suffix.lower() == ".lua":
                raise ValueError("migrate Lua sources before using the Fledge interpreter")
            if source.is_file() and source.suffix == ".lua":
                names[name] = None
            if loose_actor and not source.is_dir():
                if (not source.is_file() or source.suffix not in (".lua", ".fdg")
                        or source.stat().st_nlink != 1 or name.startswith("scripts/std/")):
                    loose_actor = False
                loose_files.add(name)

    def read(name, *, rules=False, map_entry=False, game_map=False, listed=False, extra_map=False):
        nonlocal loose_actor
        # Output is a CMake list of project-relative dependencies. Never
        # interpolate user-provided CMake syntax or follow external inputs.
        if not isinstance(name, str) or not re.fullmatch(r"[\w./ -]+\.json", name):
            raise ValueError("untracked input")
        path = Path(name)
        if path.is_absolute() or ".." in path.parts or (root / path).resolve() != root / path:
            raise ValueError("non-local input")
        if not (root / path).is_file():
            raise ValueError("missing input")
        text = strip_comments((root / path).read_text(encoding="utf-8-sig"))
        hook = _twin_object if twins or parts else actor_object if loose_actor else _project_object
        def checked(pairs):
            obj = hook(pairs)
            if len(obj) != len(pairs) and any(k in obj for k in ("scripts", "viewScripts", "$scriptSources")):
                raise ValueError("ambiguous script sources")
            return obj
        doc = json.loads(text, object_pairs_hook=checked if interpreter else hook)
        if not isinstance(doc, dict):
            raise ValueError("expected object")
        if loose_actor:
            if (any(key in doc for key in ("nativeModules", "wizardData", "fledgeRules", "$scriptSources", "voxelGame"))
                    or ((listed or extra_map) and not all(isinstance(doc.get(k), list)
                                                          for k in ("spawns", "colliders", "size")))):
                loose_actor = False
            for key in ("scripts", "viewScripts"):
                declared = doc.get(key, [])
                if (not isinstance(declared, list) or (key == "scripts" and declared and not (rules or listed))
                        or any(not isinstance(item, str) or item not in loose_files for item in declared)):
                    loose_actor = False
                else:
                    loose_entries.update(declared)
        if planet and game_map:
            # PlanetDemoModule::setup needs both Surface and authored PHYSIS.
            world = doc.get("world")
            if (not isinstance(world, dict) or not isinstance(world.get("bodies"), list)
                    or not world["bodies"] or not isinstance(doc.get("physis"), dict)):
                raise ValueError("planet map requires world bodies and PHYSIS")
        if not sample and (twins or parts) and "nativeModules" in doc:
            if not rules:
                raise ValueError("only rules can declare Fledge twin modules")
        elif sample and "nativeModules" in doc:
            modules = doc["nativeModules"]
            if (not rules or not isinstance(modules, list) or len(modules) != 1
                    or not isinstance(modules[0], dict) or modules[0].get("id") != sample):
                raise ValueError("unexpected sample registration")
        elif doc.get("nativeModules") and not installer.is_file():
            raise ValueError("missing project installer")
        if "include" in doc and not rules:
            raise ValueError("only rules use composition")
        if interpreter and (doc.get("scripts", []) != [] or not isinstance(doc.get("viewScripts", []), list)):
            raise ValueError("expected Fledge rule registrations and views")
        if doc.get("scripts"):
            entries = doc["scripts"]
            if not bound or not (rules or map_entry) or not isinstance(entries, list) or any(
                    not isinstance(n, str) or not n.startswith("scripts/") or not n.endswith(".lua") or n not in names
                    for n in entries):
                raise ValueError("expected bound local Lua entries")
        if "fledgeRules" in doc:
            ids = doc["fledgeRules"]
            if (not (rules or listed) or (bound and not catalog) or not isinstance(ids, list)
                    or not ids or any(not isinstance(n, str) or n not in DIRECT_RULES for n in ids)):
                raise ValueError("expected built-in Fledge rules")
        if "wizardData" in doc:
            entries = doc["wizardData"]
            if not (bound and catalog and (rules or map_entry) and isinstance(entries, list)):
                raise ValueError("expected a wizardData list in catalog rules or map")
            for entry in entries:
                if entry not in WIZARD_DATA or not (root / entry).is_file():
                    raise ValueError("unknown or missing wizard data")
                names[entry] = None
        if any(doc.get(key) for key in ("extends", "$scriptSources", "plugins")):
            raise ValueError("requires additional project inputs")
        if "generate" in doc:
            request = doc["generate"]
            if not game_map or not isinstance(request, dict):
                raise ValueError("unexpected generation request")
            # MapGen::prepareGenerate and battle_map.prepare_loaded read a
            # template relative to the project. Its JSON is data only.
            if "template" in request and "templateData" not in request:
                read(request["template"])
        if doc.get("viewScripts"):
            views = doc["viewScripts"]
            if not (bound or (view_only and name != "game.json")) or not isinstance(views, list):
                raise ValueError("untracked view scripts")
            for view in views:
                if not isinstance(view, str) or not re.fullmatch(r"scripts/[\w./ -]+[.](lua|fdg)", view):
                    raise ValueError("unsupported view input")
                if interpreter and not view.endswith(".fdg"):
                    raise ValueError("expected a Fledge view")
                if view_only and view not in view_files:
                    raise ValueError("untracked view source")
                if ".." in Path(view).parts or not (root / view).is_file():
                    raise ValueError("missing view input")
                names[view] = None
                if view.startswith("scripts/view/"):
                    view_sources.add(view)
        names[name] = None
        return doc

    manifest = read("game.json")
    loose_actor = loose_actor and manifest.get("module") == "actor"
    maps = manifest.get("maps")
    if manifest.get("module", "game") not in ("game", "voxel", "actor") or not isinstance(maps, list) or not maps:
        raise ValueError("unsupported manifest")
    # ActorRunner installs a content reader. Plain game and voxel instead
    # read loose JSON even when a client ships an additional public pack.
    # Retain every loose-file check below, including all declared maps.
    pack = root / "content.rpak"
    if pack.is_symlink():
        raise ValueError("linked pack")
    if pack.exists():
        actor = manifest.get("module") == "actor"
        # main.cpp loads embedded scripts from the same loose project
        # reader as JSON. A public client pack supplies neither installers
        # nor scripts, and cannot satisfy missing loose dependencies.
        if not pack.is_file():
            raise ValueError("unsupported content pack")
        with pack.open("rb") as stream:
            header = stream.read(64)
        if len(header) != 64:
            raise ValueError("short pack header")
        magic, version, flags = struct.unpack_from("<4sII", header)
        # Pack.h versions 1 and 2, plain or Zstd directory only.
        if magic != b"RPAK" or version not in (1, 2) or flags not in (0, 1):
            raise ValueError("unsupported content pack")
        if not actor:
            # There is no runtime pack reader on this path. Check the
            # Pack.h table bounds without loading any entries or chunks.
            count, offset, stored, raw = struct.unpack_from("<IQQQ", header, 12)
            chunks = struct.unpack_from("<Q", header, 56)[0] if version == 2 else 0
            if (offset < 64 or offset + stored > pack.stat().st_size
                    or not count * 40 <= raw < 0x7fffffff
                    or (chunks and chunks + 4 > raw)
                    or (flags == 0 and stored != raw)
                    or (flags == 1 and (not stored or raw // 131072 > stored // 3))):
                raise ValueError("invalid auxiliary pack directory")
        names[pack.name] = None
    first = manifest.get("rules", "rules.json")
    if not isinstance(first, str) or not first:
        raise ValueError("missing rules name")
    fragments = rule_fragments(Path(first), lambda path: read(path.as_posix(), rules=True))
    docs = [doc for _, doc in fragments]
    base = [name for doc in docs for name in doc.get("scripts") or []]
    direct = [name for doc in docs for name in doc.get("fledgeRules", [])]
    layers = [name for doc in docs for name in doc.get("wizardData", [])]
    sequences = {}
    game_map = manifest.get("module", "game") == "game"
    if twins or parts:
        if not game_map:
            raise ValueError("Fledge twins require a game module")
        for name in _twin_dependencies(root, twins, docs, installer):
            names[name] = None
        if parts:
            registered = {item["id"] for doc in docs for item in doc.get("nativeModules", [])}
            if any(part.stem.removeprefix("nemi_install_").removesuffix("_module") not in registered
                   for part in parts):
                raise ValueError("missing generated Fledge module registration")
    if sample and (not game_map or sum("nativeModules" in doc for doc in docs) not in ((0, 1) if bw else (1,))):
        raise ValueError("missing or ambiguous sample registration")
    # ActorRunner runs game handlers only in matches with a grid. Mirror
    # match_setup.world_space and grid_content for every registered map.
    actor_map = manifest.get("module") == "actor"
    grid_types = next((part["types"] for part in docs if "types" in part), None)
    has_direct = False
    for entry in maps:
        if not isinstance(entry, dict):
            raise ValueError("expected a map entry")
        name = entry.get("file")
        doc = read(name, game_map=game_map, listed=True, map_entry=catalog or rules_map is not None or index is not None)
        # Script.cpp scriptFiles keeps the first occurrence across both lists.
        scripts_in_order = tuple(dict.fromkeys(base + (doc.get("scripts") or [])))
        ids = direct + doc.get("fledgeRules", [])
        if ids:
            has_direct = True
            world = all(isinstance(doc.get(k), list) for k in ("spawns", "colliders"))
            shared = ((game_map or actor_map) and world and isinstance(doc.get("size"), list)
                      and isinstance(grid_types, (dict, list))
                      and not any(isinstance(part.get("voxelGame"), dict) for part in docs))
            if (not (shared or (game_map and not world))
                    or any(part.get("scripts", []) != [] for part in (*docs, doc))):
                raise ValueError("Fledge rules require a game grid without simulation scripts")
            scripts_in_order = _direct_names(ids)
        # Wizard data follows all scripts. Never deduplicate a repeated layer,
        # including one split between an included rules fragment and a map.
        wizard_files = tuple(layers + doc.get("wizardData", []))
        if wizard_files and (not game_map or wizard_files != tuple(n for n in WIZARD_DATA if n in wizard_files)
                             or WIZARD_LUA.intersection(scripts_in_order)):
            raise ValueError("invalid wizard layer order or mixed wizard handlers")
        sequences[name] = scripts_in_order + wizard_files
    if lab or catalog or view_only or sample or has_direct:
        # ActorRunner consumes composed rules as-is. GameCore embeds the
        # sources for voxel projects, but a gridless host skips script setup.
        # Check the whole catalog for both, including maps with grid state.
        host_catalog = catalog and not lab and not native.exists()
        direct_actor = actor_map and has_direct and not native.exists()
        scripted_host = (view_only or host_catalog) and not sample and manifest.get("module") in ("voxel", "actor")
        if not (game_map or direct_actor or scripted_host):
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
                read(name, game_map=game_map, extra_map=True)
    if view_only:
        _view_dependencies(root, view_sources, view_files, names, interpreter)
    if rules_map is not None:
        if rules_map not in sequences or len(set(sequences.values())) != 1:
            raise ValueError("maps need different bindings")
    if index is not None:
        _registrations(index, sequences)
    elif bound and not catalog and not all(sequences.values()):
        raise ValueError("missing script entries")
    if lab or catalog:
        from tools.fledge.headless_lab import check_lab, check_catalog
        # Program.cmake stages project installers independently of the
        # built-in script registrations. The native directory allowlist
        # above still rejects CMake factories and mixed C++ sources.
        if not bound or rules_map is not None or index is not None or (lab and native.exists()):
            raise ValueError("unexpected lab binding")
        if catalog:
            if lab:
                raise ValueError("conflicting registrations")
            if not (loose_actor and isinstance(grid_types, (dict, list)) and any(sequences.values())
                    and loose_entries == loose_files):
                check_catalog(root, names, sequences, view_sources, wizard)
        else:
            check_lab(root, names, sequences)
    for part in parts:
        names[part.relative_to(root).as_posix()] = None
    return list(names)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project", type=Path)
    parser.add_argument("--sample")
    parser.add_argument("--external-sample", action="store_true")
    parser.add_argument("--rules-map")
    parser.add_argument("--index", type=Path)
    parser.add_argument("--index-hash")
    parser.add_argument("--wizard-compiler", type=Path)
    parser.add_argument("--wizard-work", type=Path)
    parser.add_argument("--wizard-digest")
    parser.add_argument("--kit-catalog-digest")
    parser.add_argument("--wizard-float", action="store_true")
    parser.add_argument("--require-income-twin", action="store_true")
    parser.add_argument("--generated-twins", action="store_true")
    for flag in ("bound", "check", "installer", "ai", "view-only", "lab", "catalog", "interpreter"):
        parser.add_argument("--" + flag, action="store_true")
    args = parser.parse_args()
    try:
        project = args.project
        if args.require_income_twin and (not args.interpreter or not args.check or args.installer
                                         or args.ai or args.sample is not None or args.external_sample):
            raise ValueError("unexpected Income twin binding")
        if args.wizard_digest is not None and (not args.check or not args.wizard_compiler or not args.wizard_digest):
            raise ValueError("unexpected wizard digest")
        if args.index_hash and (not args.index or hashlib.sha256(args.index.read_bytes()).hexdigest() != args.index_hash):
            raise ValueError("rule index changed")
        wizard = args if args.wizard_compiler else None
        if args.kit_catalog_digest is not None:
            # Data-only comparison. CMake separately requires successful
            # kit verification against the exact manifest before selection.
            if (not args.catalog or not args.bound or wizard or args.wizard_digest
                    or not re.fullmatch("[0-9a-f]{64}", args.kit_catalog_digest)):
                raise ValueError("invalid kit script binding")
            wizard = argparse.Namespace(check=True, wizard_digest=args.kit_catalog_digest)
        names = inputs(project, bound=args.bound, rules_map=args.rules_map, index=args.index,
                       view_only=args.view_only, lab=args.lab, catalog=args.catalog,
                       wizard=wizard, sample=args.sample, external_sample=args.external_sample,
                       interpreter=args.interpreter, generated_twins=args.generated_twins)
        if args.check:
            # Removing both the registry and its declaration would otherwise
            # pass as a valid data-only project after configuration.
            if args.require_income_twin and len(set(names) & {
                    "native/income.twin.fdg", "native/income/income.twin.fdg"}) != 1:
                raise ValueError("missing verified Income twin")
            builtin = args.sample in BUILTIN_COPIES and not args.external_sample
            if builtin and args.installer:
                raise ValueError("unexpected project override for a built-in installer")
            for name, enabled in (("project_native.fdg", args.installer or builtin), ("project_ai.fdg", args.ai)):
                if (project / "native" / name).is_file() != enabled:
                    raise ValueError("project binding changed")
        if not args.check:
            if args.wizard_digest:
                print("wizard:" + args.wizard_digest + ";", end="")
            print(";".join(names))
    except (OSError, ValueError, RecursionError, RuntimeError):
        if args.check:
            print("Project inputs changed. Reconfigure to select the native runner.", file=sys.stderr)
        sys.exit(1)
