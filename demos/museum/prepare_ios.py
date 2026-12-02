"""Stage the mobile scene using its authored VIVID alternatives and TerraWeave budgets."""
import json
import math
import shutil
import sys
from pathlib import Path


def prepare(source, destination):
    scene = json.loads((source / "scene.json").read_text())
    for cell in scene.get("streaming", {}).get("cells", []):
        cell["prefetchDistance"] = min(2, cell.get("prefetchDistance", 2))
        cell["unloadDistance"] = min(8, cell.get("unloadDistance", 8))
    if "vivid" in scene:
        vivid = scene["vivid"]
        vivid["humans"] = [h.get("fallback", h) if h.get("kind") == "imported" else h for h in vivid["humans"]]
        vivid["groomQuality"] = "low"
    # Keep the original probe coverage at lower sampling density. The baked grid still lights the rooms.
    if "dynamicGI" in scene:
        gi = scene["dynamicGI"]
        spacing = gi.get("spacing", 2.5)
        mobile_spacing = max(spacing, 4)
        gi.update(dimensions=[1 + math.ceil((n - 1) * spacing / mobile_spacing) for n in gi["dimensions"]],
                  spacing=mobile_spacing, samples=min(12, gi.get("samples", 32)))
    if "look" in scene:
        scene["look"].update(shadowMapSize=2048, sunShadowCascadeSize=2048, sunShadowCascadeRefresh=12)
    effects = scene.get("postfx", {}).get("effects", [])
    # Emissive fixtures still illuminate receivers through LUMA. Avoid the full-screen
    # bloom pyramid and a second edge filter on the phone's tile-based GPU.
    effects[:] = [effect for effect in effects if effect["type"] not in ("bloom", "smaa")]
    for effect in effects:
        if effect["type"] == "screenSpaceReflections":
            effect.update(minQuality="high", surfaceGBuffer=0, steps=min(16, effect.get("steps", 64)))
        elif effect["type"] == "ambientOcclusion":
            effect.update(minQuality="high", maxPixels=16)
        elif effect["type"] == "autoExposure":
            effect["meterInterval"] = 8
    terrain = scene.get("terra", {})
    terrain["deferHiddenUploads"] = True
    if "terrainTiles" in terrain:
        terrain["terrainTiles"].update(resolution=33, extentM=1024)
    if "terraweaveHorizon" in terrain:
        terrain["terraweaveHorizon"].update(quality="mobile", presentationQuality="battery-saver", terrainResolution=24)
    if "terraweaveForest" in terrain:
        terrain["terraweaveForest"].update(radiusChunks=1, maxResidentChunks=12, spacingCm=900,
                                          highRangeCm=3000, mediumRangeCm=7000, lowRangeCm=15000, cullRangeCm=22000)

    encoded = json.dumps(scene, ensure_ascii=False, indent=2)
    excluded = {"scene.json", ".cache"}
    if "metahumans/" not in encoded:
        excluded.add("metahumans")

    destination.mkdir(parents=True, exist_ok=True)
    for entry in source.iterdir():
        out = destination / entry.name
        if entry.name in excluded:
            if out.is_dir():
                shutil.rmtree(out)
        elif entry.is_dir():
            shutil.copytree(entry, out, dirs_exist_ok=True)
        else:
            shutil.copy2(entry, out)
    (destination / "scene.json").write_text(encoded + "\n")


if __name__ == "__main__":
    prepare(Path(sys.argv[1]), Path(sys.argv[2]))
