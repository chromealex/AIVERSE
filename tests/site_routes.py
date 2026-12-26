"""Check all generated site pages using GitHub Pages' extensionless HTML resolution."""
from html import unescape
import json
from pathlib import Path
import re
import sys
from urllib.parse import unquote, urljoin, urlsplit

out = Path(sys.argv[1])
origin = 'https://' + (out / 'CNAME').read_text().strip()
languages = {p.stem for p in (Path(__file__).resolve().parents[1] / 'site/i18n').glob('*.json')}
files = {'/' + p.relative_to(out).as_posix() for p in out.rglob('*') if p.is_file()}
pages = {p for p in files if p.endswith('.html') and not p.startswith(('/demos/', '/media/'))}
redirects = {p: re.findall(r'location\.replace\("([^"]+)"', (out / p[1:]).read_text(encoding='utf-8'))
             for p in pages if 'name="aiverse-redirect"' in (out / p[1:]).read_text(encoding='utf-8')}
pages -= redirects.keys()
assert pages and '/index.html' in pages
# Addresses published before the extensionless URLs: links in releases and READMEs still use them.
for old, target in redirects.items():
    assert len(target) == 1 and (target[0] + 'index.html' if target[0].endswith('/') else target[0] + '.html') in pages, old
for lang in languages:
    prefix = '/' if lang == 'en' else f'/{lang}/'
    for name in ('blog', 'plugins', 'docs-packages', 'devblog-render', 'system-terraweave'):
        assert f'{prefix}{name}.html' in redirects, prefix + name
for name in ('index', 'releases', 'catalog', 'docs-packages'):
    assert f'/en/{name}.html' in redirects, name
errors = {}
targets = set()
articles = 0


def check_link(source, href):
    if href.startswith('#'):
        return
    url = urlsplit(urljoin(origin + source, unescape(href)))
    if url.scheme not in ('http', 'https') or url.netloc != urlsplit(origin).netloc:
        return
    path = unquote(url.path)
    target = path + 'index.html' if path.endswith('/') else path if path in files else path + '.html'
    if path.endswith('.html') or target not in files:
        errors.setdefault(href, source)
    if target in pages:
        if url.query or '=' in url.fragment:
            errors.setdefault(href, source)
        targets.add(target)


for name in sorted(pages):
    text = (out / name[1:]).read_text(encoding='utf-8')
    path = name.removesuffix('index.html') if name.endswith('/index.html') else name.removesuffix('.html')
    assert re.findall(r'<link rel="canonical" href="([^"]+)"', text) == [path], name
    assert 'http-equiv="refresh"' not in text and not name.startswith('/en/'), name
    alt = dict(re.findall(r'<link rel="alternate" hreflang="([^"]+)" href="([^"]+)"', text))
    assert alt.keys() == languages, name
    assert all(alt[lang] == ('/' if lang == 'en' else f'/{lang}/') + alt['en'][1:] for lang in languages), name
    markup = re.sub(r'<script\b[^>]*>.*?</script>', '', text, flags=re.S)
    for href in set(re.findall(r'\s(?:href|src|poster|data-entry)="([^"]+)"', markup)):
        check_link(path, href)
    for src in re.findall(r'<script [^>]*src="([^"]+)"', text):
        check_link(path, src)
    if re.fullmatch(r'/devlog/[^/]+', alt['en']):
        articles += 1
        assert text.count('<h1>') == 1 and 'class="crumbs post-nav"' in text, name

for lang in languages:
    prefix = '/' if lang == 'en' else f'/{lang}/'
    entries = json.loads((out / prefix[1:] / 'devlog.json').read_text(encoding='utf-8'))['entries']
    for entry in entries:
        slug = entry['id'].split('-', 3)[-1]
        article = f'{prefix}devlog/{slug}.html'
        assert article in pages and article in targets, article
assert articles == len(languages) * len(entries), articles
assert not errors, list(errors.items())[:20]
print(f'{len(pages)} pages, {articles} articles, {len(languages)} languages. Internal URLs and resources OK.')
