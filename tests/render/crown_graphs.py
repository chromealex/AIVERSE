"""Check the model shader assembled for each TerraWeave crown graph.

Run with the path to the nemi_fledge_metal_texts executable. The regular
Metal syntax check alone cannot tell whether a graph uses the right wind.
"""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("texts", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as folder:
        subprocess.run([args.texts.resolve(), folder], check=True)
        for name, inputs in (
            ("crown_near", "sg_world,sg_object,sg_color,sg_anim"),
            ("crown_far", "sg_object,sg_color,sg_anim"),
            ("crown_field", "sg_world,sg_object,sg_color,sg_anim"),
        ):
            source = (Path(folder) / f"engine_graph_{name}.metal").read_text()
            if len(re.findall(rf"\bfloat4\s+{name}\s*\(", source)) != 1:
                raise SystemExit(f"{name}: expected one Fledge function definition")
            compact = "".join(source.split())
            if compact.count(f"tw_offset={name}({inputs});") != 1:
                raise SystemExit(f"{name}: incorrect wind graph or vertex inputs")
            if compact.count("sg_at.xyz+=tw_offset.xyz;") != 1:
                raise SystemExit(f"{name}: missing or repeated vertex displacement")
            print(f"{name} passed")


if __name__ == "__main__":
    main()
