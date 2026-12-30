"""Verify the standalone project registry against the original native modules."""
import argparse
from pathlib import Path
import tempfile

from fledge_headless_examples import check

ROOT = Path(__file__).resolve().parents[2]
CASES = (
    ("demos/campaign-encounter", "maps/outpost.json", "b8cc4d4bcbfa29da"),
    ("demos/fog-memory", "maps/valley.json", "2eca384e22d3924e"),
    ("demos/fog-memory", "maps/hills.json", "2eca384e22d3924e"),
    ("demos/order-upgrade", "maps/courtyard.json", "145a769dc73ef5d2"),
    ("demos/selection-targeting", "maps/range.json", "4939777359db34ec"),
    ("examples/native/mechanics520", "maps/workshop.json", "11f2e5abed100876"),
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path, nargs="+")
    programs = [p.resolve(strict=True) for p in parser.parse_args().runner]
    for case in CASES:
        with tempfile.TemporaryDirectory() as folder:
            check(programs, *case, Path(folder), root=ROOT, seconds=30)


if __name__ == "__main__":
    main()
