"""Check the published layout, downloads and existing symbol against the site sources."""
from pathlib import Path
from zipfile import ZipFile
from xml.etree import ElementTree as ET
import re
import sys

site = Path(__file__).resolve().parents[1] / 'site'
out = Path(sys.argv[1]).resolve()
locales = sorted(p.stem for p in (site / 'i18n').glob('*.json'))
FONT_FILES = [f'aiverse_{n}-display-bold.{ext}' for n in ('core', 'lat', 'cyr', 'digits', 'full') for ext in ('ttf', 'woff2')]
for lang in locales:
    root = out if lang == 'en' else out / lang
    for name in ('index', 'devlog', 'brand', 'docs', 'roadmap'):
        page = (root / (name + '.html')).read_text(encoding='utf-8')
        footer = re.search(r'<footer\b[^>]*>.*?</footer>', page, re.S)
        assert footer and 'href="brand.html"' in footer.group(), (lang, name)
        # The current-language switcher and SEO alternates point to the brand page itself.
        links = re.findall(r'<a\b(?![^>]*\bhreflang=)[^>]*\bhref="brand\.html"[^>]*>', page)
        assert len(links) == 1 and links[0] in footer.group(), (lang, name, "brand link must be footer-only")
        first_column = footer.group().split('<div class="foot-cols">', 1)[1].split('</div>', 1)[0]
        assert links[0] in first_column and 't.me/' not in first_column, (lang, name, "brand column")
        assert 'class="wordmark"' in page, (lang, name)
        assert '<span>AIVERSE</span>' not in page
        if name == 'index':
            assert re.search(r'<h1 id="engine-title"><img [^>]+wordmark-light.svg', page)
        if name != 'brand':
            continue
        assert '{{' not in page
        downloads = re.findall(r'download href="([^"]+)"', page)
        assert len(downloads) == 7 + len(FONT_FILES) and downloads[0].endswith('RU.pdf' if lang == 'ru' else 'EN.pdf')
        assert sorted(h.split('brand/fonts/')[-1] for h in downloads if 'brand/fonts/' in h) == sorted(FONT_FILES)
        assert 'brand/fonts/LICENSE.txt' in page
        for href in downloads:
            path = (root / href).resolve()
            assert path.read_bytes() == (site / path.relative_to(out)).read_bytes(), path
        links = re.findall(r'<link rel="alternate" hreflang="[^"]+" href="([^"]+)"', page)
        assert len(links) == len(locales) and all((root / link).is_file() for link in links)
def check_member(pack, name, source):
    data = pack.read('AIVERSE/' + name)
    if name.endswith('.svg'):  # Git may normalize SVG line endings on checkout.
        assert data.decode('utf-8').splitlines() == source.read_text(encoding='utf-8').splitlines()
    else:
        assert data == source.read_bytes()


with ZipFile(out / 'brand/AIVERSE.zip') as pack:
    for layout in ('symbol', 'wordmark', 'independent'):
        for surface in ('light', 'dark'):
            name = f'AIVERSE/Plugins/{layout}-on-{surface}.svg'
            svg = ET.fromstring(pack.read(name))
            assert svg.find(".//*[@id='plugin-name']").text == 'Orbit', name
            assert ('for AIVERSE ENGINE' in ''.join(svg.itertext())) == (layout == 'independent')
    assert pack.read('AIVERSE/Plugins/Font/Unbounded.ttf')[:4] == bytes([0, 1, 0, 0])
    assert b'SIL OPEN FONT LICENSE' in pack.read('AIVERSE/Plugins/Font/OFL.txt')
    assert pack.testzip() is None
    check_member(pack, 'symbol.svg', site / 'favicon.svg')
    for name in ['wordmark.svg', 'wordmark-light.svg', 'AIVERSE-EN.pdf', 'AIVERSE-RU.pdf']:
        check_member(pack, name, site / 'brand' / name)
    for name in ['wordmark.png', 'wordmark-light.png', 'symbol.png']:
        assert pack.read('AIVERSE/' + name).startswith(b'\x89PNG')
# AIVERSE Display: every published font file is the committed build and covers its subset.
sys.path.insert(0, str(site.parent / 'tools' / 'branding' / 'font'))
from fontTools.ttLib import TTFont  # noqa: E402
from build_font import SUBSETS  # noqa: E402
for name, chars in SUBSETS.items():
    for ext in ('ttf', 'woff2'):
        font = TTFont(out / 'brand' / 'fonts' / f'{name}-display-bold.{ext}')
        assert font['name'].getDebugName(1) == 'AIVERSE Display', name
        assert 'AIVERSE Font License' in font['name'].getDebugName(13), name
        cmap = font.getBestCmap()
        assert all(ord(c) in cmap for c in chars if len(c) == 1), (name, ext)
print(f'{len(locales)} locales, 5 page types, {7 + len(FONT_FILES)} downloads per locale, language links, logo archive and fonts OK')
