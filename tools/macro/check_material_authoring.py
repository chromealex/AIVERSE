"""Check native material and graph authoring over MCP in an isolated showcase copy."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
import tempfile


def call(binary, engine, fixture, name, arguments):
    requests = [
        {"id": 1, "method": "initialize", "params": {
            "protocolVersion": "2024-11-05", "capabilities": {},
            "clientInfo": {"name": "macro-material-qa", "version": "1"}}},
        {"method": "notifications/initialized"},
        {"id": 2, "method": "tools/call", "params": {"name": name, "arguments": arguments}},
    ]
    payload = "".join(json.dumps({"jsonrpc": "2.0", **req}) + "\n" for req in requests)
    result = subprocess.run(
        [str(binary), "--no-editor", "--port", "0", "--engine", str(engine), "--game", str(fixture)],
        input=payload, text=True, capture_output=True, timeout=60, check=True)
    for line in result.stdout.splitlines():
        reply = json.loads(line)
        if reply.get("id") != 2:
            continue
        if "error" in reply:
            raise RuntimeError(f"{name}: {reply['error']}")
        value = json.loads(reply["result"]["content"][0]["text"])
        if "error" in value or reply["result"].get("isError"):
            raise RuntimeError(f"{name}: {value}")
        return value
    raise RuntimeError(f"No response to {name}: {result.stderr}")


def verify(args, fixture):
    def invoke(operation, **kwargs):
        return call(args.binary, args.engine, fixture, operation, kwargs)

    material = "qa_cone_scale"
    tile = [0.009, 0.012]
    invoke("material_set", name=material, material={
        "roughness": 0.83, "aiverseMacro": {"version": 1, "mode": "granular", "tileMetres": tile, "maxDetail": 3}})
    invoke("material_apply", type="catapult", node="Turret", material=material)
    library = invoke("material_list", type="catapult")["library"]
    if library[material]["aiverseMacro"]["tileMetres"] != tile:
        raise ValueError("Material tile did not survive a fresh process")
    rules = json.loads((fixture / "rules.json").read_text())
    assignments = rules["types"]["catapult"]["view"]["assign"]
    if assignments.get("Turret") != material:
        raise ValueError("Missing assignment on the saved model")

    starters = invoke("macro_material_templates")["templates"]
    expected = {"macro_" + name for name in (
        "concrete", "brick", "asphalt", "plaster", "leather", "cork", "paper", "rubber")}
    missing = expected - {row["name"] for row in starters}
    if missing:
        raise ValueError(f"Missing MACRO starters: {sorted(missing)}")
    bark = next(row for row in starters if row["name"] == "macro_bark")
    if len({row["name"] for row in starters}) != len(starters):
        raise ValueError("Duplicate MACRO starter")
    if any(row["profile"]["mode"] != "normalHeight" for row in starters):
        raise ValueError("Invalid metric starter")
    graph = bark["graph"]
    graph["size"] = 32
    name = "qa_bark_graph"
    invoke("texture_graph_validate", graph=graph)
    invoke("texture_graph_set", name=name, graph=graph)
    if invoke("texture_graph_get", name=name)["graph"] != graph:
        raise ValueError("Saved graph differs on reload")
    invoke("texture_graph_bake_set", graph=graph, textureName=name)
    invoke("texture_graph_material_variant", base=material, textureName=name, materialName="qa_baked_bark", macroSurface=True)
    baked = invoke("material_list", type="catapult")["library"]["qa_baked_bark"]
    for field, role in [(baked["normalMap"], "normal"), (baked["aiverseMacro"]["heightTexture"], "height")]:
        if field != f"content/textures/{name}/{role}.png" or not (fixture / field).is_file():
            raise ValueError(f"Missing baked {role} map")
    if baked["aiverseMacro"]["tileMetres"] != bark["profile"]["tileMetres"]:
        raise ValueError("Baked tile differs from the native starter")
    return {"starters": [row["name"] for row in starters], "materialTileMetres": tile, "assignment": assignments, "bakedMaterial": baked}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("binary", "engine", "showcase", "scratch"):
        parser.add_argument(arg, type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=args.scratch) as tmp:
        fixture = Path(tmp) / "showcase"
        shutil.copytree(args.showcase, fixture)
        print(json.dumps(verify(args, fixture), indent=2))
