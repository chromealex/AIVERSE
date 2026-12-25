# Public site routes

Branch `feature/aiv20261225_site_routes` started at `55e39535e34634fef96fd1129301dfa9d1454e1d`.
Implementation `9a9dccf0e94abb5ecea2817bd8b47e14b5fe1cd6`.

The nine site languages now use extensionless navigation. Every devlog article has a static page
with its own localized title, heading, canonical URL, language links, media and breadcrumbs.
System diaries, the gallery, search and live updates use the same paths. Removed the old blog and
English redirect pages. The demo player retains the arguments needed to launch specific scenes.

The readiness check required a mapping to the build roadmap. The updated roadmap and feed
were verified at commit 09012f3f7a1794d39b07f2f256bc14b758e6e988. The original test report
for the implementation precedes that feed change.

## Verification

- `python3 tools/site/build.py feed` regenerated the feeds after fixing four links stored in entries.
- `python3 tools/site/build.py build --out "$SITE_OUTPUT"` and `check --site "$SITE_OUTPUT"` passed.
  The partial clone needed the published demo files from gh-pages for the first build.
- `python3 tests/site_routes.py "$SITE_OUTPUT"` checked 4,554 pages including 3,159 localized article pages.
  Brandbook checks and 11 targeted Python tests passed. See `docs/evidence/site-routes-20261225-final.json`.
- `node tests/site_live_parity.mjs "$SITE_OUTPUT"` passed in Chrome. The first run compared the updated
  feeds against the earlier build. Rebuilding with the matching feeds resolved both parity failures.
  Covered article clicks, reload, language switching, nested docs search, mobile theme and live rendering.
- `git diff --check origin/main HEAD` passed. Mac quick NOT RUN. The external build volume was unavailable.
  The change affects the website only. The existing Site workflow publishes from main after integration.
