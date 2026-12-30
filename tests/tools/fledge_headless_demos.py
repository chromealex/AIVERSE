"""Verify the standalone project registry against the original native modules."""
import argparse
from pathlib import Path
import tempfile

from fledge_headless_examples import check
from fledge_headless_float_catalog import compare

ROOT = Path(__file__).resolve().parents[2]
CASES = (
    ("demos/client-command-controls", "maps/controls.json", "48f9a7453d00f0c3"),
    ("demos/material-techniques", "maps/gallery.json", "81ce1cf95f14254d"),
    ("demos/model-triplanar", "maps/gallery.json", "246eb082e553135f"),
    ("demos/voce-speech", "maps/stage.json", "26d4d6054192410d"),
    ("demos/campaign-encounter", "maps/outpost.json", "b8cc4d4bcbfa29da"),
    ("demos/fog-memory", "maps/valley.json", "2eca384e22d3924e"),
    ("demos/fog-memory", "maps/hills.json", "2eca384e22d3924e"),
    ("demos/order-upgrade", "maps/courtyard.json", "145a769dc73ef5d2"),
    ("demos/selection-targeting", "maps/range.json", "4939777359db34ec"),
    ("examples/native/mechanics520", "maps/workshop.json", "11f2e5abed100876"),
)


def float_projects():
    for project, level, _ in CASES:
        yield project, level
    for genre in ("action-rpg", "city-builder", "colony", "idle", "moba",
                  "survival", "survivors", "tower-defense"):
        yield "examples/genres/rts/" + genre, "maps/start.json"
    yield "examples/native/universal_ai", "maps/waypoints.json"
    yield "examples/native/universal_ai_director", "maps/director.json"
    yield "examples/native/universal_ai_gather", "maps/gather.json"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path, nargs="+")
    parser.add_argument("--float", action="store_true", help="Check float restore or compare a same-platform native and Fledge pair")
    args = parser.parse_args()
    programs = [p.resolve(strict=True) for p in args.runner]
    if args.float:
        if len(programs) == 1:
            for project, level in float_projects():
                with tempfile.TemporaryDirectory() as folder:
                    check(programs, project, level, None, Path(folder), root=ROOT, seconds=15)
            return
        if len(programs) != 2:
            parser.error("--float takes one runner or a native and standalone pair")
        failures = []
        for project, level in float_projects():
            with tempfile.TemporaryDirectory() as folder:
                try:
                    result = compare(*programs, ROOT / project, Path(folder), level=level)
                except (ValueError, OSError) as exc:
                    failures.append((project, level, str(exc)))
                else:
                    print(project, level, result, flush=True)
        if failures:
            raise SystemExit(str(failures))
        return
    for case in CASES:
        with tempfile.TemporaryDirectory() as folder:
            check(programs, *case, Path(folder), root=ROOT, seconds=30)


if __name__ == "__main__":
    main()
