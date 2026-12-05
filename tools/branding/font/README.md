# AIVERSE Display

The AIVERSE typeface, drawn from the wordmark (`site/brand/wordmark.svg`). The source is code: `glyphs.py`
builds every glyph from the wordmark's own outlines (A, I, V, R, S and the stemless E) and its rules.

| Rule | Value (cap height 100) |
| --- | --- |
| Diagonal angle | 0.48 horizontal per 1 vertical (A, V, M, Д, Л, У, 7 and every cut bar end) |
| Stem / bar / diagonal | 27 / 22 / 31 measured horizontally |
| Free bar ends | cut on the diagonal, the top edge reaching further |
| Rounds | squarish, corner radius about a third of the height, terminals cut horizontally |
| Figures | tabular (one width), 0 with the diamond of the symbol |

Current scope: Display Bold, Latin and Cyrillic capitals, figures, `. , : - !`. Lowercase code points map
to the capitals. The stemless wordmark E is the stylistic set `ss01` (CSS `font-feature-settings: 'ss01'`);
the default E has a stem so that running text stays readable. Japanese, Chinese and Korean are not drawn;
use Noto for them.

## Build

```sh
pip install fonttools skia-pathops brotli
python3 tools/branding/font/build_font.py          # writes site/brand/fonts/*.ttf and *.woff2
python3 tools/branding/font/proof.py site/brand/fonts/aiverse_full-display-bold.ttf proof.png
python3 tools/branding/font/grid.py site/brand/fonts/aiverse_full-display-bold.ttf grid.png "ABC"
```

The build is reproducible: run it after changing `glyphs.py` and commit the regenerated files.
`tests/site_brandbook.py <built site>` checks that the published files carry the name, licence and
the code points of their subset.

## Files

| File | Contents |
| --- | --- |
| `aiverse_core` | Latin and Cyrillic: the main file for the engine UI and the site |
| `aiverse_lat` | Latin, figures, punctuation |
| `aiverse_cyr` | Cyrillic, figures, punctuation |
| `aiverse_digits` | figures and punctuation for counters and timers |
| `aiverse_full` | every glyph (grows with Greek, symbols and lowercase) |

## Licence

`site/brand/fonts/LICENSE.txt`: AIVERSE projects, the AIVERSE site and AIVERSE materials only. The glyphs
are original; no outline comes from Unbounded, Onest or another font, so no third-party licence applies.
