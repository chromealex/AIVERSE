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
