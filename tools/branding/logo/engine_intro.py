"""Build the startup texture, inline web intro and README banners from the approved site artwork."""
from pathlib import Path
from xml.etree import ElementTree as ET
import re

ROOT = Path(__file__).resolve().parents[3]
WORD = ET.parse(ROOT / 'site/brand/wordmark-light.svg').getroot()[0]
MARK = ET.parse(ROOT / 'site/favicon.svg').getroot()
LABEL = ('M29 0H0V36H29M0 18H24', 'M0 36V0H1L30 36H31V0',
         'M34 7C30 1 25 -1 18 -1C7 -1 0 7 0 18C0 29 7 37 18 37C25 37 31 34 34 31V19H19',
         'M0 0V36', 'M0 36V0H1L30 36H31V0', 'M29 0H0V36H29M0 18H24')
POSITIONS = (0, 52, 106, 166, 192, 246)
PAPER = WORD.get('fill')
ACCENT = MARK[1].get('fill')
BLADE = MARK[0][0].get('points')
DIAMOND = MARK[1].get('points')


def label(animated=False):
    paths = ''
    for i, (x, d) in enumerate(zip(POSITIONS, LABEL)):
        attr = f' class="intro-letter" style="animation-delay:{1970+i*50}ms"' if animated else ''
        paths += f'<path d="{d}" transform="translate({x} 0)"{attr}/>'
    return f'<g fill="none" stroke="{ACCENT}" stroke-width="5.4" stroke-linecap="square">{paths}</g>'


def atlas():
    # Pixel coordinates are shared with engine/fledge/splash_play.fdg. Keep transparent gutters for mips.
    word = ''.join(f'<path transform="{p.get("transform")}" d="{p.get("d")}"/>' for p in WORD)
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="1536" height="512">'
            f'<g transform="translate(16 16) scale(2.5)" fill="{PAPER}">{word}</g>'
            f'<g transform="translate(32 300) scale(3)">{label()}</g>'
            f'<polygon transform="translate(1120 516)" fill="{PAPER}" points="{BLADE}"/>'
            f'<polygon transform="translate(1340 368)" fill="{ACCENT}" points="{DIAMOND}"/></svg>')


def web_intro():
    # Inline, so the browser never waits for a texture or font before showing the loader.
    art = []
    for i, path in enumerate(WORD):
        for j, part in enumerate(re.findall(r'M[^Z]+Z', path.get('d'))):
            delay = 1290 + i * 170 + j * 55
            art.append(f'<g transform="{path.get("transform")}"><path class="intro-glyph" '
                       f'style="animation-delay:{delay}ms" d="{part}"/></g>')
    blades = ''.join(f'<g transform="rotate({120*i})"><polygon class="intro-arm" '
                     f'style="animation-delay:{180+84*i}ms" points="{BLADE}"/></g>' for i in range(3))
    style = """
    .intro-symbol{transform:translate(636px,560px) scale(.46);animation:intro-shift .81s .78s both cubic-bezier(.83,0,.17,1)}
    .intro-arm{animation:intro-arm .69s both cubic-bezier(.16,1,.3,1)}
    .intro-core{animation:intro-core .46s both ease-out}
    .intro-pulse{animation:intro-pulse 1.6s 3.75s infinite ease-in-out}
    .intro-glyph{animation:intro-glyph .46s both ease-in-out}
    .intro-letter{animation:intro-letter .37s both ease-in-out}
    @keyframes intro-shift{from{transform:translate(960px,555px) scale(.49)}}
    @keyframes intro-arm{from{opacity:0;transform:rotate(-25deg) translateY(-145px)}}
    @keyframes intro-core{from{opacity:0;transform:rotate(-90deg) scale(0)}}
    @keyframes intro-pulse{50%{transform:scale(1.06)}}
    @keyframes intro-glyph{from{opacity:0;clip-path:inset(0 100% 0 0);transform:translateX(18px)}to{opacity:1;clip-path:inset(0);transform:none}}
    .intro-glyph{transform-box:fill-box}
    @keyframes intro-letter{from{opacity:0}}
    @media(prefers-reduced-motion:reduce){.intro-svg *{animation:none!important}}
    """
    return (f'<svg xmlns="http://www.w3.org/2000/svg" class="intro-svg" viewBox="0 0 1920 1080" '
            f'role="img" aria-label="Nemi ENGINE" fill="{PAPER}"><style>{"".join(style.splitlines())}</style>'
            f'<g class="intro-symbol">{blades}<g class="intro-pulse"><polygon class="intro-core" '
            f'points="{DIAMOND}" fill="{ACCENT}"/></g></g>'
            f'<g transform="translate(794 432) scale(1.5)">{"".join(art)}</g>'
            f'<g transform="translate(797 612)">{label(True)}</g></svg>')


def banner(ink):
    # The settled frame of the intro, cropped to the logo: docs/images/nemi-engine-*.svg in every README.
    blades = ''.join(f'<polygon points="{BLADE}" transform="rotate({120 * i})"/>' for i in range(3))
    word = ''.join(f'<path transform="{p.get("transform")}" d="{p.get("d")}"/>' for p in WORD)
    accent = ACCENT if ink == PAPER else '#91532F'   # the thin label needs more contrast on white
    return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="526 426 872 228" width="872" height="228" fill="{ink}">'
            f'<title>NEMI ENGINE</title><g transform="translate(636 560) scale(.46)">{blades}'
            f'<polygon fill="{ACCENT}" points="{DIAMOND}"/></g>'
            f'<g transform="translate(794 432) scale(1.5)">{word}</g>'
            f'<g transform="translate(797 612)">{label().replace(ACCENT, accent)}</g></svg>\n')


if __name__ == '__main__':
    for name, ink in (('light', '#141210'), ('dark', PAPER)):
        (ROOT / f'docs/images/nemi-engine-{name}.svg').write_text(banner(ink), encoding='utf-8')
    # Offline asset generation only. The game and normal web builds need no JS dependencies.
    import subprocess
    png = ROOT / 'engine/assets/branding/splash_engine.png'
    subprocess.run(['node', '-e', """const sharp = require('sharp');
        sharp(require('fs').readFileSync(0)).png().toFile(process.argv[1])
            .catch(err => { console.error(err); process.exitCode = 1; });""", str(png)],
        input=atlas().encode(), check=True)
