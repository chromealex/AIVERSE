"""Read-only export of a MetaHuman outfit's UE source maps and material parameters (run inside the Unreal Editor's
Python, e.g. through the unreal MCP `unreal_python` tool, or `py ue_export_outfit.py <config.json>` in the editor).

Writes ONLY under config["out"] (outside the project): textures/<name>.png (TextureExporterPNG, source pixels),
<out>/<material>_ue.json (all scalar/vector/texture/static-switch parameters) and mh_materials_outfit.json, the
overlay that tools/renderbench/museum_metahumans.py merges into the companion spec (<incoming>/<name>/outfit/).
Never saves, creates, renames or deletes project assets.

The overlay follows the MetaHuman clothing master (M_fabric_simpler and its children; layer channels read from
the master graph): material A = lerp(diffuse_color_1, diffuse_color_2, Masks.G); material B = B_diffuse_color_1
by Masks.B when the instance's "MaterialB option" switch is on; material C = C_color by AO.A when "DoMaterialC" is
on; AO in AO.R. With calibrate_colors_from_gltf the package step keeps the exported glTF look (median of each
layer's interior texels) and only rebuilds the map from these clean masks.

config.json: {"out": "D:/AIVERSE-exports/<name>-outfit", "character": "<name>",
  "materials": {"<glTF material name>": "/Game/.../MaterialInstance", ...}, "roughness": {"<glTF name>": 0.7}}

Licence: the exported maps belong to the outfit's owner (Fab listing / Epic); they are never committed to git.
"""
import json
import os
import sys

import unreal

MEL = unreal.MaterialEditingLibrary
SKIP = {"color_spectrum", "black_masks", "black", "WhiteSquareTexture"}


def params(mic):
    names = lambda f: [str(n) for n in f(mic)]
    tex = {}
    for n in MEL.get_texture_parameter_names(mic):
        t = MEL.get_material_instance_texture_parameter_value(mic, n)
        tex[str(n)] = t.get_path_name().split(".")[0] if t else None
    parent = mic.get_editor_property("parent")
    return {
        "asset": mic.get_path_name().split(".")[0], "parent": parent.get_path_name() if parent else None,
        "scalars": {n: MEL.get_material_instance_scalar_parameter_value(mic, n) for n in names(MEL.get_scalar_parameter_names)},
        "vectors": {n: list(MEL.get_material_instance_vector_parameter_value(mic, n).to_tuple())
                    for n in names(MEL.get_vector_parameter_names)},
        "switches": {n: bool(MEL.get_material_instance_static_switch_parameter_value(mic, n))
                     for n in names(MEL.get_static_switch_parameter_names)},
        "textures": tex,
    }


def export_png(path, out_dir):
    tex = unreal.load_asset(path)
    name = tex.get_name()
    dst = os.path.join(out_dir, "textures", name + ".png")
    if not os.path.isfile(dst):
        task = unreal.AssetExportTask()
        task.object, task.filename, task.automated, task.prompt = tex, dst, True, False
        task.replace_identical, task.exporter = True, unreal.TextureExporterPNG()
        if not unreal.Exporter.run_asset_export_task(task):
            raise RuntimeError("export failed: " + path)
    return "textures/" + name + ".png"


def main(config):
    out = config["out"]
    project = os.path.abspath(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()))
    if os.path.abspath(out).lower().startswith(project.lower()):
        raise RuntimeError("refusing to write inside the UE project: " + out)
    os.makedirs(os.path.join(out, "textures"), exist_ok=True)
    specs = []
    for gltf_name, asset in config["materials"].items():
        mic = unreal.load_asset(asset)
        p = params(mic)
        with open(os.path.join(out, mic.get_name() + "_ue.json"), "w") as f:
            json.dump(p, f, indent=1)
        for t in p["textures"].values():
            if t and t.rsplit("/", 1)[-1] not in SKIP:
                export_png(t, out)
        v, sw = p["vectors"], p["switches"]
        textures = {"mask": export_png(p["textures"]["Masks"], out)}
        if p["textures"].get("AO"):
            textures["ao"] = export_png(p["textures"]["AO"], out)
        layers = []
        if sw.get("MaterialB option") and "B_diffuse_color_1" in v:
            color = v["diffuse_color_1"] if sw.get("B_UseAColor") else v["B_diffuse_color_1"]
            layers.append({"texture": "mask", "channel": "b", "color": [round(c, 4) for c in color[:3]]})
        if sw.get("DoMaterialC") and "ao" in textures:
            layers.append({"texture": "ao", "channel": "a", "color": [round(c, 4) for c in v["C_color"][:3]]})
        spec = {"material_name": gltf_name, "kind": "cloth", "material_source": p["asset"],
                "params": {"diffuse_color_1": [round(c, 4) for c in v["diffuse_color_1"][:3]] + [1],
                           "diffuse_color_2": [round(c, 4) for c in v["diffuse_color_2"][:3]] + [1],
                           "mask_channel": "g", "ao_channel": "r", "ao_amount": 0.85,
                           "roughness": config.get("roughness", {}).get(gltf_name, 0.7), "metallic": 0,
                           "calibrate_colors_from_gltf": True},
                "textures": textures}
        if layers:
            spec["params"]["layers"] = layers
        specs.append(spec)
    overlay = {"character": config["character"],
               "source": "UE %s read-only export (tools/renderbench/ue_export_outfit.py)" % unreal.SystemLibrary.get_engine_version(),
               "materials": specs}
    with open(os.path.join(out, "mh_materials_outfit.json"), "w") as f:
        json.dump(overlay, f, indent=1)
    print("ue_export_outfit: %d material(s) -> %s" % (len(specs), out))


if __name__ == "__main__":
    with open(sys.argv[1]) as f:
        main(json.load(f))
