"""Export Wizard simulation data for standalone Fledge without changing the client project."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from tools.fledge.build_battle import ENGINE, rule_fragments
from tools.pkg.asset_packs import strip_comments
from tools.fledge.headless_data import inputs

WIZARD = Path("scripts/wizard")
LEGACY = {"meta_bonus.lua", "tutorial.lua", "meta_config.lua", "tutorial_steps.lua"}


def inventory_project(project, destination):
    if project.is_symlink():
        raise ValueError("expected an unlinked project")
    root = project.resolve(strict=True)
    target = destination.resolve()
    if destination.is_symlink() or target.exists() or target.is_relative_to(root):
        raise ValueError("use a new directory outside the source project")
    if not root.is_dir() or not target.parent.is_dir():
        raise ValueError("expected a project and an existing destination parent")
    files = []
    for path in root.rglob("*"):
        rel = path.relative_to(root)
        if ".git" in rel.parts:
            continue
        if path.is_symlink() or not (path.is_dir() or path.is_file()):
            raise ValueError("project contains a link or special file")
        if path.is_file():
            files.append(rel)
    inventory = set(files)

    def unique(pairs):
        result = dict(pairs)
        if len(result) != len(pairs):
            raise ValueError("ambiguous project document")
        return result

    def document(path):
        if path not in inventory or path.suffix != ".json" or path.is_absolute() or ":" in str(path) or "\\" in str(path):
            raise ValueError("missing or non-local project document")
        text = (root / path).read_text(encoding="utf-8-sig")
        doc = json.loads(strip_comments(text), object_pairs_hook=unique)
        if not isinstance(doc, dict):
            raise ValueError("expected an object")
        return doc

    manifest = document(Path("game.json"))
    if manifest.get("module", "game") != "game":
        raise ValueError("expected a game project")
    rules = [path.as_posix() for path, _ in rule_fragments(Path(manifest.get("rules", "rules.json")), document)]
    maps = []
    for entry in manifest.get("maps", []):
        path = Path(entry["file"])
        document(path)
        maps.append(path.as_posix())
    if not maps or set(maps).intersection(rules):
        raise ValueError("expected separate maps and rules")
    return root, target, inventory, rules, maps


def export(project, destination):
    root, target, inventory, rules, maps = inventory_project(project, destination)
    files = sorted(inventory)
    sources = {}
    for rel in files:
        if rel == WIZARD / "hints.json":
            continue  # Consumed by the view, independent of simulation layers.
        if WIZARD in rel.parents:
            if rel.parent != WIZARD or rel.name not in LEGACY:
                raise ValueError("unexpected Wizard file")
            sources[rel.as_posix()] = (root / rel).read_bytes().decode("utf-8")
    if "scripts/wizard/meta_bonus.lua" not in sources and "scripts/wizard/tutorial.lua" not in sources:
        raise ValueError("missing Wizard handlers")
    documents = {name: (root / name).read_bytes().decode("utf-8-sig") for name in rules + maps}
    compiler = os.environ.get("FLEDGE", "fledge")
    with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
        work = Path(tmp)
        packet = work / "input.json"
        packet.write_text(json.dumps(dict(documents=documents, rules=rules, maps=maps, sources=sources),
                                     ensure_ascii=False), encoding="utf-8")
        run = subprocess.run([compiler, "run", "--interpret", "tools/wizard_export.fdg", packet],
                             cwd=ENGINE, capture_output=True, timeout=120)
        if run.returncode:
            raise ValueError("cannot convert Wizard handlers, data or registration order")
        updates = json.loads(run.stdout)
        # The editor copies both handlers even when one feature is off.
        # An unused customized handler or config must not disappear silently.
        for name, config in (("meta_bonus.lua", "meta_config"), ("tutorial.lua", "tutorial_steps")):
            if (WIZARD / (config + ".json")).as_posix() in updates:
                continue
            if WIZARD / (config + ".lua") in inventory:
                raise ValueError("unregistered Wizard config")
            handler = WIZARD / name
            if handler in inventory:
                original = ENGINE.parents[1] / "tools/wizard/kit" / handler
                if (root / handler).read_text(encoding="utf-8") != original.read_text(encoding="utf-8"):
                    raise ValueError("custom unused Wizard handler")
        output = work / "project"
        for rel in files:
            if rel.as_posix() in sources or rel.as_posix() in updates:
                continue
            (output / rel).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(root / rel, output / rel)
        for name, text in updates.items():
            if name not in documents and name not in ("scripts/wizard/meta_config.json",
                                                        "scripts/wizard/tutorial_steps.json"):
                raise ValueError("unexpected export path")
            path = output / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(text.encode("utf-8") + b"\n")
        # Use the same verifier as AUTO, including every map and template binding.
        options = argparse.Namespace(check=False, wizard_compiler=compiler, wizard_digest=None,
                                     wizard_work=work, wizard_float=False)
        inputs(output, bound=True, catalog=True, wizard=options)
        output.rename(target)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project", type=Path)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    try:
        export(args.project, args.destination)
    except (OSError, ValueError, KeyError, TypeError, subprocess.TimeoutExpired) as error:
        parser.error(str(error))
