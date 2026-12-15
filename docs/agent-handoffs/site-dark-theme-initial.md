# Website appearance, 2026-12-15

Build / website, branch `feature/aiv20261215_site_dark_theme` from 545f42b40731f2a9ccc3a00dd937facccb9950b7.
Use the shared header and palette for static and generated pages across nine languages.
Verify system changes, saved overrides, unavailable storage, readable controls and mobile layout.
No changes to native APIs, games or saves. Tests pending implementation.

## Planning

58a474392b7687e94f488de107870718282f1bbc added the build roadmap item, live feed,
policy mapping, ownership row and pending feature manifest. Ran
`python3 tools/site/build.py feed` then `python3 tools/site/build.py check`
on the staged content, 287 entries, zero errors. CI and browser checks NOT RUN
at planning time. Next implement the shared header and theme.

## 2026-12-15 implementation

4e55f24a19f889dcc6d398ede478e1b7a0d39b25 adds site/theme.js, site/_layout.html,
site/style.css, all nine site/i18n dictionaries and tools/site/build.py injection.
Tests are in tests/site_web_demos.py and tests/site_live_parity.mjs. See docs/devlog/README.md
for the browser-only choice. No API, save format, simulation or demo runtime changes.
Precommit `python3 tests/site_web_demos.py` passed 9 tests. `python3 tools/site/build.py check`
passed with 287 entries. `python3 tools/site/build.py build --out "$BUILD_ROOT/preview"`
built 1386 pages in nine locales. Early screenshots used a missing stylesheet and an older
generator during the build. Discarded those captures. A browser check during generation
timed out waiting for dark mode. With the localized pages present, both checks passed
using `ONLY=theme node tests/site_live_parity.mjs "$BUILD_ROOT/preview"` with cached
Chromium. Adjusted search placeholder contrast and tablet navigation after inspection.
CI and merged-tree Mac quick NOT RUN at this stage. Next include captures and run
the full site suite against the rebuilt pages before integration.
