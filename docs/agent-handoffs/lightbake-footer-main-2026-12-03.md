# Footer and main acceptance · 2026-12-03

Branch `codex/lightbake-dec03`. Merged release number in cbd5ade3d10b9a16f742c6c22365a4af712dcf72. Footer stage fc0f137f7c314bc6b2b9e2246152322983346dc1. Preserved release notes from 21450a5813a75d4f1fd77c029a2c3b97163f364b in tested head **27fc4ccdcb6a9057c3706a01abd2de46853e84ca**.

The brand link appears in the Engine column on home pages and Site on inner pages. No header or Community link. First site build after the version update caught a missing roadmap date. The date from the release commit agrees with the later upstream correction.

- Mac ./run-tests.sh --quick --jobs 18 --ctest-jobs 5 on the combined head passed configure, build and CTest. 593 registered, 587 passed, 0 failed, 6 skipped. CTest took 1065.66 seconds. The two preceding runs also passed. Skips were museum_range_assets, material_technique_frame, model_triplanar_frame, prisma_compositor_metal, quake3_bsp_frame and lens_metal_frame. No skip counted as a pass.
- tools/site/build.py check and full build passed after release sync. 111 entries, 729 pages including nine redirects. Checked 843 public HTML and index files, all 720 footers, all language downloads, and tools/readme/check.py (nine README files). Focused replay log in docs/evidence/lightbake-footer-20261203.log.txt. Registry audit on the rebuilt aiversemcp passed.
- Repeated the single-thread openPlane timing before CTest, using 7 samples per variant after warm-up. Median 23.883 ms off and 25.048 ms on. These small-scene timings do not predict frame cost.
- No interface or save changes in the footer stage. For the next 3.3.0 notes mention optional directional lightmaps, daylight scaling, static geometry and Full HDR colour import. Existing version 1 data loads. Limitations recorded in the guides and preceding handoffs. Next action is a single squash onto the tested main base followed by site publication and live verification.

## Footer stage files

- `docs/devlog/systems.json`
- `docs/features/lightbake-extensions.json`
- `site/_layout.html`
- `site/de/devlog.html`
- `site/de/index.html`
- `site/devlog.html`
- `site/es/devlog.html`
- `site/es/index.html`
- `site/fr/devlog.html`
- `site/fr/index.html`
- `site/index.html`
- `site/ja/devlog.html`
- `site/ja/index.html`
- `site/ko/devlog.html`
- `site/ko/index.html`
- `site/pt-BR/devlog.html`
- `site/pt-BR/index.html`
- `site/ru/devlog.html`
- `site/ru/index.html`
- `site/zh-CN/devlog.html`
- `site/zh-CN/index.html`
- `tests/site_brandbook.py`
