#!/usr/bin/env python3
"""Paste a real capture of the running game into the flat-magenta screen of a generated store poster.

    python3 tools/store/composite.py POSTER CAPTURE OUT [--size 1920x1080] [--top N] [--allow-split]

    POSTER   the picture the image model drew: a frame whose screen is flat pure magenta (#FF00FF)
             with nothing drawn on it
    CAPTURE  a real screenshot of the game, any size; it is fitted WHOLE inside the screen, never cropped
    OUT      the finished store screenshot, written as RGB with no alpha, at exactly --size
    --size   the store size to deliver; default 1920x1080, use 1080x1920 for a portrait game
    --top    when the poster's aspect differs from --size, how many rows (or columns) to cut from the
             top (or left); the rest comes off the bottom (or right). Default: centred.
    --allow-split  accept a screen the art cuts in two (an arm drawn right across it). Without it, two
             magenta regions are an error, because that is what a poster with two screens looks like.

Every guarantee below closes a defect seen on a real store set:

  * It replaces ONLY the magenta pixels and their pinkish anti-aliased rim. Art the model drew over the
    screen - a character's pointing hand - stays on top of the game.
  * The screen must be ONE filled rectangle: one connected magenta region whose bounding box it fills.
    Two regions, or a sparse box, are an error, never a guess.
  * A crop to the store aspect that would cut into the screen is refused (ask for 16:9, or for a margin).
  * The capture is fitted whole, letterboxed on dark, so the HUD stays complete.
  * The output is RGB without alpha (Play refuses alpha) at exactly the store size.
  * It PRINTS the screen rectangle, the capture's scale, how many pixels of art over the screen it kept,
    and that no magenta is left. A compositor that prints nothing has verified nothing.

Exit status is non-zero on any failure. Needs Pillow and NumPy.
"""

from __future__ import annotations

import argparse
import sys

import numpy as np
from PIL import Image

DARK = (16, 16, 20)  # the letterbox colour inside the screen


class Failure(Exception):
    pass


def fail(msg: str) -> None:
    raise Failure(msg)


def parse_size(text: str) -> tuple[int, int]:
    w, _, h = text.lower().partition("x")
    return int(w), int(h)


def magenta(rgb: np.ndarray) -> np.ndarray:
    r, g, b = (rgb[..., i].astype(int) for i in range(3))
    return (r > 170) & (g < 110) & (b > 170)


def shift(mask: np.ndarray, dy: int, dx: int) -> np.ndarray:
    """mask moved by (dy, dx) with nothing wrapping round the edges."""
    out = np.zeros_like(mask)
    h, w = mask.shape
    ys, yd = slice(max(dy, 0), h + min(dy, 0)), slice(max(-dy, 0), h + min(-dy, 0))
    xs, xd = slice(max(dx, 0), w + min(dx, 0)), slice(max(-dx, 0), w + min(-dx, 0))
    out[ys, xs] = mask[yd, xd]
    return out


def grow(mask: np.ndarray, reach: int) -> np.ndarray:
    out = mask.copy()
    for _ in range(reach):
        out = out | shift(out, 1, 0) | shift(out, -1, 0) | shift(out, 0, 1) | shift(out, 0, -1)
    return out


def rim(rgb: np.ndarray, core: np.ndarray, reach: int = 2) -> np.ndarray:
    """The anti-aliased edge: pixels next to the screen whose red and blue sit well above their green."""
    r, g, b = (rgb[..., i].astype(int) for i in range(3))
    pinkish = (r - g > 40) & (b - g > 40) & (r > 120) & (b > 120) & ~core
    return pinkish & grow(core, reach)


def regions(mask: np.ndarray, cell: int = 8) -> list[int]:
    """Sizes (in cells) of the connected regions of the mask, largest first, on a coarse grid."""
    h, w = mask.shape
    hh, ww = -(-h // cell), -(-w // cell)
    grid = np.zeros((hh, ww), dtype=bool)
    for y in range(hh):
        for x in range(ww):
            grid[y, x] = mask[y * cell:(y + 1) * cell, x * cell:(x + 1) * cell].any()
    seen = np.zeros_like(grid)
    sizes = []
    for sy, sx in zip(*np.where(grid)):
        if seen[sy, sx]:
            continue
        stack, n = [(sy, sx)], 0
        seen[sy, sx] = True
        while stack:
            y, x = stack.pop()
            n += 1
            for ny, nx in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
                if 0 <= ny < hh and 0 <= nx < ww and grid[ny, nx] and not seen[ny, nx]:
                    seen[ny, nx] = True
                    stack.append((ny, nx))
        sizes.append(n)
    return sorted(sizes, reverse=True)


def crop_to_aspect(img: Image.Image, size: tuple[int, int], top: int | None) -> tuple[Image.Image, tuple[int, int, int, int]]:
    """Crop the poster to the store aspect. Returns the image and (left, top, right, bottom) of the crop box."""
    w, h = img.size
    want, have = size[0] / size[1], w / h
    if abs(have - want) < 0.005:
        return img, (0, 0, w, h)
    if have < want:  # too tall: cut rows
        new_h = round(w / want)
        cut = h - new_h
        t = cut // 2 if top is None else min(max(top, 0), cut)
        box = (0, t, w, t + new_h)
    else:  # too wide: cut columns
        new_w = round(h * want)
        cut = w - new_w
        left = cut // 2 if top is None else min(max(top, 0), cut)
        box = (left, 0, left + new_w, h)
    return img.crop(box), box


def composite(argv: list[str] | None = None) -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("poster")
    ap.add_argument("capture")
    ap.add_argument("out")
    ap.add_argument("--size", default="1920x1080")
    ap.add_argument("--top", type=int, default=None)
    ap.add_argument("--allow-split", action="store_true")
    args = ap.parse_args(argv)
    size = parse_size(args.size)

    poster = Image.open(args.poster).convert("RGB")
    capture = Image.open(args.capture).convert("RGB")
    print(f"poster  {poster.size[0]}x{poster.size[1]}  capture {capture.size[0]}x{capture.size[1]}  target {size[0]}x{size[1]}")

    # 1. the screen must exist in the poster as drawn, and the aspect crop must not touch it
    before = magenta(np.asarray(poster))
    if not before.any():
        fail("no magenta screen in the poster (red > 170, green < 110, blue > 170)")
    cropped, box = crop_to_aspect(poster, size, args.top)
    kept_core = magenta(np.asarray(cropped)).sum()
    if box != (0, 0) + poster.size:
        print(f"cropped to {box} for the store aspect")
        if kept_core != before.sum():
            fail("the crop cuts into the screen - ask for the store aspect, or for a plain margin")

    # 2. scale the frame to the store size, then find the screen in it
    frame = cropped.resize(size, Image.LANCZOS)
    rgb = np.asarray(frame).copy()
    core = magenta(rgb)
    ys, xs = np.where(core)
    y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
    area = (y1 - y0) * (x1 - x0)
    fill = core.sum() / area
    edges = [core[y0, x0:x1].mean(), core[y1 - 1, x0:x1].mean(), core[y0:y1, x0].mean(), core[y0:y1, x1 - 1].mean()]
    if fill < 0.6 or sum(e >= 0.7 for e in edges) < 3:
        fail(f"the magenta is not one filled rectangle (fill {fill:.2f}, edges {[round(e, 2) for e in edges]})")
    parts = regions(core)
    if len(parts) > 1 and parts[1] > 0.01 * parts[0] and not args.allow_split:
        fail(f"{len(parts)} separate magenta regions (sizes {parts[:4]} cells) - two screens? If the art cuts "
             f"one screen in two on purpose, pass --allow-split")
    replace = core | rim(rgb, core)
    print(f"screen  x {x0}-{x1}  y {y0}-{y1}  ({x1 - x0}x{y1 - y0}, {100 * (x1 - x0) / size[0]:.0f}% of the width, fill {fill:.2f})")

    # 3. fit the capture whole inside the screen, on dark
    bw, bh = x1 - x0, y1 - y0
    scale = min(bw / capture.size[0], bh / capture.size[1])
    cw, ch = max(1, round(capture.size[0] * scale)), max(1, round(capture.size[1] * scale))
    layer = Image.new("RGB", (bw, bh), DARK)
    layer.paste(capture.resize((cw, ch), Image.LANCZOS), ((bw - cw) // 2, (bh - ch) // 2))
    layer_np = np.asarray(layer)

    # 4. replace only the screen pixels; everything the art drew over the screen stays
    window = rgb[y0:y1, x0:x1]
    sel = replace[y0:y1, x0:x1]
    window[sel] = layer_np[sel]
    kept_art = int(area - sel.sum())

    # 5. verify, then write RGB without alpha
    out = Image.fromarray(rgb)
    left = int(magenta(np.asarray(out)).sum())
    if left:
        fail(f"{left} magenta pixels remain")
    if out.size != size or out.mode != "RGB":
        fail(f"output is {out.size} {out.mode}, wanted {size} RGB")
    out.save(args.out, **({"quality": 95} if args.out.lower().endswith((".jpg", ".jpeg")) else {}))
    print(f"capture scaled x{scale:.3f} to {cw}x{ch}; {kept_art} px of art over the screen kept; no magenta left")
    print(f"wrote {args.out}  {out.size[0]}x{out.size[1]} {out.mode}")


def main(argv: list[str] | None = None) -> int:
    try:
        composite(argv)
    except Failure as exc:
        print(f"FAIL: {exc}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
