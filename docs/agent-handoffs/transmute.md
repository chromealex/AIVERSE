# TRANSMUTE · 5.1.0

## 2026-12-20 · Scope and roadmap

Area gameplay/transmute, branch `feature/aiv510_transmute`, base `d6f8d663886469e3dd22133070852e295392a566` on 5.1.0. Stage `f5ab2b213bdce2c85b497ba56715cd903cd8744f` adds the bilingual in-progress item in `docs/devlog/systems.json`, regenerates `docs/devlog/live/site.json` and defines the [six-stage delivery plan](../gameplay/transmute.md). No API, save format or release changes. Keep the 5.1.0 target.

- `python3.12 -B tools/site/build.py feed` regenerated the same 24 files on repeat. A Python comparison found exactly one matching source and feed row. Removing that row reproduced the base systems data.
- `python3.12 -B tools/site/build.py check` checked 320 entries with zero errors. `python3.12 -B tests/site_web_demos.py` passed 11 tests with one skip.
- `git diff --name-status --no-renames origin/5.1.0 HEAD` listed only the three files above. `git diff --check origin/5.1.0 HEAD` passed. `python3.12 -B tools/agents/audit_compliance.py --base origin/5.1.0` initially rejected the stale index after feed regeneration, then reported zero errors on the clean checkout after refreshing the unchanged entries.
- Mac quick NOT RUN for this documentation and site metadata stage. CI and platform checks NOT RUN. No public release or site publication.

Next create the feature manifest, then exercise a typed exchange on real ECS components. No visual or physics integration yet.
