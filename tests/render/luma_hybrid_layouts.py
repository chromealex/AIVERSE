"""Check the GPU layouts against the six former LumaWeaveHybrid C++ records."""
import os
from pathlib import Path
import re
import subprocess

SHADERS = Path(__file__).resolve().parents[2] / "engine/compute/shaders"
# sizeof and offsetof from the native records. Each member was an aligned
# four-lane vector. Preserve the signedness and order even for equal sizes.
LAYOUTS = {
    "field_trace": {
        "Ray": (32, "float4 from; float4 way;"),
        "Hit": (32, "float4 place; uint4 status;"),
        "Volume": (64, "float4 origin; float4 settings; uint4 counts; uint4 limits;"),
        "Answer": (32, "float4 place; uint4 validity;"),
    },
    "mixed_rays": {
        "Lit": (64, "float4 screen; float4 cache; float4 sky; uint4 known;"),
        "LitOut": (32, "float4 light; uint4 state;"),
    },
}


def main():
    for source, records in LAYOUTS.items():
        msl = subprocess.check_output(
            [os.environ.get("FLEDGE", "fledge"), "shader", f"{source}.fdg", "--target", "msl"],
            cwd=SHADERS, text=True,
        )
        for name, (size, fields) in records.items():
            body = re.search(rf"\bstruct {name}\s*\{{([^}}]*)\}};", msl)
            actual = " ".join(body[1].split()) if body else ""
            if actual != fields or 16 * actual.count(";") != size:
                raise SystemExit(f"{source}.{name} layout differs from C++ ({size} bytes), got {actual!r}")
            print(f"{source}.{name} {size} bytes")


if __name__ == "__main__":
    main()
