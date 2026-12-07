#!/usr/bin/env python3
"""Copy a real template and append one deliberately malformed map."""
import argparse
import json
from pathlib import Path
import shutil

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("dest", type=Path)
    args = parser.parse_args()
    manifest = json.loads((args.source / "game.json").read_text(encoding="utf-8"))
    maps = manifest.get("maps")
    if not isinstance(maps, list) or not maps or not isinstance(maps[0], dict) or not maps[0].get("file"):
        raise ValueError("fixture requires a valid first map entry")
    broken = "maps/exception-contract-broken.json"
    if (args.source / broken).exists() or any(m.get("file") == broken for m in maps):
        raise ValueError("fixture path already exists")
    shutil.copytree(args.source, args.dest)
    (args.dest / broken).parent.mkdir(parents=True, exist_ok=True)
    (args.dest / broken).write_text("{ broken", encoding="utf-8")
    index = len(maps)
    maps.append({"file": broken, "title": "Invalid JSON acceptance fixture"})
    (args.dest / "game.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(index)

if __name__ == "__main__":
    main()
