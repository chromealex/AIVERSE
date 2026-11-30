#!/usr/bin/env python3
"""Prepare local MetaHuman exports for the museum (hall 6 VIVID gallery). Never writes into the repository.

  python3 museum_metahumans.py <incoming> <out> [--tooling DIR] [--install-tooling]

<incoming>/<name>/ holds one exported character: <id>.glb or model.gltf (metahuman-to-glb companion exports
are Draco-compressed), optional mh_materials.json, textures/ (the companion source maps), LICENSE*,
SOURCE_SHA.txt, preview.png. For every character this writes <out>/<name>/model.glb plus the side files, and
<out>/index.json {"packages": [{"name", "model", "materials", "source", "sha256", "baked"}]}, which
museum_showcase.py reads through AIVERSE_MUSEUM_METAHUMANS=<out>.

With mh_materials.json and the source maps the character goes through the SAME package step as Studio's
Ada (tools/vivid-dna-import/package_metahuman.cjs -> bake_materials.cjs: coverage fringe + core, lash
coverage, cloth masks/detail/AO, painted iris, teeth colour/normal/mouth occlusion, skin cavity; grooms bound
to the head) and gets manifest.json + appearance.json beside model.glb. The source maps come from
<incoming>/<name>/textures or, with --fetch-maps, from museum_metahuman_maps.json (pinned commit of
github.com/creategamecharacters/metahuman-to-glb, SHA-256 per file; cached in <out>/maps). Without them the
GLB is only decoded (tools/vivid-dna-import/decompress_draco.cjs) and VIVID's runtime fallbacks apply.

Optional outfit overlay: <incoming>/<name>/outfit/mh_materials_outfit.json + outfit/textures/ (the outfit's own
UE source maps, exported read-only with tools/renderbench/ue_export_outfit.py). Its cloth specs replace the
companion specs of the same material_name, so the package step rebuilds those colour maps from the clean source
masks instead of the exported glTF colour map (whose smeared island padding shows as spikes).

Decoding / baking need node and, in --tooling (default <out>/tooling), @gltf-transform/core@4.2.1,
@gltf-transform/extensions@4.2.1, draco3dgltf@1.5.7 and sharp@0.34.5; --install-tooling runs npm for exactly
those pins.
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
PACKAGER = HERE.parents[1] / "tools" / "vivid-dna-import" / "package_metahuman.cjs"
MAPS_PINS = HERE / "museum_metahuman_maps.json"
PINS = ["@gltf-transform/core@4.2.1", "@gltf-transform/extensions@4.2.1", "draco3dgltf@1.5.7", "sharp@0.34.5"]
BAKED_SIDE = ("manifest.json", "appearance.json", "provenance.json")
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


def install_tooling(tooling):
    tooling.mkdir(parents=True, exist_ok=True)
    (tooling / "package.json").exists() or (tooling / "package.json").write_text('{"private": true}\n')
    subprocess.run(["npm", "install", "--no-audit", "--no-fund", "--prefix", str(tooling), *PINS], check=True)


def fetch_maps(name, cache):
    """The pinned companion source maps of character `name` into cache/<name> (SHA-256 checked, cached).
    Returns the directory holding textures/, or None when the character has no pinned maps."""
    import urllib.request
    pins = json.loads(MAPS_PINS.read_text())
    entry = pins["characters"].get(name)
    if not entry:
        return None
    root = cache / name
    for rel, digest in entry["files"].items():
        dst = root / rel
        if dst.is_file() and sha256(dst) == digest:
            continue
        dst.parent.mkdir(parents=True, exist_ok=True)
        url = pins["url"].format(repository=pins["repository"], commit=pins["commit"], path=entry["path"], file=rel)
        tmp = dst.with_suffix(dst.suffix + ".part")
        with urllib.request.urlopen(url, timeout=120) as r, open(tmp, "wb") as f:
            shutil.copyfileobj(r, f)
        got = sha256(tmp)
        if got != digest:
            tmp.unlink()
            raise RuntimeError(f"source map {rel}: SHA-256 {got} != pinned {digest} ({url})")
        tmp.replace(dst)
    print(f"metahumans: {name}: {len(entry['files'])} source maps ok (metahuman-to-glb {pins['commit'][:10]})")
    return root


def merge_outfit(folder, spec, maps, work):
    """Companion spec + optional outfit overlay (see module doc) -> (spec, maps) for the package step.
    Unchanged inputs when the character has no overlay."""
    overlay = folder / "outfit" / "mh_materials_outfit.json"
    if not overlay.is_file():
        return spec, maps
    base, extra = json.loads(spec.read_text()), json.loads(overlay.read_text())
    names = {m["material_name"] for m in extra["materials"]}
    base["materials"] = [m for m in base["materials"] if m["material_name"] not in names] + extra["materials"]
    merged = work / "maps"
    if merged.exists():
        shutil.rmtree(merged)
    (merged / "textures").mkdir(parents=True)
    for src_dir in (Path(maps) / "textures", folder / "outfit" / "textures"):
        for f in src_dir.glob("*.png"):
            dst = merged / "textures" / f.name
            dst.unlink(missing_ok=True)
            try:
                os.link(f, dst)
            except OSError:
                shutil.copy2(f, dst)
    merged_spec = work / "mh_materials.merged.json"
    merged_spec.write_text(json.dumps(base, indent=1))
    print(f"metahumans: {folder.name}: outfit overlay, {len(names)} material(s) from {overlay}")
    return merged_spec, merged


def newest(folder, src):
    """Newest mtime of the inputs that decide a package (source model and an optional outfit overlay)."""
    overlay = folder / "outfit"
    times = [src.stat().st_mtime] + [f.stat().st_mtime for f in overlay.rglob("*") if f.is_file()] if overlay.is_dir() else [src.stat().st_mtime]
    return max(times)


def bake_package(src, materials, maps, dst_dir, tooling):
    """Studio's package step (package_metahuman.cjs) of src into dst_dir: model.glb + manifest/appearance/
    provenance. Replaces those files atomically; returns the provenance."""
    work = dst_dir.parent / (dst_dir.name + ".bake")
    if work.exists():
        shutil.rmtree(work)
    r = subprocess.run(["node", "--max-old-space-size=4096", str(PACKAGER), str(tooling), str(src), str(materials), str(maps), str(work)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        shutil.rmtree(work, ignore_errors=True)
        raise RuntimeError(f"package step failed: {r.stderr.strip()[-400:] or r.stdout.strip()[-400:]}")
    dst_dir.mkdir(parents=True, exist_ok=True)
    for f in ("model.glb",) + BAKED_SIDE:
        (work / f).replace(dst_dir / f)
    shutil.rmtree(work)
    return json.loads((dst_dir / "provenance.json").read_text())


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("incoming"); ap.add_argument("out")
    ap.add_argument("--tooling"); ap.add_argument("--install-tooling", action="store_true")
    ap.add_argument("--fetch-maps", action="store_true", help="download the pinned companion source maps")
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
            spec = folder / "mh_materials.json"
            maps = folder if (folder / "textures").is_dir() else None
            if maps is None and a.fetch_maps and spec.is_file():
                maps = fetch_maps(name, out / "maps")
            baked = (dst_dir / "manifest.json").is_file() and dst.exists() and dst.stat().st_mtime >= newest(folder, src)
            if maps is not None and spec.is_file() and src.suffix == ".glb" and not baked:
                if not shutil.which("node"):
                    raise RuntimeError("node is not installed (needed for the package step: brew install node)")
                if not tooling_ready(tooling):
                    if not a.install_tooling:
                        raise RuntimeError(f"packages missing in {tooling}: run with --install-tooling")
                    install_tooling(tooling)
                bake_spec, bake_maps = merge_outfit(folder, spec, maps, out / "maps" / (name + ".merged"))
                prov = bake_package(src, bake_spec, bake_maps, dst_dir, tooling)
                print(f"metahumans: {name}: baked {len(prov['bakedMaterials'])} material steps, "
                      f"{len(prov['groomBindings'])} groom bindings (Studio package step) -> {dst}")
                baked = True
            if not baked:
                for f in BAKED_SIDE:   # a raw package must not carry a stale manifest
                    (dst_dir / f).unlink(missing_ok=True)
            if not baked and (not dst.exists() or dst.stat().st_mtime < src.stat().st_mtime):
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
                        install_tooling(tooling)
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
                     "height": round(height * (0.01 if height > 20 else 1.0), 3), "baked": baked}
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
