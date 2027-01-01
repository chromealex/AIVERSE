"""Compare the original Lua host with the built-in float registrations."""
import argparse
from pathlib import Path
import tempfile

from fledge_headless_bench import CASES, LAB, run
from fledge_headless_float_catalog import compare, same


def check(native, fledge):
    errors = []
    bench = LAB / "bench"
    levels = {p.stem: p for p in (bench / "maps").glob("*.json")}
    if not CASES.keys() <= levels.keys():
        raise ValueError("missing benchmark handler map")
    for name in ["lua_lab", *CASES, *sorted(levels.keys() - CASES.keys())]:
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            try:
                if name == "lua_lab":
                    report = compare(native, fledge, LAB, root)
                elif name in CASES:
                    report = compare(native, fledge, bench, root, level=f"maps/{name}.json")
                else:
                    left = run(native, root, name, "native", None)
                    right = run(fledge, root, name, "fledge", None)
                    same(name, left, right)
                    report = "40 ticks + replay"
                print(name, report, flush=True)
            except (AssertionError, ValueError) as error:
                print(name, "FAIL", error, flush=True)
                errors.append(name)
    if errors:
        raise SystemExit("Failed: " + ", ".join(errors))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    args = parser.parse_args()
    check(args.native.resolve(strict=True), args.fledge.resolve(strict=True))
