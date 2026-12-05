# NEREID ripple spatial index — 2026-12-04

Base c4ad2d7ea8a4978034deab05be5b1450c583bb81, branch codex/nereid-ripple-index-dec04.

Implemented lazy deterministic body-keyed interval broad phase for tiled ripple selection with conservative AABB and prefix maximum X, exact existing annular narrow phase and stable top-K partial sort. Default packet limit remains 16; host may explicitly choose 1–16 via setShaderPacketBudget. Fixed-size GPU uniform ABI is unchanged, so this caps active events, not uniform byte traffic. Small sets (<16) and invalid index inputs fall back to exhaustive query. All mutation routes invalidate cache. No simulation/ECS dependencies added. Per-scene draw telemetry exposed in renderbench. Index preserves existing 2.5m support and does not expand it for prior experimental Gaussian LOD; a camera-aware support policy requires separate quality acceptance.

Added pure index CTest for 5538 far-world body/rectangle queries against exhaustive reference, long intervals, inclusive boundaries and invalid/empty fallback. Existing native review test extended with real event packets, indexed vs exhaustive exact compare after ingest, advance, wind, limit change, clear; explicit 4-slot budget. CI runner builds and executes both. Actual validation: source inspection and commit only; full build/CTest and performance pending. No new GPU approvals or main merge.

Changed paths: engine/world/{NereidRippleIndex.h,NereidRipples.h,NereidWaterScene.h}, apps/renderbench/Bench.h, tests/{render/nereid_ripple_index.cpp,ecs_nereid_review_fixes_test.cpp}, CMakeLists.txt, CI/runner, ocean-lod documentation and this handoff.
