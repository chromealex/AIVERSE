# TRANSMUTE · 5.1.0

## 2026-12-20 · Scope and roadmap

Area gameplay/transmute, branch `feature/aiv510_transmute`, base `d6f8d663886469e3dd22133070852e295392a566` on 5.1.0. Stage `f5ab2b213bdce2c85b497ba56715cd903cd8744f` adds the bilingual in-progress item in `docs/devlog/systems.json`, regenerates `docs/devlog/live/site.json` and defines the [six-stage delivery plan](../gameplay/transmute.md). No API, save format or release changes. Keep the 5.1.0 target.

- `python3.12 -B tools/site/build.py feed` regenerated the same 24 files on repeat. A Python comparison found exactly one matching source and feed row. Removing that row reproduced the base systems data.
- `python3.12 -B tools/site/build.py check` checked 320 entries with zero errors. `python3.12 -B tests/site_web_demos.py` passed 11 tests with one skip.
- `git diff --name-status --no-renames origin/5.1.0 HEAD` listed only the three files above. `git diff --check origin/5.1.0 HEAD` passed. `python3.12 -B tools/agents/audit_compliance.py --base origin/5.1.0` initially rejected the stale index after feed regeneration, then reported zero errors on the clean checkout after refreshing the unchanged entries.
- Mac quick NOT RUN for this documentation and site metadata stage. CI and platform checks NOT RUN. No public release or site publication.

Next create the feature manifest, then exercise a typed exchange on real ECS components. No visual or physics integration yet.

## 2026-12-20 · Stage 1 · Native field exchange

Branch `feature/aiv510_transmute`, implementation `94650b38ac0e0682d9c9a781e8a7304842885a2f`. Scope and limits in [the delivery record](transmute-initial.md) and [the manifest](../features/transmute.json). The opt-in `Rule`, `preview` and `exchange` operations in `engine/mechanics/EcsTransmute.h` work on one Real member of an existing component. The host chooses its own field and fixed unit per rule. Both entities must opt in. Rejection, including a stale generation after index reuse, leaves values and change journals untouched. One command runs in the owner's exclusive phase. No scheduled runtime integration, new serialization format or changes to existing saves. API example in [the plan](../gameplay/transmute.md) and composition boundary in [the ECS guide](../ecs-mechanic-composition.md).

Mac arm64 verification on that code:

- `CMakeLists.txt` registers `tests/ecs_transmute_test.cpp`. Configured `cmake -S . -B "$BUILD_ROOT/rel" -DCMAKE_BUILD_TYPE=Release -DAIVERSE_BUILD_TESTS=ON -DAIVERSE_BUILD_CLIENT=OFF -DAIVERSE_BUILD_TOOLS=OFF -DAIVERSE_BUILD_STUDIO_HTML5=OFF -DAIVERSE_BUILD_SERVER=OFF -DAIVERSE_BUILD_HEADLESS=OFF -DAIVERSE_BUILD_STRATA=OFF`. `cmake --build "$BUILD_ROOT/rel" --target aiverse_ecs_transmute_test --parallel 4` succeeded. `ctest --test-dir "$BUILD_ROOT/rel" -R '^ecs_transmute_test$' --output-on-failure` passed 1/1.
- [Recorded commands and SHA](../evidence/transmute-stage1.json), [log](../evidence/transmute-stage1.log.txt). Clang C++20 with warnings as errors and NDEBUG passed in both numeric modes. AddressSanitizer and UndefinedBehaviorSanitizer passed in deterministic mode. Both ordinary and copy-on-write snapshots exercised.
- `python3.12 -B tools/layers/check_layers.py` found zero inversions. `python3.12 -B tools/genre/check_registry.py` reported 49 existing areas. `python3.12 -B tools/agents/check_feature.py docs/features/transmute.json` and `python3.12 -B tools/agents/audit_compliance.py --base origin/5.1.0 --allow-partial` reported zero errors. These checks cover structure only.
- Mac quick, full host matches, gameplay networking, persistence, Studio, GPU backends, other platforms and CI NOT RUN. No release readiness claimed. No remote push.

Next implement conservative quantity transfer with capacity and overflow checks. Deduplicate commands before introducing network transport. Keep the existing mechanic state on the owning components and exercise the action through two actual hosts before release.
