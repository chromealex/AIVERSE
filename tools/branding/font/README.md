# Nemi Display

The Nemi typeface. It was drawn from the first wordmark of the engine; the current one
(`tools/branding/logo/wordmark.py`) is set in its Bold capitals. The source is code: every glyph
is built from the wordmark's outlines and rules, for five weights, upright and italic.

| Rule | Value (cap height 100) |
| --- | --- |
| Diagonal angle | 0.48 horizontal per 1 vertical (A, V, M, Д, Л, У, 7, cut bar ends, chevrons) |
| Bold strokes (the wordmark) | stem 27, bar 22, diagonal 31 measured horizontally |
| Free bar ends | cut on the diagonal, the top edge reaching further |
| Rounds | squarish, corner radius about a third of the height, terminals cut horizontally, overshoot 1 |
| x-height / descender | 72 / −26; Cyrillic lowercase is mostly small capitals |
| Figures | tabular (one width), 0 with the diamond of the symbol; dots over i, j, ё are diamonds |

## Weights and styles

| Style | Stem / bar / diagonal | Notes |
| --- | --- | --- |
| Thin 100 | 6.5 / 5.5 / 7.5 | |
| Light 300 | 12.5 / 10.5 / 14.5 | |
| Regular 400 | 19 / 15.5 / 22 | |
| Bold 700 | 27 / 22 / 31 | matches the wordmark |
| Black 900 | 33 / 23.5 / 37 | letters 18% wider so the counters stay open |

Each weight has an italic: the same letters slanted by 10°. Two-storey letters (B, З, 8, а, е) use thinner
middle bars in the heavy weights. S comes from the wordmark and is reweighted with an elliptical pen
(`core.reweight`). Kerning is computed from the outlines (`kerning.py`): every pair of letters and
punctuation is brought to the optical gap of two stems, figures keep their tabular width.

The stemless wordmark E is the stylistic set `ss01` (CSS `font-feature-settings: 'ss01'`); the default E has
a stem so that running text stays readable.

## Files

`build_font.py` writes `site/brand/fonts/<subset>-<style>.ttf` and `.woff2` (6 subsets × 10 styles; `nemi_mono` is the separate family Nemi Mono). The site
builder packs every subset into `site/brand/fonts/<subset>.zip` (all styles, both formats, the licence).

| Subset | Contents |
| --- | --- |
| `nemi_core` | Latin and Russian Cyrillic without accents, figures, symbols: the main file |
| `nemi_lat` | Latin with accents (de, es, fr, pt), figures, symbols, arrows |
| `nemi_cyr` | Cyrillic with Ukrainian and Belarusian letters, figures, symbols, arrows |
| `nemi_digits` | figures, symbols and arrows for counters and timers |
| `nemi_full` | every glyph |
| `nemi_mono` | Nemi Mono: figures, symbols and arrows on one advance (the width of a figure), no kerning |

Japanese, Chinese and Korean are not drawn; use Noto for them.

## Build

```sh
pip install fonttools skia-pathops brotli
python3 tools/branding/font/build_font.py                  # every style into site/brand/fonts
python3 tools/branding/font/build_font.py "$OUT" bold black-italic   # some styles elsewhere
python3 tools/branding/font/proof.py proof.png site/brand/fonts/nemi_full-regular.ttf
python3 tools/branding/font/grid.py site/brand/fonts/nemi_full-bold.ttf grid.png "AaЗз"
```

The build is reproducible (fixed timestamps): run it after changing a glyph and commit the regenerated
files. Pillow proofs do not apply kerning; check spacing in a browser. `tests/site_brandbook.py <built site>`
checks every published file, its names, licence and subset code points, and the ZIPs.

| Module | Contents |
| --- | --- |
| `core.py` | metrics, weights, shared parts (rings, bars, legs), the reweighting pen |
| `caps.py` | capitals, and the structures reused by small-capital Cyrillic lowercase |
| `lower.py` | lowercase |
| `symbols.py` | figures, punctuation, symbols, accents and accented letters |
| `glyphs.py` | the registry: name, code point, builder, side bearings |
| `kerning.py` | automatic kerning |

## Licence

`site/brand/fonts/LICENSE.txt`: Nemi projects, the Nemi site and Nemi materials only. The glyphs
are original; no outline comes from Unbounded, Onest or another font, so no third-party licence applies.
