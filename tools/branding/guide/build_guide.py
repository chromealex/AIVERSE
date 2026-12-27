#!/usr/bin/env python3
"""Build the Nemi brand guide (EN, RU) and the logo pack.

    python3 tools/branding/guide/build_guide.py --unbounded FONT.ttf --onest DIR [--chrome BINARY]

Writes site/brand/NEMI-EN.pdf, NEMI-RU.pdf and NEMI.zip (logos, icons, both guides, plugin templates).
Needs Chrome or Chromium for the PDFs and Node with sharp for the PNGs. The two OFL fonts are not in the
repository: Unbounded.ttf (variable) comes from the current pack or Google Fonts, DIR is the `files` folder
of the npm package @fontsource/onest. Run after changing the wordmark, the symbol or the texts below;
tests/site_brandbook.py checks the result."""
import argparse
import subprocess
import tempfile
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
SITE = ROOT / 'site'
INK, PAPER, SAND, DIAMOND = '#141210', '#F3EFE8', '#EAE3D9', '#E9C3A4'
CAP = 100   # cap height of the wordmark in its own units
COMPAT = 'for NEMI ENGINE'

TEXT = {
    'en': dict(
        guide='Brand guidelines',
        logo='Wordmark and symbol',
        word='Wordmark', word_p='Use the full name on covers and banners.<br>Use the supplied SVG to preserve the cut of the E<br>and the spacing between letters.',
        sym='Symbol', sym_p='For tabs and avatars, use<br>the three arms around<br>the central diamond.',
        space='Spacing and size', h='H is the height of the wordmark',
        space_p='Leave at least one H of clear space on every side of the wordmark.<br>Use the wordmark at 60 px wide or larger. For smaller spaces, use the symbol at 16 px or larger.',
        palette='Colour palette', colors=('Ink', 'Paper', 'Diamond'),
        palette_p='Use the ink wordmark on light backgrounds and the paper version on dark backgrounds.<br>Choose an uncluttered area of a photograph. Darken the background if contrast is low.<br>Keep the diamond peach and preserve the original proportions of the symbol.',
        type='Type and files',
        fonts=('Name of the engine, titles in brand materials', 'Site headings and plugin names', 'Body text and button labels', 'Code, measurements and technical labels'),
        files=('For web and print. Scale proportionally.', 'For slides and social media. Choose a file larger than the display size.', 'For browser tabs. Use the supplied favicon from the pack.'),
        plugins='Plugin logos', psym='Symbol and name',
        psym_p='For the catalogue and plugin panel.<br>Size the symbol to 1.7 H. Leave half<br>an H between the symbol and name.',
        pfull='Full signature', pfull_p='For covers and READMEs. Match the<br>capital heights. Leave one H on each<br>side of the slash.',
        plugins_p='H is the cap height of the plugin name. Leave at least one H of clear space around the entire logo.<br>Orbit is a sample name. Set the plugin name in Unbounded SemiBold and keep its original capitalisation.',
        own='Plugins with their own symbol', compat='Your symbol and a compatibility line',
        own_p=f'Place the plugin symbol on the left. On the right, set the name above “{COMPAT}”.<br>Left-align both lines. Leave one H between the symbol and the text.<br>Widen the canvas for longer names. Keep the proportions of the symbol and lettering.',
        own_b='Open Plugins in the ZIP, install Unbounded and replace Orbit in the SVG of your choice.'),
    'ru': dict(
        guide='Брендбук',
        logo='Логотип и знак',
        word='Начертание', word_p='Ставьте полное название на обложках и баннерах.<br>Вставляйте готовый SVG, чтобы сохранить срезы E<br>и расстояние между буквами.',
        sym='Знак', sym_p='Для вкладок и аватаров<br>используйте три луча<br>с ромбом в центре.',
        space='Отступы и размер', h='H — высота логотипа',
        space_p='Оставляйте вокруг названия не меньше H свободного пространства с каждой стороны.<br>Рекомендуемая ширина от 60 px. Если места меньше, используйте знак от 16 px.',
        palette='Палитра', colors=('Чернила', 'Бумага', 'Ромб'),
        palette_p='На светлом фоне используйте тёмное начертание, на тёмном — светлое.<br>На фотографии выбирайте спокойный участок. При необходимости затемните фон.<br>Сохраняйте персиковый цвет ромба и исходные пропорции знака.',
        type='Шрифты и файлы',
        fonts=('Название движка, заголовки в материалах бренда', 'Заголовки сайта и названия плагинов', 'Основной текст и подписи кнопок', 'Код, размеры и технические подписи'),
        files=('Для сайта и печати. Масштабируйте пропорционально.', 'Для презентаций и соцсетей. Выбирайте файл с запасом по размеру.', 'Для вкладки браузера. Используйте готовую иконку из архива.'),
        plugins='Логотипы плагинов', psym='Знак и название',
        psym_p='Для каталога и панели плагинов.<br>Высота знака — 1,7 H. Оставьте<br>между ним и названием 0,5 H.',
        pfull='Полная версия', pfull_p='Для обложек и README. Выровняйте<br>прописные буквы по высоте. Оставьте<br>по 1 H с обеих сторон от косой черты.',
        plugins_p='H — высота прописной буквы в названии плагина. Вокруг всей композиции оставьте минимум 1 H.<br>Orbit — условное название. Набирайте его шрифтом Unbounded SemiBold, сохраняя регистр.',
        own='Плагин со своим знаком', compat='Свой знак и подпись о совместимости',
        own_p=f'Слева поставьте знак плагина. Справа разместите название и под ним — «{COMPAT}».<br>Выровняйте обе строки по левому краю. Между знаком и текстом оставьте 1 H.<br>Если название длинное, расширьте макет. Сохраняйте пропорции знака и букв.',
        own_b='В ZIP откройте папку Plugins, установите Unbounded и замените Orbit в нужном SVG.'),
}


def word_parts():
    """Width of the wordmark in its units and its paths."""
    svg = (SITE / 'brand/wordmark.svg').read_text(encoding='utf-8')
    width = float(svg.split('viewBox="0 -4 ', 1)[1].split(' ', 1)[0])
    return width, svg.split(f'<g fill="{INK}">', 1)[1].split('</g>', 1)[0]


WIDTH, PATHS = word_parts()
SYMBOL = (SITE / 'favicon.svg').read_text(encoding='utf-8').split('>', 1)[1].rsplit('</svg>', 1)[0]


def wordmark(color, height):
    """The wordmark with an exact cap height, without the margin of the published file."""
    return (f'<svg viewBox="0 0 {WIDTH:g} {CAP}" height="{height}" width="{height * WIDTH / CAP:.2f}">'
            f'<g fill="{color}">{PATHS}</g></svg>')


def symbol(color, height):
    return f'<svg viewBox="-280 -280 560 530" height="{height}">{SYMBOL.replace(INK, color)}</svg>'


def plugin(layout, color):
    """The SVG templates of the pack: name cap height 34 units, one cap height of clear space around."""
    name = (lambda x, y: f'<text id="plugin-name" x="{x:g}" y="{y}" font-family="Unbounded, sans-serif" '
            f'font-weight="600" font-size="48" font-kerning="none">Orbit</text>')
    if layout == 'symbol':
        width = 315.89
        art = f'<g id="symbol" transform="translate(36 4) scale(0.1357142857142857)">{SYMBOL.replace(INK, color)}</g>\n' + name(90, 18)
    elif layout == 'wordmark':
        end = WIDTH * .36
        width = end + 90 + 226     # slash and both gaps, then the sample name with its margins
        art = (f'<g id="wordmark" transform="translate(0 -18) scale(.36)"><g fill="{color}">{PATHS}</g></g>'
               f'<path stroke="{color}" stroke-width="3" d="M{end + 36:g} 21.6l18 -43.2"/>\n' + name(end + 90, 18))
    else:
        width = 333.89
        art = (f'<g id="plugin-icon" transform="translate(36 0) rotate(-35)" stroke="{color}" stroke-width="5" fill="none">'
               f'<ellipse rx="42" ry="18"/><circle r="29"/><circle cx="42" r="7" stroke="none" fill="{color}"/></g>'
               f'<text x="108" y="33" font-family="Arial, sans-serif" font-weight="bold" font-size="15">{COMPAT}</text>\n'
               + name(108, 5))
    return f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="-36 -81 {width:g} 162" fill="{color}">\n{art}\n</svg>'


def page_html(lang, onest, unbounded):
    t, n = TEXT[lang], 0
    face = "@font-face{{font-family:'{}';src:url('{}');font-weight:{}}}"
    faces = face.format('Nemi Display', (SITE / 'brand/fonts/nemi_full-bold.ttf').as_uri(), 700)
    faces += face.format('Unbounded', unbounded.resolve().as_uri(), '200 900')
    for weight in (400, 600):
        for subset, chars in (('latin', 'U+0-3FF,U+2000-20FF'), ('cyrillic', 'U+400-4FF')):
            url = (onest / f'onest-{subset}-{weight}-normal.woff2').resolve().as_uri()
            faces += face.format('Onest', url, weight)[:-1] + f';unicode-range:{chars}}}'
    css = faces + f"""
    @page{{size:960pt 600pt;margin:0}} *{{box-sizing:border-box;margin:0}} svg{{display:block}}
    body{{font:15pt/1.6 Onest;color:{INK};-webkit-print-color-adjust:exact}}
    section{{width:960pt;height:600pt;padding:35pt 48pt;background:{PAPER};break-after:page;overflow:hidden}}
    section:last-child{{break-after:auto}}
    header{{display:flex;justify-content:space-between;align-items:center;padding-bottom:26pt;border-bottom:1pt solid #cfc6ba;font-size:12pt}}
    h1{{font:700 34pt/1.2 'Nemi Display';margin:26pt 0 24pt}} h2{{font:600 19pt/1.3 Onest;margin-bottom:6pt}}
    .row{{display:flex;gap:18pt}} .box{{display:flex;align-items:center;justify-content:center}}
    .ink{{background:{INK};color:{PAPER}}} .sand{{background:{SAND}}} .rule{{border-top:1pt solid #cfc6ba;padding-top:16pt;margin-top:18pt}}
    .sw{{flex:1;height:206pt;padding:22pt;border:1pt solid #d8cfc2;display:flex;flex-direction:column}} .sw b{{font:600 19pt Onest;margin-bottom:auto}}
    .mono{{font-family:'JetBrains Mono'}} .font{{display:flex;align-items:center;height:51pt;border-bottom:1pt solid #cfc6ba}} .font>:first-child{{width:330pt;font-size:21pt}}
    """

    def sheet(title, content):
        nonlocal n
        n += 1
        return (f'<section><header>{wordmark(INK, 16)}<span class="mono">{n + 1:02} / 07</span></header>'
                f'<h1>{title}</h1>{content}</section>')

    cover = (f'<section class="ink" style="display:flex;flex-direction:column;justify-content:space-between;padding:42pt 48pt 48pt">'
             f'<div class="row" style="justify-content:space-between">{symbol(PAPER, 100)}'
             f'<span class="mono" style="color:{DIAMOND}">NEMI / {lang.upper()}</span></div>{wordmark(PAPER, 250)}'
             f'<div class="row" style="justify-content:space-between;align-items:baseline">'
             f'<b style="font:700 28pt \'Nemi Display\'">{t["guide"]}</b><span class="mono" style="color:{DIAMOND}">12 / 2026</span></div></section>')
    logo = sheet(t['logo'], f'<div class="row"><div style="flex:0 0 568pt"><div class="box ink" style="height:222pt;margin-bottom:20pt">'
                 f'{wordmark(PAPER, 120)}</div><h2>{t["word"]}</h2><p>{t["word_p"]}</p></div><div style="flex:1"><div class="box sand" '
                 f'style="height:222pt;margin-bottom:20pt">{symbol(INK, 170)}</div><h2>{t["sym"]}</h2><p>{t["sym_p"]}</p></div></div>')
    h = 92  # px: the cap height on this page
    space = sheet(t['space'], f'<div class="box sand" style="height:252pt;margin-bottom:20pt"><div style="border:1.5px dashed #8a6a50;background:{PAPER};'
                  f'padding:{h}px;position:relative"><div class="box" style="position:absolute;left:0;top:{h}px;width:{h}px;height:{h}px;'
                  f'background:{DIAMOND};font:600 19pt Onest">H</div>{wordmark(INK, h)}</div></div><h2>{t["h"]}</h2><p>{t["space_p"]}</p>')
    swatches = ''
    for name, color, text in zip(t['colors'], (INK, PAPER, DIAMOND), (PAPER, INK, INK)):
        rgb = ' / '.join(str(int(color[i:i + 2], 16)) for i in (1, 3, 5))
        swatches += (f'<div class="sw" style="background:{color};color:{text}"><b>{name}</b><span class="mono">{color}</span>'
                     f'<span class="mono" style="font-size:12pt">RGB {rgb}</span></div>')
    palette = sheet(t['palette'], f'<div class="row" style="margin-bottom:34pt">{swatches}</div><p style="line-height:1.9">{t["palette_p"]}</p>')
    fonts = ''.join(f'<div class="font"><span style="font-family:\'{f}\';font-weight:{w}">{f}</span><span>{p}</span></div>'
                    for f, w, p in zip(('Nemi Display', 'Unbounded', 'Onest', 'JetBrains Mono'), (700, 600, 600, 600), t['fonts']))
    files = ''.join(f'<div style="display:flex;line-height:2.1"><span class="mono" style="width:90pt;color:{DIAMOND};font-weight:600">{f}</span>{p}</div>'
                    for f, p in zip(('SVG', 'PNG', 'ICO'), t['files']))
    kinds = sheet(t['type'], f'{fonts}<div class="ink" style="margin-top:24pt;padding:14pt 24pt">{files}</div>')

    def tile(layout, dark, size):
        svg = plugin(layout, PAPER if dark else INK).replace('<svg ', '<svg style="width:100%;height:100%" ', 1)
        return f'<div class="box {"ink" if dark else "sand"}" style="{size}">{svg}</div>'
    plugins = sheet(t['plugins'], f'<div class="row" style="align-items:center;margin-bottom:14pt">{tile("symbol", True, "width:472pt;height:138pt")}<div><h2>{t["psym"]}</h2><p style="font-size:14pt">{t["psym_p"]}</p></div></div>'
                    f'<div class="row" style="align-items:center">{tile("wordmark", False, "width:472pt;height:138pt")}<div><h2>{t["pfull"]}</h2><p style="font-size:14pt">{t["pfull_p"]}</p></div></div>'
                    f'<p class="rule" style="font-size:14pt">{t["plugins_p"]}</p>')
    own = sheet(t['own'], f'<div class="row" style="margin-bottom:18pt">{tile("independent", True, "flex:1;height:180pt")}{tile("independent", False, "flex:1;height:180pt")}</div>'
                f'<h2>{t["compat"]}</h2><p>{t["own_p"]}</p><p class="rule" style="font-weight:600;padding-top:12pt;margin-top:12pt">{t["own_b"]}</p>')
    return (f'<!doctype html><html lang="{lang}"><meta charset="utf-8"><title>Nemi: {t["guide"]}</title><style>{css}</style>'
            f'<body>{cover}{logo}{space}{palette}{kinds}{plugins}{own}</body></html>')


def png(svg, width):
    script = ("const s=require('sharp');s(require('fs').readFileSync(0),{density:300}).resize({width:+process.argv[1]})"
              ".png().toBuffer().then(b=>process.stdout.write(b)).catch(e=>{console.error(e);process.exitCode=1})")
    return subprocess.run(['node', '-e', script, str(width)], input=svg, stdout=subprocess.PIPE, check=True).stdout


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--unbounded', type=Path, required=True)
    ap.add_argument('--onest', type=Path, required=True)
    ap.add_argument('--chrome', default='google-chrome')
    args = ap.parse_args()
    brand = SITE / 'brand'
    with tempfile.TemporaryDirectory() as tmp:
        for lang in TEXT:
            page = Path(tmp) / f'{lang}.html'
            page.write_text(page_html(lang, args.onest, args.unbounded), encoding='utf-8')
            subprocess.run([args.chrome, '--headless', '--no-sandbox', '--disable-gpu', '--allow-file-access-from-files',
                            '--no-pdf-header-footer', f'--user-data-dir={tmp}/profile',
                            f'--print-to-pdf={brand}/NEMI-{lang.upper()}.pdf', page.as_uri()], check=True, stderr=subprocess.DEVNULL)
    pack = {'wordmark.svg': (brand / 'wordmark.svg').read_bytes(), 'wordmark-light.svg': (brand / 'wordmark-light.svg').read_bytes()}
    for name in ('NEMI-EN.pdf', 'NEMI-RU.pdf'):
        pack[name] = (brand / name).read_bytes()
    pack['symbol.svg'] = (SITE / 'favicon.svg').read_bytes()
    pack['symbol.png'] = png(pack['symbol.svg'], 1024)
    for name in ('wordmark', 'wordmark-light'):
        pack[f'{name}.png'] = png(pack[f'{name}.svg'], round(WIDTH * 4))
    # The icons carry the symbol only, so they are the ones the site already serves.
    for name in ('favicon.ico', 'icon.svg', 'icon-192.png', 'icon-512.png', 'apple-touch-icon.png', 'favicon-32.png'):
        pack[name] = (SITE / name).read_bytes()
    for layout in ('independent', 'symbol', 'wordmark'):
        for surface, color in (('dark', PAPER), ('light', INK)):
            pack[f'Plugins/{layout}-on-{surface}.svg'] = plugin(layout, color).encode()
    pack['Plugins/Font/Unbounded.ttf'] = args.unbounded.read_bytes()
    pack['Plugins/Font/OFL.txt'] = (Path(__file__).parent / 'Unbounded-OFL.txt').read_bytes()
    with zipfile.ZipFile(brand / 'NEMI.zip', 'w', zipfile.ZIP_DEFLATED) as z:
        for name, data in pack.items():
            info = zipfile.ZipInfo(f'NEMI/{name}', date_time=(2026, 12, 27, 0, 0, 0))
            info.compress_type, info.external_attr = zipfile.ZIP_DEFLATED, 0o644 << 16
            z.writestr(info, data)
    print(f'NEMI-EN.pdf, NEMI-RU.pdf and NEMI.zip ({len(pack)} files) in site/brand')


if __name__ == '__main__':
    main()
