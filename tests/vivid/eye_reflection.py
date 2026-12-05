"""Compare native neutral 0° portraits from the eye-framed Studio fixture."""
import argparse
from pathlib import Path
import re
import statistics

from PIL import Image


def patches(folder, run, actor, boxes):
    if not re.fullmatch(r"v[a-z0-9]+", run):
        raise ValueError("Expected a Studio capture ID")
    with Image.open(folder / f"{run}-{actor}-eyes-neutral-0.png") as png:
        if png.size != (678, 576):
            raise ValueError("Eye probes require the native 678x576 profile view")
        light = png.convert("L")
    return [light.crop(box).tobytes() for box in boxes]


def compare(folder, before, after, detail_before, detail_after):
    # Confine the highlight probe to the cornea. The full eye box also
    # contains lower lid skin (e.g. Luca at 259,275) and the outer corner.
    portrait = ((259, 255, 282, 267), (284, 256, 295, 269), (249, 305, 279, 330))
    # Distinguish a weaker second highlight from a washed-out lower rim.
    detail = ((214, 229, 238, 243), (251, 240, 266, 253), (250, 254, 262, 259))
    for actor in ("ama", "iris", "luca"):
        eye, white, cheek = patches(folder, before, actor, portrait)
        result, softened, control = patches(folder, after, actor, portrait)
        change = statistics.mean(abs(a-b) for a,b in zip(cheek, control))
        print(actor, "sclera peak", max(white), max(softened), "cornea peak", max(eye),
              max(result), "cheek mean absolute change", round(change, 3))
        if max(softened) > max(white)-8 or max(result) < max(eye)-5 or change > 1:
            raise ValueError(f"{actor}: check glare, eye highlight and matched lighting")
        iris, sclera, rim = patches(folder, detail_before, actor, detail)
        glint, surface, lower = patches(folder, detail_after, actor, detail)
        lift = statistics.mean(lower)-statistics.mean(rim)
        print(actor, "close cornea peak", max(iris), max(glint), "sclera peak",
              max(sclera), max(surface), "lower edge mean change", round(lift, 2))
        if max(glint) < max(iris)-5 or max(surface) > max(sclera)-10 or lift > 4:
            raise ValueError(f"{actor}: check cornea and lower lid in the close-up")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    parser.add_argument("before")
    parser.add_argument("after")
    parser.add_argument("detail_before")
    parser.add_argument("detail_after")
    args = parser.parse_args()
    compare(args.folder, args.before, args.after, args.detail_before, args.detail_after)
