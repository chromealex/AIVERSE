#!/usr/bin/env python3
"""Add a human-only grid fixture to a disposable copy of skirmish.

Do not rewrite source rules, remove scripts, change gameplay data, or edit the
installed template. If the template no longer satisfies the fixture contract,
fail rather than silently testing a different game.
"""
import argparse
import copy
import json
from pathlib import Path
import shutil

def read(path):
    return json.loads(path.read_text(encoding="utf-8"))

def write(path, data):
    path.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")

def make_fixture(source, dest):
    if dest.exists():
        raise ValueError("fixture destination already exists")
    source = source.resolve()
    manifest = read(source / "game.json")
    maps = manifest.get("maps")
    if not isinstance(maps, list) or not maps or not isinstance(maps[0], dict):
        raise ValueError("expected an explicit map list in skirmish")
    original = maps[0]
    relative = Path(original["file"])
    if relative.is_absolute() or ".." in relative.parts:
        raise ValueError("invalid map path")
    map_data = read(source / relative)
    players = map_data.get("players")
    if not isinstance(players, list) or not players or any(not isinstance(p, dict) for p in players):
        raise ValueError("fixture requires explicit seats")
    if any(p.get("waves") for p in players):
        raise ValueError("fixture requires normal seats, not wave players")
    if any(key in map_data and map_data[key] is not None for key in ("colliders", "spawns", "generate")):
        raise ValueError("fixture must be a non-generated grid map")
    for body in map_data.get("world", {}).get("bodies", []):
        if body.get("generate") is not None:
            raise ValueError("fixture must not generate a map body")
    # Keep all units, factions, teams, resources, starts and gameplay settings.
    for player in players:
        player["controller"] = "human"
    fixture = relative.with_name(relative.stem + "-gamecore-human-only" + relative.suffix)
    if (source / fixture).exists():
        raise ValueError("fixture path already used")
    shutil.copytree(source, dest)
    write(dest / fixture, map_data)
    row = copy.deepcopy(original)
    row["file"] = fixture.as_posix()
    row["id"] = "gamecore-human-only"
    row["name"] = "GameCore human-only acceptance"
    maps.append(row)
    write(dest / "game.json", manifest)
    return len(maps) - 1

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("dest", type=Path)
    args = parser.parse_args()
    print(make_fixture(args.source, args.dest))
