# NEREID strict Metal acceptance gate — 2026-12-05

Base 3655b1eb8af1bc1cbb3805da67ce3750037b4b79. Candidate codex/nereid-governor-metal-gate-dec05; existing native GLES run 47487373072 on fd50b6e1 still in progress at inspection. Base standalone CI 47487373096 PASS. Do not disturb ongoing native validation.

Acceptance-only changes: Python optional --require-all-dual requires all 22 requested dual frames (11 per direction) with exact reported conservative pair bytes, rejects fallback in strict mode, preserves existing ordinary --require-dual behavior and thresholds. Synthetic fixtures exercise full dual, one missing frame and wrong memory estimate. Native macOS CTest nereid_governor_metal_dual is registered when renderbench/tests are enabled. Focused launcher tools/nereid/validate-metal-governor.sh builds only the necessary executable and runs that CTest; requires explicit mounted BUILD_VOLUME and BUILD_ROOT, preserves logs, does not silently use internal storage. Use existing dedicated Release cache if compatible.

Actual Metal GPU and native candidate build NOT RUN at authoring time. No physical FPS claim: forced capture checks rendering; ordinary evidence run checks measurement admission; no speedup threshold. Candidate standalone workflow enabled. Merged-tree Mac quick gate remains mandatory. No main merge.

Changed: CMakeLists.txt, tests/render/verify_nereid_governor_transition.py, .github/workflows/nereid-governor-policy.yml, docs/features/nereid-ocean-acceptance.json, tools/nereid/validate-metal-governor.sh, docs/agent-handoffs/nereid-governor-metal-gate-2026-12-05.md.
