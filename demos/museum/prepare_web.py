"""Stage the full museum and pack the range exhibits for on-demand delivery."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile

from prepare_ios import prepare


def stage(scene, destination, assetpipe, chunks):
    scene, destination, chunks = (path.resolve() for path in (scene, destination, chunks))
    if scene == destination or scene in destination.parents or destination in scene.parents:
        raise ValueError("the portable input and staged output must be separate")
    if chunks == destination or destination in chunks.parents:
        raise ValueError("serve the chunks outside the startup content directory")
    prepare(scene, destination, keep_imported_humans=True)
    recipe_path = destination / "scene.json"
    recipe = json.loads(recipe_path.read_bytes())
    files = sorted(path for directory in ("weapons", "metahumans")
                   for path in (destination / directory).rglob("*.glb"))
    if not files:
        return
    with tempfile.TemporaryDirectory(dir=destination.parent) as temp:
        temp = Path(temp)
        inputs = temp / "input"
        inputs.mkdir()
        (inputs / "game.json").write_text(json.dumps({"packaging": {"autoDownload": False}}))
        (inputs / "museum-exhibits.version").write_text("1")
        records = []
        for path in files:
            parts = []
            with path.open("rb") as stream:
                while data := stream.read(8 * 1024 * 1024):
                    key = "parts/" + hashlib.sha256(data).hexdigest()
                    part = inputs / key
                    part.parent.mkdir(exist_ok=True)
                    if not part.exists():
                        part.write_bytes(data)
                    parts.append(key)
            records.append({"path": path.relative_to(destination).as_posix(), "parts": parts})
        command = [str(assetpipe), "--json", "pack", "-o", str(temp / "content.rpak"),
                   "--chunk-size", "16MB", "--base-size", "1MB", "--base", "game.json",
                   "--base", "museum-exhibits.version", "--chunks-dir", str(temp / "chunks"), str(inputs)]
        pack = json.loads(subprocess.check_output(command, text=True))
        target = chunks / pack["contentHash"]
        target.mkdir(parents=True, exist_ok=True)
        for part in (temp / "chunks").iterdir():
            shutil.copyfile(part, target / part.name)
        shutil.copyfile(temp / "content.rpak", destination / "content.rpak")
        recipe["webExhibits"] = records
        recipe_path.write_text(json.dumps(recipe, ensure_ascii=False, indent=2) + "\n")
        for path in files:
            path.unlink()
        print(f"Deferred {len(files)} exhibits in {len(pack['split']['chunks'])} verified chunks")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scene", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--assetpipe", required=True, type=Path)
    parser.add_argument("--chunks", required=True, type=Path)
    args = parser.parse_args()
    stage(args.scene, args.destination, args.assetpipe, args.chunks)
