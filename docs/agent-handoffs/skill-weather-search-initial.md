# Weather skill discovery (#443)

## 2026-12-16 · Plan

Branch `feature/aiv443_weather_search` starts at `1bd874ccf6fba6be38d0b3322132cb2d87fb186d`.
The agents area owns this correction in `tools/skills/intents.json` and
`tests/skills/catalog_test.py`. No runtime or public API changes.

On the base, `python3 tools/skills/catalog.py check` validated 339 skills and
26 intents. For “want rain and snow and wind rolling through, changing things
in the world over time”, catalog.search ranked PHYSIS 13th. The CLI returns
12 results and plan reported no unambiguous match.

Use the shared glossary to return PHYSIS first in English and Russian and
exercise intent, search and plan. Keep presentation and unsupported service
requests out of the new intent. Regression tests pending.

## 2026-12-16 · Regression coverage and delivery

- Plan commit `21af590fd38ec12296e7c886b40ef7c04777bc83` added the agents roadmap
  in `docs/devlog/systems.json`, regenerated `docs/devlog/live/site.json`,
  registered `docs/agents/feature-policy.json` and started the feature manifest.
- Tested commit `24d2de51ca403682eabcc08b456dad67bb2dbf3c` adds one glossary entry
  in `tools/skills/intents.json` and extends `tests/skills/catalog_test.py`.
  No score, cutoff, recipe, native API, MCP schema or save format changed.
  The new phrases describe weather simulation. Visual showers and gusts can
  still use the presentation timeline. Prefix matching remains heuristic.
- The new assertion failed on the reported phrase before the glossary edit.
  `python3 tools/agents/evidence.py --id skill-weather-search-443 -- python3 tests/skills/catalog_test.py`
  then passed on the clean implementation commit. All nine positive requests
  select PHYSIS first with only that root in plan. Three negatives avoid the
  new intent. See `docs/evidence/skill-weather-search-443.json` and its log.
- On macOS, `cmake -S tests/meta -B "$BUILD_ROOT/aiv443-weather-search" -DCMAKE_BUILD_TYPE=Debug`
  followed by `./run-tests.sh --no-build --build-dir "$BUILD_ROOT/aiv443-weather-search" --filter "^skill_(catalog|routing)$"`
  passed 2/2. Summary and logs remain in the build tree under test-reports.
  `python3 tools/skills/catalog.py check` validated 339 skills and 27 intents.
  `python3 tools/skills/audit.py --strict` returned zero errors and warnings.
  `python3 tools/site/build.py check` checked 293 entries with zero errors.
- NOT RUN here: full private corpus (unavailable), live Studio/MCP, native
  rendering, Android and web (no runtime changes). CI pending PR creation.
  Next, review the change and run the merged-tree Mac quick gate before
  squash. Keep #443 open for the wider discovery work. For 5.0.0, note the
  improved discovery of weather simulation in Russian and English.

### Pre-push checks

At `e12517142a07ac21c53f6f842230fd269232efe2`,
`python3 tools/agents/check_feature.py docs/features/skill-weather-search.json --ready`
and `python3 tools/agents/audit_compliance.py --base origin/main` both reported
210 errors. Compared the complete error multiset with feature_policy.readiness_errors
using the base policy, roadmap and skill catalog from Git and the unchanged base
manifests. All 210 were present on the base, with zero additions or removals.
208 completed roadmap entries have pending checks and two mappings are duplicated
(inputflow/xr-ar and render/rt-shading-complete). The new manifest passed individual
validation including provenance. The audit with `--allow-partial` passed. Strict
repository readiness remains blocked. No unrelated policy entries were changed.
