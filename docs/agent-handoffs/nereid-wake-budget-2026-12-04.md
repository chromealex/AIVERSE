# NEREID adaptive wake probe budget — 2026-12-04

Base 447473b6d0da5d91d2f8fa275d7875b55eb91af2. Branch codex/nereid-wake-budget-dec04; prior CI runs are independent.

Implemented a nested weighted quadrature for the existing mobile optics LOD candidate. 4 taps unchanged; 8→4 from footprint 0.4 to 0.8; 16→8 over that range, then 8→4 from 0.8 to 1.2. Fixed original sample positions, both endpoints, normalized total weight and continuous transitions. Zero weight skips work before projection and texture access; original wake fade to zero by 1.6 retained. Direct contact foam, shore alpha, depth and color capture, Metal and full shader unchanged. No new allocations or uniforms. Far wake approximation can alter RGB; no performance claim or automatic promotion.

New tests: direct GPU probe of production helper across 483 footprint/count combinations (weights, endpoints, continuity and actual nonzero counts), full shader same-optics A/B (near/unmarked/four-tap/faded exact, alpha exact, distant RGB stats). CI registers both tests. Actual verification: source edits only; local build and native tests pending. Physical-device speed and distant quality pending; no merge to main.

Changed: engine/render/{Shaders.h,NereidWakeBudgetShaders.h}, tests/render/{nereid_gles_parity.cpp,nereid_gles_wake_budget.cpp}, CMakeLists.txt, focused CI and runner, docs/nereid/ocean-lod.md, this handoff.

## Executed isolated GPU evidence

A local Python ctypes EGL surfaceless ES3 harness compiled the copied production GLSL helper bodies and the same per-tap output expression, then read 16 RGBA8 pixels for every footprint 0.00–1.60 (step 0.01) at counts 4, 8 and 16. Mesa llvmpipe (LLVM 19.1.7, 256 bits): all 483 combinations PASS (normalized sum within RGBA8 quantization, endpoints retained, adjacent-weight continuity, exact nonzero tap count, no GL error). This is actual software GPU execution of the isolated helper, not compilation of the repository C++ test or full water shader, and not hardware timing. Native CI run 47415145537 was initiated on implementation commit 7a5d9fc933f5a03e0a3024721a41e9a4e43d88b9; this documentation-only follow-up does not alter source or trigger the path-filtered workflow.
