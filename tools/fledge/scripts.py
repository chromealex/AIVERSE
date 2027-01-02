#!/usr/bin/env python3
"""Compiles the view scripts of games that are written in Fledge into one C file that a game links.

    python3 tools/fledge/scripts.py                          the demos, examples and tests of this repository
    python3 tools/fledge/scripts.py --check                  fail if the files there are not what the scripts give
    python3 tools/fledge/scripts.py --project DIR --out OUT  the scripts of one game

The build takes the folder from NEMI_SCRIPTS_DIR (CMake); the default is that of this repository. A game finds its script by a
hash of the text, so a script that changed after the build is reported and does not run in an old form.
docs/fledge/clients.md has the interface of a script. This needs `fledge` on PATH, or FLEDGE=<path>.
"""
import argparse
import os
import re
import shutil
import sys
import tempfile
from pathlib import Path

import generate

ROOT = generate.ROOT
API = ROOT / "engine/fledge/scripts"
NAME = "nemi_scripts"
KIT = ROOT / "tools/wizard/kit/scripts/view"   # the game wizard copies these into the games it makes
LISTED = re.compile(r'"viewScripts"\s*:\s*\[([^\]]*)\]')


def text_hash(text):
    """FNV-1a, 64 bits, without carriage returns: that of engine/view/game/GameViewScriptFledge.inl."""
    value = 0xCBF29CE484222325
    for byte in text.replace(b"\r", b""):
        value = (value ^ byte) * 0x100000001B3 & 0xFFFFFFFFFFFFFFFF
    return value


def scripts_of(project):
    """The Fledge files that rules.json and the maps of a game name as view scripts."""
    files = []
    for source in [project / "rules.json", *sorted((project / "maps").glob("*.json"))]:
        if not source.is_file():
            continue
        # not json.loads: these files may have comments
        listed = LISTED.search(source.read_text(encoding="utf-8"))
        for name in re.findall(r'"([^"]+\.fdg)"', listed[1]) if listed else []:
            if project / name not in files:
                files.append(project / name)
    return files


def projects():
    rules = [path for top in ("demos", "examples", "games", "tests") for path in (ROOT / top).rglob("rules.json")]
    return sorted(path.parent for path in rules)


def ready(files):
    """True when the C of this repository has all of these scripts."""
    table = (API / "generated/scripts.inc").read_text(encoding="utf-8")
    return all(file.is_file() and f"0x{text_hash(file.read_bytes()):016x}" in table for file in files)


def assemble(files, folder):
    """A program of all scripts: the modules they use, each script as a module of its own and a function for C for each."""
    for module in API.glob("*.fdg"):
        shutil.copy(module, folder)
    (folder / "fledge.toml").write_text(f'[package]\nname = "{NAME}"\nversion = "1.0.0"\ncapabilities = ""\n', encoding="utf-8")
    uses, starts, table, seen = [], [], [], set()
    for file in files:
        if not file.is_file():
            sys.exit(f"no script {file.name} in the game {file.parents[2].name}")
        text = file.read_bytes().replace(b"\r", b"")
        key = text_hash(text)
        if key in seen:
            continue
        seen.add(key)
        at = len(table)
        module = f"script{at}_{''.join(c if c.isalnum() else '_' for c in file.stem.lower())}"
        (folder / f"{module}.fdg").write_bytes(text)
        uses.append(f"use {module}")
        starts.append(f"@export({NAME}_start{at}) fn start{at}() -> fn(str) -> bool {{\n"
                      f"\tlet state = {module}.start()\n\treturn event => {module}.on_event(state, event)\n}}\n")
        table.append(f"NEMI_SCRIPT(0x{key:016x}, {NAME}_start{at}) // {file.name}")
    # the documents of a match, for every game
    uses.append("use documents")
    starts.append(f"@export({NAME}_documents) fn match_documents() -> fn(str, str) -> bool {{\n"
                  "\tlet state = documents.start()\n\treturn (ask, name) => documents.on_ask(state, ask, name)\n}\n")
    (folder / f"{NAME}.fdg").write_text("\n".join(uses) + "\n\n" + "\n".join(starts), encoding="utf-8")
    return "".join(line + "\n" for line in table)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--project", type=Path, help="folder of a game")
    parser.add_argument("--out", type=Path, help="folder for the C")
    parser.add_argument("--check", action="store_true")
    options = parser.parse_args()
    if bool(options.project) != bool(options.out):
        parser.error("--project and --out go together")
    out = options.out or API / "generated"
    files = [file for project in ([options.project] if options.project else projects()) for file in scripts_of(project)]
    if not options.project:
        files += sorted(KIT.rglob("*.fdg"))
        files += sorted((ROOT / "tools/fledge/views").glob("*.fdg"))
    if options.project and ready(files):
        # a demo of this repository needs no compiler
        shutil.copytree(API / "generated", out, dirs_exist_ok=True)
        print("the scripts of this game are in the repository")
        return
    compiler = shutil.which(os.environ.get("FLEDGE") or "fledge")
    if not compiler:
        sys.exit("no Fledge compiler: put `fledge` on PATH or set FLEDGE (https://github.com/chromealex/fledge)")
    with tempfile.TemporaryDirectory() as source, tempfile.TemporaryDirectory() as folder:
        table = assemble(files, Path(source))
        generate.LIBRARIES[NAME] = Path(source)
        made = generate.make(NAME, compiler, Path(folder), "tools/fledge/scripts.py from the view scripts of games")
    # The compiler emits a space after the opening brace of some loops.
    made[NAME + ".c"] = re.sub(r"(?m)^(for \(.*\) \{) +$", r"\1", made[NAME + ".c"])
    made["scripts.inc"] = f"// Made by tools/fledge/scripts.py. Do not edit.\n{table}"
    old = {name: (out / name).read_text(encoding="utf-8") if (out / name).is_file() else "" for name in made}
    if options.check:
        if old["VERSION"] != made["VERSION"]:
            sys.exit(f"these files were made by {old['VERSION'].strip()}, this is {made['VERSION'].strip()}")
        if stale := [name for name in made if old[name] != made[name]]:
            sys.exit(f"not up to date: {', '.join(stale)}; run tools/fledge/scripts.py")
        print("the scripts are up to date")
        return
    out.mkdir(parents=True, exist_ok=True)
    for name, text in made.items():
        (out / name).write_text(text, encoding="utf-8", newline="\n")
    print(f"wrote {len(table.splitlines())} scripts to {out.name}")


if __name__ == "__main__":
    main()
