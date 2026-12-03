"""Shader Graph for the TerraWeave ground tiles of the museum (apps/renderbench/BenchTerra.h "material").

Four engine terrain-pbr layers (package terrain-pbr, MIT, AIVERSE-PACKAGES): meadow grass and snow projected
from above, forest floor from above, granite triplanar on steep faces. The per-vertex colour baked by the host
carries the layer weights (R rock, G snow, B forest floor) and a macro tint (A), so the blend follows slope and
altitude of the real surface without extra textures (the graph budget is four textures).
"""
import json


def graph(grass=None, forest=None, rock=None, snow=None, grass_m=7.0, forest_m=6.0, rock_m=22.0, snow_m=10.0):
    nodes = []

    def n(i, op, inputs=(), **kw):
        row = {"id": i, "op": op}
        if inputs:
            row["inputs"] = list(inputs)
        row.update(kw)
        nodes.append(row)

    n("vc", "vertexColor")
    if all(t is None for t in (grass, forest, rock, snow)):
        for layer, color in (("grass", [0.17, 0.21, 0.085]), ("forest", [0.08, 0.10, 0.052]),
                             ("rock", [0.32, 0.30, 0.28]), ("snow", [0.8, 0.84, 0.87])):
            n(layer + "Col", "constant", value=color + [1.0])
    else:
        n("zero", "constant", value=0.0)
        n("four", "constant", value=4.0)
        n("pos", "worldPosition")
        n("nrm", "normal")
        n("x", "red", ["pos"]); n("y", "green", ["pos"]); n("z", "blue", ["pos"])
        for name, tex, metres in (("grass", grass, grass_m), ("forest", forest, forest_m), ("snow", snow, snow_m)):
            n(name + "Scale", "constant", value=metres)
            n(name + "U", "divide", ["x", name + "Scale"]); n(name + "V", "divide", ["z", name + "Scale"])
            n(name + "UV", "combine", [name + "U", name + "V", "zero", "zero"])
            n(name + "Col", "sampleTexture", [name + "UV"], texture=tex, srgb=True)
        # Granite triplanar (normal^4 weights), as engine graph::makeTriplanarMaterial.
        n("rockScale", "constant", value=rock_m)
        n("rp", "divide", ["pos", "rockScale"])
        n("rx", "red", ["rp"]); n("ry", "green", ["rp"]); n("rz", "blue", ["rp"])
        n("an", "abs", ["nrm"]); n("w", "pow", ["an", "four"])
        n("wx", "red", ["w"]); n("wy", "green", ["w"]); n("wz", "blue", ["w"])
        n("wxy", "add", ["wx", "wy"]); n("wsum", "add", ["wxy", "wz"])
        n("uvX", "combine", ["rz", "ry", "zero", "zero"]); n("uvY", "combine", ["rx", "rz", "zero", "zero"])
        n("uvZ", "combine", ["rx", "ry", "zero", "zero"])
        for a in "XYZ":
            n("rock" + a, "sampleTexture", ["uv" + a], texture=rock, srgb=True)
            n("b" + a, "divide", ["w" + a.lower(), "wsum"])
            n("rt" + a, "multiply", ["rock" + a, "b" + a])
        n("rockXY", "add", ["rtX", "rtY"]); n("rockCol", "add", ["rockXY", "rtZ"])
    # Weights from the vertex colour.
    n("wRock", "swizzle", ["vc"], mask="rrrr"); n("wSnow", "swizzle", ["vc"], mask="gggg")
    n("wForest", "swizzle", ["vc"], mask="bbbb"); n("macro", "swizzle", ["vc"], mask="aaaa")
    n("c1", "mix", ["grassCol", "forestCol", "wForest"])
    n("c2", "mix", ["c1", "rockCol", "wRock"])
    n("c3", "mix", ["c2", "snowCol", "wSnow"])
    n("half", "constant", value=0.55); n("lo", "constant", value=0.6)
    n("ms", "multiply", ["macro", "half"]); n("tint", "add", ["ms", "lo"])
    n("color", "multiply", ["c3", "tint"])
    return {"version": 1, "domain": "material", "nodes": nodes, "outputs": {"color": "color"}}


def write(path, **textures):
    with open(path, "w") as f:
        json.dump(graph(**textures), f, indent=1)
