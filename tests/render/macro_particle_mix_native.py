"""Generate two independent opaque PBR materials for the native particle-mixture oracle."""
import argparse
import copy
import json
from pathlib import Path
import struct
import subprocess
import zlib


def write_json(path, value):
    path.write_text(json.dumps(value, indent=2) + "\n", encoding="utf-8")


def generate(folder):
    folder.mkdir(parents=True, exist_ok=True)
    views, accessors, data = [], [], bytearray()

    def accessor(values, dimensions, scalar=False):
        while len(data) % 4:
            data.append(0)
        start = len(data)
        fmt = "H" if scalar else "f"
        for row in values:
            data.extend(struct.pack("<" + fmt * dimensions, *row))
        views.append({"buffer": 0, "byteOffset": start, "byteLength": len(data)-start})
        accessors.append({"bufferView": len(views)-1, "componentType": 5123 if scalar else 5126,
                          "count": len(values), "type": "SCALAR" if scalar else f"VEC{dimensions}"})
        return len(accessors)-1

    positions = [(-.8,-.8,0.), (.8,-.8,0.), (-.8,.8,0.), (.8,.8,0.)]
    attributes = {"POSITION": accessor(positions, 3), "NORMAL": accessor([(0,0,1)]*4, 3),
                  "TANGENT": accessor([(1,0,0,1)]*4, 4),
                  "TEXCOORD_0": accessor([(0,0),(40,0),(0,40),(40,40)], 2),
                  "COLOR_0": accessor([(1,1,1,0),(1,1,1,1),(1,1,1,0),(1,1,1,1)], 4)}
    accessors[0].update(min=[-.8,-.8,0], max=[.8,.8,0])
    # The ordinary PBR route uses one metre per unit of UV0.
    plain_uv = accessor([(0,0),(1.6,0),(0,1.6),(1.6,1.6)], 2)
    # Keep interpolated FP32 chart precision commensurate with the D32 check.
    footprint=[(-.012,-.012),(.012,-.012),(-.012,.012),(.012,.012)]
    support_pos=accessor([(x,y,0.) for x,y in footprint],3)
    accessors[support_pos].update(min=[-.012,-.012,0],max=[.012,.012,0])
    support_uv=accessor([(x/.04,y/.04) for x,y in footprint],2)
    rotated_uv=accessor([(-y/.04,x/.04) for x,y in footprint],2)
    mirrored_uv=accessor([(-x/.04,y/.04) for x,y in footprint],2)
    indices = accessor([(i,) for i in [0,1,2,1,3,2]], 1, True)
    (folder/"swatch.bin").write_bytes(data)

    def png_chunk(kind, content):
        return struct.pack(">I",len(content))+kind+content+struct.pack(">I",zlib.crc32(kind+content))
    def image(name, pixel):
        rows = [b"\0"+b"".join(bytes(pixel(x,y)) for x in range(8)) for y in range(8)]
        png = b"\x89PNG\r\n\x1a\n"+png_chunk(b"IHDR",struct.pack(">IIBBBBB",8,8,8,6,0,0,0))
        (folder/name).write_bytes(png+png_chunk(b"IDAT",zlib.compress(b"".join(rows)))+png_chunk(b"IEND",b""))
    image("flat-normal.png",lambda x,y:(128,128,255,255))
    image("oxide-albedo.png",lambda x,y:(205+40*(x//2%2),230,220,255))
    image("cobalt-albedo.png",lambda x,y:(215,230,190+55*(y//2%2),255))
    image("oxide-orm.png",lambda x,y:(255,190+55*(x//2%2),0,255))
    image("cobalt-orm.png",lambda x,y:(255,150+100*(y//2%2),0,255))

    def material(name, color, roughness, seed, height, layout, tex):
        return {"name": name, "doubleSided": True, "normalTexture": {"index":0},
                "pbrMetallicRoughness": {"baseColorFactor": [*color,1], "roughnessFactor": roughness,
                                         "metallicFactor": 0, "baseColorTexture":{"index":tex},
                                         "metallicRoughnessTexture":{"index":tex+2}},
                "extras": {"aiverseMacro": {"version":1,"mode":"granular","maxDetail":3,"density":1,
                           "tileMetres":[.04,.04],"maxDisplacementMetres":height,
                           "grain":{"seed":seed,"cellMetres":.0005,"minDiameter":.00035,
                                    "maxDiameter":.00047,"maxHeight":height,"minAspect":.85,
                                    "layoutVersion":layout}}}}
    materials = [material("Cinnabar ceramic frit",(.78,.035,.012),.82,8351,.00008,1,1),
                 material("Cobalt glass frit",(.015,.04,.68),.26,17993,.00021,3,2)]
    base = {"asset":{"version":"2.0"},"buffers":[{"uri":"swatch.bin","byteLength":len(data)}],
            "images":[{"uri":n+".png"} for n in ("flat-normal","oxide-albedo","cobalt-albedo","oxide-orm","cobalt-orm")],
            "textures":[{"source":n} for n in range(5)],"bufferViews":views, "accessors":accessors, "materials":materials,
            "meshes":[{"primitives":[{"attributes":attributes, "indices":indices, "material":0}]}],
            "nodes":[{"mesh":0}],"scenes":[{"nodes":[0]}],"scene":0}
    # Preserve the source chart and grain seed; vary only the red height channel.
    for name in ("real","flat"):
        value=copy.deepcopy(base)
        image("height-"+name+".png",lambda x,y:(215 if name=="real" else 128,255,255,255))
        value["images"].append({"uri":"height-"+name+".png"})
        value["textures"].append({"source":5})
        # The raised fixture exceeds the full height of a free-standing grain.
        # Any protrusions measured there must be anchored to the raised field.
        value["materials"][0]["extras"]["aiverseMacro"]["maxDisplacementMetres"]=.00055
        value["materials"][0]["extras"]["aiverseMacro"]["heightTexture"]={"index":5}
        write_json(folder/("substrate-"+name+".gltf"),value)
        value["materials"][0]["extras"]["aiverseMacro"]["tileMetres"][0]*=1.5
        write_json(folder/("substrate-miscalibrated-"+name+".gltf"),value)
    # Same height, grain IDs, and UV centre in each control. Rotating or
    # reflecting the chart must rotate or reflect the native D32 image.
    for sign, channel in [("plus",198),("minus",57)]:
        image("support-"+sign+".png",lambda x,y:(channel,128,234,255))
    for name in ("plus","minus","zero","flat","rotated","mirrored"):
        model=copy.deepcopy(base)
        model["images"] += [{"uri":"height-flat.png"},{"uri":"support-"+("minus" if name=="minus" else "plus")+".png"}]
        model["textures"] += [{"source":5},{"source":6}]
        profile=model["materials"][0]["extras"]["aiverseMacro"]
        profile["heightTexture"]={"index":5}
        profile["maxDisplacementMetres"]=.00055
        model["materials"][0]["normalTexture"]={"index":0 if name=="flat" else 6,"scale":0 if name=="zero" else 1}
        model["meshes"][0]["primitives"][0]["attributes"].update(POSITION=support_pos,TEXCOORD_0=support_uv)
        if name in ("rotated","mirrored"):
            model["meshes"][0]["primitives"][0]["attributes"]["TEXCOORD_0"]=rotated_uv if name=="rotated" else mirrored_uv
        write_json(folder/("support-"+name+".gltf"),model)
    # Opposite normals make a secondary pass accidentally tracing its own
    # normal texture observable in the independent colour/ownership test.
    base["images"] += [{"uri":"support-plus.png"},{"uri":"support-minus.png"}]
    base["textures"] += [{"source":5},{"source":6}]
    for i, mat in enumerate(base["materials"]):
        mat["normalTexture"]["index"]=5+i
    names = ["direct-a","direct-b","mix-0","mix-25","mix-50","mix-75","mix-100","gradient","mix-seed","plain-a","plain-b","plain-50"]
    for name in names:
        model = copy.deepcopy(base)
        plain = name.startswith("plain-")
        if plain:
            for m in model["materials"]:
                del m["extras"]
            model["meshes"][0]["primitives"][0]["attributes"]["TEXCOORD_0"] = plain_uv
        if name in ("direct-b","plain-b"):
            model["meshes"][0]["primitives"][0]["material"] = 1
        elif name not in ("direct-a","plain-a"):
            gradient = name == "gradient"
            fraction = 1 if gradient else .5 if name=="mix-seed" else int(name.split("-")[1])/100
            model["materials"][0].setdefault("extras",{})["aiverseMacroParticleMix"] = {
                "version":1,"material":1,"fraction":fraction,"weightSource":"COLOR_0.a" if gradient else "constant",
                "cellMetres":.00055,"seed":513133 if name=="mix-seed" else 12345}
        write_json(folder/(name+".gltf"), model)
        recipe = {"id":"two-ceramic-frits","model":name+".gltf","width":512,"height":512,
                   "macroMode":"auto","near":.0001,"far":10,"fovYDegrees":40,"cameras":[
                       {"name":"close frit","eye":[0,0,.035],"target":[0,0,0]}],
                   "materialQuality":"high","sunDirection":[.35,.45,.85],"sunIntensity":1.,
                   "sunColor":[1,1,1],"groundColor":[.14,.14,.14],"skyColor":[.45,.49,.56],"postfx":{"hdr":"on","effects":[]}}
        if plain:
            del recipe["macroMode"]
        write_json(folder/(name+".json"),recipe)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    parser.add_argument("--native", type=Path)
    parser.add_argument("--substrate",action="store_true")
    args = parser.parse_args()
    generate(args.folder)
    if args.native:
        for mode in (("substrate","substrate-metric") if args.substrate else ("particle-mix",)):
            subprocess.run([str(args.native.resolve()),str(args.folder.resolve()),"dedicated",mode],check=True)
