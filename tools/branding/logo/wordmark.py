#!/usr/bin/env python3
"""The NEMI wordmark: Bold capitals of Nemi Display with the stemless E.

    python3 tools/branding/logo/wordmark.py          # writes site/brand/wordmark*.svg
    python3 tools/branding/logo/wordmark.py --check  # fails when the files differ

Needs skia-pathops (pip install skia-pathops). Run engine_intro.py and loader.py afterwards."""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools/branding/font'))
import caps  # noqa: E402
import core  # noqa: E402

INK, PAPER = '#141210', '#F3EFE8'
# Letter, then the gap to the next one. Two stems side by side need more air than a stem and the open E.
# The E comes as data: its three bars, top to bottom, are animated separately (engine_intro.py).
LETTERS = ((caps.N, 11), (caps.LOGO_E, 10), (caps.M, 17), (caps.I_, 0))


def num(v):
    return f'{round(v, 2):g}'


def path_data(path):
    """SVG data with y down, cap height 0..100."""
    out = []
    for op, pts in path.segments:
        pts = [(num(x), num(core.CAP - y)) for x, y in pts]
        if op == 'moveTo':
            out.append('M' + ' '.join(pts[0]))
        elif op == 'lineTo':
            out.append('L' + ' '.join(pts[0]))
        elif op in ('closePath', 'endPath'):
            out.append('Z')
        else:
            raise ValueError(f'{op}: the wordmark has straight edges only')
    return ''.join(out)


def letters():
    core.set_weight('Bold')
    x, out = 0, []
    for build, gap in LETTERS:
        if isinstance(build, str):
            out.append((x, 102, build))
            x += 102 + gap
            continue
        path, width = build()
        path.simplify()
        out.append((x, width, path_data(path)))
        x += round(width) + gap
    return out


def svg(color):
    row = letters()
    width = row[-1][0] + row[-1][1]
    paths = ''.join(f'<path transform="translate({num(x)} 0)" d="{d}"/>' for x, _, d in row)
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{num(2 * width)}" height="216" viewBox="0 -4 {num(width)} 108">'
            f'<g fill="{color}">{paths}</g></svg>\n')


def main():
    bad = 0
    for name, color in (('wordmark.svg', INK), ('wordmark-light.svg', PAPER)):
        target, want = ROOT / 'site/brand' / name, svg(color)
        if target.read_text(encoding='utf-8') == want:
            continue
        if '--check' in sys.argv:
            print(f'{name} is out of date (run tools/branding/logo/wordmark.py)')
            bad = 1
        else:
            target.write_text(want, encoding='utf-8')
            print(f'updated {name}')
    return bad


if __name__ == '__main__':
    sys.exit(main())
