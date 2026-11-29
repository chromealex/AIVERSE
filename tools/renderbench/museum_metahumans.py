#!/usr/bin/env python3
"""Prepare local MetaHuman exports for the museum (hall 6 VIVID gallery). Never writes into the repository.

  python3 museum_metahumans.py <incoming> <out> [--tooling DIR] [--install-tooling]

<incoming>/<name>/ holds one exported character: <id>.glb or model.gltf (metahuman-to-glb companion exports
are Draco-compressed), optional mh_materials.json, LICENSE*, SOURCE_SHA.txt, preview.png. For every character
this writes <out>/<name>/model.glb (Draco / meshopt decoded with tools/vivid-dna-import/decompress_draco.cjs;
copied unchanged when not compressed; redone only when the source is newer) plus the side files, and
<out>/index.json {"packages": [{"name", "model", "materials", "source", "sha256"}]}, which
museum_showcase.py reads through AIVERSE_MUSEUM_METAHUMANS=<out>.

Decoding needs node and, in --tooling (default <out>/tooling), @gltf-transform/core@4.2.1,
@gltf-transform/extensions@4.2.1 and draco3dgltf@1.5.7; --install-tooling runs npm for exactly those pins.
A character that cannot be prepared is reported and skipped (the museum then uses VIVID's procedural
fallback for its slot); the exit code is 0 unless nothing could be checked at all.
"""
import argparse
import hashlib
import json
import os
import shutil
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECODER = HERE.parents[1] / "tools" / "vivid-dna-import" / "decompress_draco.cjs"
PINS = ["@gltf-transform/core@4.2.1", "@gltf-transform/extensions@4.2.1", "draco3dgltf@1.5.7"]
COMPRESSED = ("KHR_draco_mesh_compression", "EXT_meshopt_compression")


def gltf_json(path):
    """The JSON chunk of a .glb or a .gltf file."""
    data = path.read_bytes() if path.suffix == ".gltf" else None
    if data is not None:
        return json.loads(data)
    with open(path, "rb") as f:
        magic, _version, _length = struct.unpack("<III", f.read(12))
        if magic != 0x46546C67:
            raise ValueError(f"{path}: not a GLB")
        size, kind = struct.unpack("<II", f.read(8))
        if kind != 0x4E4F534A:
            raise ValueError(f"{path}: first GLB chunk is not JSON")
        return json.loads(f.read(size))


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def tooling_ready(tooling):
    return all((tooling / "node_modules" / p.rsplit("@", 1)[0]).is_dir() for p in PINS)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("incoming"); ap.add_argument("out")
    ap.add_argument("--tooling"); ap.add_argument("--install-tooling", action="store_true")
    a = ap.parse_args()
    incoming, out = Path(a.incoming).resolve(), Path(a.out).resolve()
    repo = HERE.parents[1].resolve()
    if out == repo or repo in out.parents:
        sys.exit(f"refusing to write MetaHuman packages inside the repository: {out}")
    if not incoming.is_dir():
        print(f"metahumans: no {incoming} (nothing to prepare)")
        out.mkdir(parents=True, exist_ok=True)
        (out / "index.json").write_text(json.dumps({"packages": []}, indent=1))
        return 0
    tooling = Path(a.tooling).resolve() if a.tooling else out / "tooling"
    out.mkdir(parents=True, exist_ok=True)
    packages, problems = [], []
    for folder in sorted(p for p in incoming.iterdir() if p.is_dir()):
        sources = sorted(folder.glob("*.glb")) + sorted(folder.glob("*.gltf"))
        if not sources:
            continue
        src, name = sources[0], folder.name.lower()
        dst_dir = out / name
        dst_dir.mkdir(exist_ok=True)
        dst = dst_dir / ("model.glb" if src.suffix == ".glb" else "model.gltf")
        try:
            used = set(gltf_json(src).get("extensionsUsed", []))
            if not dst.exists() or dst.stat().st_mtime < src.stat().st_mtime:
                if dst.exists():
                    dst.unlink()
                if used & set(COMPRESSED):
                    if src.suffix != ".glb":
                        raise RuntimeError("compressed .gltf: export as .glb")
                    if not shutil.which("node"):
                        raise RuntimeError("node is not installed (needed to decode Draco: brew install node)")
                    if not tooling_ready(tooling):
                        if not a.install_tooling:
                            raise RuntimeError(f"decoder packages missing in {tooling}: run with --install-tooling "
                                               f"(npm install --prefix {tooling} {' '.join(PINS)})")
                        tooling.mkdir(parents=True, exist_ok=True)
                        (tooling / "package.json").exists() or (tooling / "package.json").write_text('{"private": true}\n')
                        subprocess.run(["npm", "install", "--prefix", str(tooling), *PINS], check=True)
                    r = subprocess.run(["node", str(DECODER), str(tooling), str(src), str(dst)], capture_output=True, text=True)
                    if r.returncode != 0:
                        raise RuntimeError(f"decode failed: {r.stderr.strip() or r.stdout.strip()}")
                    print(f"metahumans: {name}: decoded {sorted(used & set(COMPRESSED))} -> {dst}")
                elif src.suffix == ".glb":
                    shutil.copy2(src, dst)
                else:   # .gltf with side files: copy the whole folder content
                    for f in folder.iterdir():
                        if f.is_file():
                            shutil.copy2(f, dst_dir / (dst.name if f == src else f.name))
            left = set(gltf_json(dst).get("extensionsUsed", [])) & set(COMPRESSED)
            if left:
                raise RuntimeError(f"still compressed after decoding: {sorted(left)}")
            for side in ["mh_materials.json", "SOURCE_SHA.txt", "preview.png"] + [f.name for f in folder.glob("LICENSE*")]:
                if (folder / side).is_file():
                    shutil.copy2(folder / side, dst_dir / side)
            for f in incoming.glob("LICENSE*"):
                shutil.copy2(f, out / f.name)
            doc = gltf_json(dst)
            ys = [doc["accessors"][p["attributes"]["POSITION"]].get("max", [0, 0, 0])[1]
                  for m in doc.get("meshes", []) for p in m.get("primitives", []) if "POSITION" in p.get("attributes", {})]
            height = max(ys) if ys else 0.0
            entry = {"name": name, "model": str(dst), "source": str(src), "sha256": sha256(src),
                     "height": round(height * (0.01 if height > 20 else 1.0), 3)}
            if (dst_dir / "mh_materials.json").is_file():
                entry["materials"] = str(dst_dir / "mh_materials.json")
            packages.append(entry)
            print(f"metahumans: {name}: ready ({dst.stat().st_size / 1048576:.1f} MB)")
        except Exception as e:   # one bad character never blocks the others
            problems.append(f"{name}: {e}")
            print(f"metahumans: {name}: SKIPPED - {e}")
    (out / "index.json").write_text(json.dumps({"packages": packages}, indent=1))
    print(f"metahumans: {len(packages)} ready, {len(problems)} skipped -> {out / 'index.json'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
