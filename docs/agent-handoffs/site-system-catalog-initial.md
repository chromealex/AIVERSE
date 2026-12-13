# Site system catalog – 2026-12-13

Branch feature/aiv20261213_site_systems, site owner (build). Intake 9ee38678757bb5b33d8e294c95a2ea2c459f70b4 from main 6f519a770c018b482279fd8c9a1df5469202e590.

Scope: tools/site, site, docs/devlog. Expand the public directory from 11 flagship and 18 core pages using existing engine documentation, published media and demos. Keep roadmap ownership and bookmarked posts. No engine, API or save changes. Manifest docs/features/site-system-catalog.json and policy mapping registered. Baseline python3 tools/site/build.py check: 253 entries, 0 errors. Regenerated the feed. Implementation and Mac quick NOT RUN at intake. Next: build and check all locales.

## Directory and diaries

Implementation ec312319e7ad7162963618e3fbbdbbcaa00e6e72. The registry in docs/devlog/systems.json gives 64 pages including the existing render topic, 11 featured and 53 grouped. tools/site/build.py and render.py generate topic jumps, diary links and localized pages. site/index.html and eight translations, site/i18n, site/style.css, site/devlog.js and site/live.js share the catalog. See docs/devlog/README.md. Older posts keep their original URLs. Fixed one UI maintenance item filed as an unnamed feature card by moving it to the UI roadmap without changing status.

Before commit, python3 tools/site/build.py check returned 253 entries and 0 errors. python3 tests/site_web_demos.py passed 7 tests. First local build passed the built site check. Inspected Chromium at 1360 and 390 CSS pixels. Adjusted sticky header clearance and added the featured count. Full refresh and unfiltered Mac quick (Debug without symbols) started on ec312319e7, results pending. No CI run yet. Next align the public roadmap display with the catalog while retaining the existing policy IDs, then verify the final tree.

## Roadmap projection and website capture

41430400c0c24f6a313c98917bf437e38664f272 adds the displaySystem projection in tools/site/{build,render}.py, docs/devlog/README.md, systems.json, live/site.json and the daily chunk. The new build-system-directory post uses the actual Chromium directory screenshot. No changes to the engine, policy owners or release dates. Existing UI sprite links preserved.
The earlier preliminary Mac build was interrupted at 17% (exit 143, tests NOT RUN) to rebuild this combined version with 20 jobs. The earlier Chromium parity suite passed 39 cases. On 41430400c0, python3 tests/site_web_demos.py passed 8 cases. python3 tools/site/build.py check --site "$SITE_BUILD" passed with 254 entries. Across nine languages 576 system pages had 37,071 local references, all present. All 618 roadmap records retained, 58 groups. New browser test in tests/site_live_parity.mjs counted 0 instead of 1 after the diary click. The post exists in the HTML. A separate trace waiting for DOMContentLoaded saw 1 blog post and 1 filtered live post. Next wait for the diary element explicitly and rerun. Private path scan clean on the diff, generated text, images and zip members.

## Browser synchronization

3f406fe97a746801cd085347f83c1d81ffbe9e1e changes tests/site_live_parity.mjs only. Waiting for the first diary item before counting it succeeded three consecutive times with ONLY='related posts' node tests/site_live_parity.mjs "$SITE_BUILD" in Chromium. Initial eight Python checks for 41430400c0 are in docs/evidence/site-directory-1213.json. Next record fresh evidence for the entire scope, finish Mac quick on the final tree, then check Site and Pages.
