# LightBake integration · 2026-12-03

Branch `codex/lightbake-dec03`. Merged main `2ce8554e855cffc0cf1b0def4063d0dd15a6e3f9` in `83d11c5bd75b783088b428c270a591799bb4af45`. Kept both registrations in docs/agents/feature-policy.json and both the brand page and workflow filtering in tools/site/build.py. Site stage `3152a4c8707bc5d070a0f2fbfe224c1c0b268a47`.

## Results

- Compiled aiversemcp. The registry audit with the feature manifest found all four tools. A temporary map exercised lightbake_get, lightbake_set, undo, redo, map_save and map_open using the native executable. Both new booleans changed from false to true, reverted and returned true after reopen. No live GUI RPC for starting the full bake was used.
- Mounted the actual LightBakePanel in Chrome with an isolated document and a test bridge. Both checkboxes sent true on Apply. Subtractive disabled daylight. Native Studio Metal separately executed the bake, atlas recovery, activation, off and map-change paths. The clean map capture variant of StudioMetalLightingTests rendered 1280 by 720 frames with no guides. 166115 pixels changed in the blue channel. This is a lighting comparison, not an isolated specular or planet measurement.
- The documentation build produced 729 pages in nine languages. Scanned 843 HTML/search/devlog outputs with no known internal markers. Checked all 720 pages with footers and the nine remaining redirects. The first link-count assertion included SEO and language alternates on the English brand page. Excluding hreflang alternates, tests/site_brandbook.py passed 9 locales, 5 page types, 7 downloads per language, plus the archive. Chrome viewports 390 and 1440 showed a single Russian brand link inside the footer.
- Replayed 178 CPU checks, 48 Metal variants, Studio terrain geometry and the site checks on the site stage. See docs/evidence/lightbake-integration-20261203.json. GLSL desktop and ES pairs and the native Unity exporter were checked in the preceding stage. The merge added only website and metadata files.
- Release openPlane fixture, indirect mode, 8 texels per unit, 128 samples, one thread. Switching directional on added a second 65536-byte page (131072 total). Seven samples after warm-up per setting, interleaved. Timings during the parallel Debug build were 26.137 and 33.328 ms median and are not an isolated comparison. Repeat without the build before drawing timing conclusions.
- No API or save format changes in this stage. Existing maps default both options off. Acceptance covers the documented optional paths. No hardware claims beyond Mac Metal, no proprietary Bakery formats, no end-to-end third-party project, gameplay globe image or GPU-only mesh capture. No automatic release or version bump.
- The previous Pages job 47125412516 was queued during local validation. Next: finish Mac quick, repeat on the final tree, run strict checks, squash, push and verify deployed content.

## Site stage paths

- `docs/devlog/entries/2026-12-03-lighting-directional-bake.json`
- `docs/devlog/media/2026-12-03-lighting-directional-bake/baked.png`
- `docs/devlog/media/2026-12-03-lighting-directional-bake/realtime.png`
- `docs/features/lightbake-extensions.json`
- `site/de/index.html`
- `site/es/index.html`
- `site/fr/index.html`
- `site/index.html`
- `site/ja/index.html`
- `site/ko/index.html`
- `site/pt-BR/index.html`
- `site/ru/index.html`
- `site/zh-CN/index.html`
- `tests/site_brandbook.py`
