# Public site names, 2026-12-25

Branch `feature/aiv20261225_nemi_site` started at `f71005dac740e37f0c8511afdfacd303f6ae12ff`.
Implementation `db5d08cc09ce64cb4b97e8b8ffbcf0ea908d0ac6` updates the public engine name to Nemi Engine and project references to Nemi Space.
The companion SDK change is `047c9c05fc2266a0d21dffe094b07f20b0cfee2f`.

The header, hero and footer use selectable text in the existing display face. The nine locales, public Markdown listed in `site/docs.json`, devlog entries, generated feeds, page titles and demo captions follow the same naming. The site builder can read older prebuilt demo pages and verifies the updated text against the manifest. Binary digests stay unchanged. Repository URLs, technical names, commands, native APIs, save formats, licences, font metadata and downloadable artwork are unchanged.

## Verification

- Python 3.12, `python3 tools/site/build.py feed`, `check`, `build --out "$SITE_OUTPUT"` and `check --site "$SITE_OUTPUT"` succeeded. The build reported 1,404 pages, 351 entries and 741 media files across nine languages. Verified 376 pinned assets across 39 demos, including the HTML versioning round trip.
- `python3 tests/site_brandbook.py "$SITE_OUTPUT"` and `python3 tests/site_web_demos.py WebDemoPublication LiveFeed` passed. The recorded report is `docs/evidence/site-nemi-brand-20261225.json`.
- `node tests/site_live_parity.mjs "$SITE_OUTPUT"` passed in Chrome. Checked headings at 320, 360, 390 and 1440 px. At widths below 380 px the existing homepage gallery has a 340 px minimum track plus page padding. The new name fits.
- The full `python3 tests/site_web_demos.py` run has one existing error. The roadmap entry `accept-engine-release-510` references the absent parent `engine-release-510`. Reproduced on the untouched base. The mobile sky pixel test needs a separate WebGL build and was skipped.
- `git diff --check origin/main HEAD` passed. The first compliance audit requested the changed tool, test and demo paths in the brand manifest. This record supplies the scope and test evidence.

Mac quick on a merged tree and remote CI were NOT RUN. This is a local branch. Integration and publication were deferred by the requester. Review the downloadable brand assets separately when replacement artwork is available.
