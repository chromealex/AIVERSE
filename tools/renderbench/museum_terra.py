#!/usr/bin/env python3
"""Put the TerraWeave export (scene/terra: the atrium tree and grass) into the museum's scene.json and set the
walk-mode references (time-of-day presets, walk-bar font) and copies the engine logo of the loading screen
(engine/assets/branding/splash_*.png -> <scene>/engine/branding: a packaged demo has no build tree to read it from).

    museum_terra.py <scene-folder> <source-root> [--time-of-day PATH] [--font PATH]

Used by demos/museum/run.command (macOS) and .github/workflows/museum-windows.yml (packaged build).
Without --time-of-day the scene keeps an existing walk.timeOfDay or refers to ../time-of-day.json
(demos/museum/time-of-day.json next to demos/museum/scene). Without --font the engine UI font of
<source-root> is used when it exists. Both paths are content paths, relative to the scene folder unless
absolute. Largest oak-like broadleaf as the tree; all grass patches at their catalog offsets.
"""
import argparse
import glob
import json
import os
import shutil
from pathlib import Path

from museum_macro import bind_planter_details, bind_scene


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("scene")
    ap.add_argument("source")
    ap.add_argument("--time-of-day", default="")
    ap.add_argument("--font", default="")
    ap.add_argument("--tree-species", help="TerraWeave species present in the scene catalog")
    args = ap.parse_args()
    scene = args.scene
    path = os.path.join(scene, "scene.json")
    with open(path, encoding="utf-8") as f:
        s = json.load(f)
    root = os.path.join(scene, "terra")
    models = [m for m in s["models"] if not m.get("id", "").startswith("terra") and m.get("id") != "macro-meadow-blade"]
    if os.path.isdir(root):
        files = sorted(f for f in os.listdir(root) if f.endswith((".gltf", ".glb")))
        cat = {}
        if os.path.exists(os.path.join(root, "catalog.json")):
            with open(os.path.join(root, "catalog.json"), encoding="utf-8") as f:
                cat = json.load(f)
            print("terra catalog keys:", list(cat)[:12])
        grass = [f for f in files if "grass" in f.lower()]
        trees = [f for f in files if f not in grass]
        from terra_tree_materials import TREE_PROFILES
        candidates = {}
        for entry in (cat.get("prototypes") or []) + (cat.get("trees") or []):
            if isinstance(entry, dict):
                name = entry.get("file") or entry.get("model") or entry.get("path")
                if name in trees:
                    candidates[name] = entry
        def kind(name):
            entry = candidates.get(name, {})
            return str(entry.get("species") or entry.get("kind", "")).lower()
        by_species = {}
        for name in candidates:
            by_species.setdefault(kind(name), name)
        if args.tree_species:
            if args.tree_species not in TREE_PROFILES or args.tree_species not in by_species:
                ap.error("Tree species missing from the TerraWeave registry or scene catalog")
            pick = by_species[args.tree_species]
        else:
            pick = next((by_species[k] for k in ("oak", "maple", "willow", *TREE_PROFILES)
                         if k in by_species), trees[0] if trees else None)
        print("terra files:", files[:40])
        print("tree:", pick, "grass:", grass)
        if pick:   # the mature oak is ~25 m wide: scale it to fit inside the ramp (radius 8 m)
            models.append({"id": "terra-tree", "path": "terra/" + pick, "translation": [0, 0.3, 0], "scale": 0.58, "bake": False})
            # Walk mode: the same oak grows, ages and dies from the bottom bar (apps/renderbench/WalkTree.h);
            # its trunk and low limbs collide. Seed and species come from the exporter catalog.
            entry = candidates.get(pick, {})
            species = kind(pick)
            s.setdefault("walk", {})["tree"] = {"asset": "terra/" + pick, "preset": species or "oak",
                "seed": str(entry.get("seed", "2718")), "scale": 0.58, "translation": [0, 0.3, 0],
                "matureTicks": 100, "lifespanTicks": 400, "maxAgeTicks": 500, "ageTicks": 100, "keys": 44,
                "ticksPerSecond": 25, "collider": {"minRadiusCm": 4, "maxLowestPointCm": 1200}}
            if species in TREE_PROFILES:
                from museum_oak import export_tree
                export_tree(Path(scene) / species, species)
                asset = f"{species}/{species}.gltf"
                models[-1].update(path=asset, scale=1.0)
                # The native TAR3 tree is baked at age 55, with seed 2718.
                s["walk"]["tree"].update(asset=asset, scale=1.0, seed="2718",
                                         ageTicks=55, authoredAgeTicks=55,
                                         growthFoliageMaterial=f"Terra_{species}_Sprays")
        offsets = {e["file"]: [e.get("xCm", 0) / 100, 0, e.get("zCm", 0) / 100] for e in cat.get("grass", []) if isinstance(e, dict)}
        from museum_meadow import PROTOTYPES, bind_field
        for g in grass:
            if g in PROTOTYPES:
                continue
            models.append({"id": "terra-grass-" + g, "path": "terra/" + g, "translation": offsets.get(g, [0, 0, 0]), "bake": False})
    else:
        print("museum: no TerraWeave export (scene/terra): the atrium opens without the tree and grass")
    s["models"] = models
    assets = Path(args.source) / "demos/museum/macro"
    bind_scene(Path(scene), s, assets)
    if os.path.isdir(root) and grass:
        bind_planter_details(Path(scene), s, assets)
    if "streaming" in s:
        cells = s["streaming"].get("cells", [])
        cells[:] = [c for c in cells if c["id"] != "coast-field"]
    if os.path.isdir(root) and "terra" in s and all(name in grass for name in PROTOTYPES):
        bind_field(Path(scene), s)
    walk = s.setdefault("walk", {})
    # --walk bottom bar: morning/day/evening/night presets (keys 1-4), kept in demos/museum/time-of-day.json.
    if args.time_of_day:
        walk["timeOfDay"] = args.time_of_day
    else:
        walk.setdefault("timeOfDay", "../time-of-day.json")
    font = args.font or os.path.join(args.source, "engine", "assets", "fonts", "ui.ttf")   # Latin + Cyrillic
    if args.font or os.path.exists(font):
        walk["font"] = font
    # renderbench --walk loading screen (apps/renderbench/BenchSplash.h): the engine screen's "engine/branding/*"
    # images resolve under the scene folder when the binary runs away from its build tree.
    logos = sorted(glob.glob(os.path.join(args.source, "engine", "assets", "branding", "splash_*.png")))
    if logos:
        dest = os.path.join(scene, "engine", "branding")
        os.makedirs(dest, exist_ok=True)
        for logo in logos:
            shutil.copy2(logo, os.path.join(dest, os.path.basename(logo)))
    else:
        print("museum: no engine/assets/branding/splash_*.png in the source: the loading screen shows no logo")
    with open(path, "w", encoding="utf-8") as f:
        json.dump(s, f, indent=1)


if __name__ == "__main__":
    main()
