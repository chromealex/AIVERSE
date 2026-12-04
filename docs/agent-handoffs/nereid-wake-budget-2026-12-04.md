# NEREID adaptive wake probe budget — 2026-12-04

Base 447473b6d0da5d91d2f8fa275d7875b55eb91af2. Branch codex/nereid-wake-budget-dec04; prior CI runs are independent.

Implemented a nested weighted quadrature for the existing mobile optics LOD candidate. 4 taps unchanged; 8→4 from footprint 0.4 to 0.8; 16→8 over that range, then 8→4 from 0.8 to 1.2. Fixed original sample positions, both endpoints, normalized total weight and continuous transitions. Zero weight skips work before projection and texture access; original wake fade to zero by 1.6 retained. Direct contact foam, shore alpha, depth and color capture, Metal and full shader unchanged. No new allocations or uniforms. Far wake approximation can alter RGB; no performance claim or automatic promotion.

New tests: direct GPU probe of production helper across 483 footprint/count combinations (weights, endpoints, continuity and actual nonzero counts), full shader same-optics A/B (near/unmarked/four-tap/faded exact, alpha exact, distant RGB stats). CI registers both tests. Actual verification: source edits only; local build and native tests pending. Physical-device speed and distant quality pending; no merge to main.

Changed: engine/render/{Shaders.h,NereidWakeBudgetShaders.h}, tests/render/{nereid_gles_parity.cpp,nereid_gles_wake_budget.cpp}, CMakeLists.txt, focused CI and runner, docs/nereid/ocean-lod.md, this handoff.
