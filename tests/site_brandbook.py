"""Check the published layout, downloads and existing symbol against the site sources."""
from pathlib import Path
from zipfile import ZipFile
from xml.etree import ElementTree as ET
import re
import sys

site = Path(__file__).resolve().parents[1] / 'site'
out = Path(sys.argv[1]).resolve()
locales = sorted(p.stem for p in (site / 'i18n').glob('*.json'))
FONT_FILES = [f'nemi_{n}.zip' for n in ('core', 'lat', 'cyr', 'digits', 'full', 'mono')]
for lang in locales:
    root = out if lang == 'en' else out / lang
    brand = '/brand' if lang == 'en' else f'/{lang}/brand'
    for name in ('index', 'devlog', 'brand', 'docs', 'roadmap'):
        page = (root / (name + '.html')).read_text(encoding='utf-8')
        footer = re.search(r'<footer\b[^>]*>.*?</footer>', page, re.S)
        assert footer and f'href="{brand}"' in footer.group(), (lang, name)
        # The current-language switcher and SEO alternates point to the brand page itself.
        links = re.findall(rf'<a\b(?![^>]*\bhreflang=)[^>]*\bhref="{brand}"[^>]*>', page)
        assert len(links) == 1 and links[0] in footer.group(), (lang, name, "brand link must be footer-only")
        first_column = footer.group().split('<div class="foot-cols">', 1)[1].split('</div>', 1)[0]
        assert links[0] in first_column and 't.me/' not in first_column, (lang, name, "brand column")
        assert page.count('class="wordmark" translate="no">Nemi Engine</span>') >= 2, (lang, name)
        assert '<span>AIVERSE</span>' not in page
        if name == 'index':
            assert '<h1 id="engine-title" translate="no">Nemi Engine</h1>' in page, lang
        if name != 'brand':
            continue
        assert '{{' not in page
        downloads = re.findall(r'download href="([^"]+)"', page)
        assert len(downloads) == 7 + len(FONT_FILES) and downloads[0].endswith('RU.pdf' if lang == 'ru' else 'EN.pdf')
        assert sorted(h.split('brand/fonts/')[-1] for h in downloads if 'brand/fonts/' in h) == sorted(FONT_FILES)
        assert 'brand/fonts/LICENSE.txt' in page
        for href in downloads:
            path = (out / href.lstrip('/')).resolve()
            if path.parent.name == 'fonts' and path.suffix == '.zip':
                assert path.is_file(), path      # built by tools/site/build.py, checked below
                continue
            assert path.read_bytes() == (site / path.relative_to(out)).read_bytes(), path
        links = re.findall(r'<link rel="alternate" hreflang="[^"]+" href="([^"]+)"', page)
        assert len(links) == len(locales) and all((out / (link.lstrip('/') + '.html')).is_file() for link in links)
def check_member(pack, name, source):
    data = pack.read('NEMI/' + name)
    if name.endswith('.svg'):  # Git may normalize SVG line endings on checkout.
        assert data.decode('utf-8').splitlines() == source.read_text(encoding='utf-8').splitlines()
    else:
        assert data == source.read_bytes()


with ZipFile(out / 'brand/NEMI.zip') as pack:
    for layout in ('symbol', 'wordmark', 'independent'):
        for surface in ('light', 'dark'):
            name = f'NEMI/Plugins/{layout}-on-{surface}.svg'
            svg = ET.fromstring(pack.read(name))
            assert svg.find(".//*[@id='plugin-name']").text == 'Orbit', name
            assert ('for NEMI ENGINE' in ''.join(svg.itertext())) == (layout == 'independent')
    assert pack.read('NEMI/Plugins/Font/Unbounded.ttf')[:4] == bytes([0, 1, 0, 0])
    assert b'SIL OPEN FONT LICENSE' in pack.read('NEMI/Plugins/Font/OFL.txt')
    assert pack.testzip() is None
    check_member(pack, 'symbol.svg', site / 'favicon.svg')
    for name in ['wordmark.svg', 'wordmark-light.svg', 'NEMI-EN.pdf', 'NEMI-RU.pdf']:
        check_member(pack, name, site / 'brand' / name)
    for name in ['wordmark.png', 'wordmark-light.png', 'symbol.png']:
        assert pack.read('NEMI/' + name).startswith(b'\x89PNG')
# Nemi Display: every style of every subset is published, carries the name and licence, covers its
# subset, and the ZIP of each subset holds all styles in both formats with the licence.
sys.path.insert(0, str(site.parent / 'tools' / 'branding' / 'font'))
from fontTools.ttLib import TTFont  # noqa: E402
from build_font import SUBSETS, MONO, STYLES, slug  # noqa: E402
for name, chars in {**SUBSETS, **MONO}.items():
    with ZipFile(out / 'brand' / 'fonts' / f'{name}.zip') as pack:
        members = set(pack.namelist())
        assert f'{name}/LICENSE.txt' in members and pack.testzip() is None, name
    for weight, italic in STYLES:
        for ext in ('ttf', 'woff2'):
            fname = f'{name}-{slug(weight, italic)}.{ext}'
            assert f'{name}/{fname}' in members, fname
            font = TTFont(out / 'brand' / 'fonts' / fname)
            assert font['name'].getDebugName(16) == ('Nemi Mono' if name in MONO else 'Nemi Display'), fname
            if name in MONO:  # one advance for every glyph
                assert font['post'].isFixedPitch and len({a for a, _ in font['hmtx'].metrics.values()}) == 1, fname
            assert 'Nemi Font License' in font['name'].getDebugName(13), fname
            cmap = font.getBestCmap()
            assert all(ord(c) in cmap for c in chars), (fname, [c for c in chars if ord(c) not in cmap][:5])
# Files renamed in 6.0 still answer at the address published before.
for new in [*(out / 'brand').glob('NEMI*'), *(out / 'brand/fonts').glob('nemi_*')]:
    old = new.with_name(new.name.replace('NEMI', 'AIVERSE', 1).replace('nemi_', 'aiverse_', 1))
    assert old != new and old.read_bytes() == new.read_bytes(), old
print(f'{len(locales)} locales, 5 page types, {7 + len(FONT_FILES)} downloads per locale, language links, logo archive and 120 font files in 6 ZIPs OK')
