# MACRO Stage 17B2 — rotating view admission and scratch reuse

Branch: `feature/macro-microgeometry-20261130`; observed parent: `e59c410cc2aeb8003df60d6f02e9f1ea9a3d63bf`.
Stage 17A/B1 are retained. TerraWeave remains delegated.

## Delivered
- Renderer-owned bounded 32-participant rotating admission, using stable
  generation identities on the existing per-view CPU histories. Distinct
  PRISMA owners with the same numeric view ID remain distinct.
- Current eligible demand is recorded even with no free scratch. For
  multiple previous consecutive contenders, rotate available stable
  one-job reservations; earlier views cannot consume a later reservation.
  No repeated claim by the same view in a submission. Single-view burst
  remains available. New/absent/gapped views have conservative transition
  behavior; no persistent visibility or GPU completion inference.
- Existing eight-slot scratch pool reuses independently matching exact
  texture groups and sufficient storage buffer capacity. Prefer exact
  ready/partial shapes before eviction. Grow a buffer before freeing
  the completed old handle. Failed attempts retain all surviving handles
  and stay quarantined until actual completion. No same-fence aliasing.
- Per-view grant and scratch reuse/create/release/failure diagnostics.
  Focused CPU and recording-RHI assertions added.

## Changed paths
- `engine/render/MacroScreenTiles.h`
- `engine/render/MacroTileScratchPool.h`
- `engine/render/Renderer3D.h`
- `engine/render/Renderer3D.cpp`
- `tests/render/macro_screen.cpp`
- `tests/render/macro_gpu_screen.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `engine/render/MacroReplayFairness.h`
- `docs/handoffs/macro-stage17b2-view-fairness-scratch-reuse-2026-12-01.md`

## Verification and limitations
Source changes and fixtures authored; full checkout, native compile,
CTest, catalog check/generate, feature audit, live host timing coverage,
real GPU multi-view fairness, throughput and visual tests NOT RUN.
Catalog metadata unchanged. This is per-renderer best-effort scratch
fairness, not equal GPU-time fairness. Current roster is predicted from
the preceding consecutive submission; a missing view may waste a slot
for one submission. Anonymous histories share one identity, registry
overflow defers, multi-view stable work is at most two jobs, and actual
free resources can still prevent an admitted view from encoding.
Buffer reuse retains bounded high-water memory, not lower VRAM.
No terrain files, separate MACRO mesh, ECS gameplay changes or main merge.

## Remaining
Stage 18: full native acceptance and fix failures (Metal/Vulkan, Studio,
fallback, visual stability and performance), including actual host scoped
timing availability and calibration. Local replay stays experimental
opt-in. Do not enable by default or merge on source-only evidence.

```sh
cmake --build /Volumes/KINGSTON/AIVERSE-builds/macro --config Release --target aiverse_macro_screen_tests aiverse_macro_gpu_screen_tests
ctest --test-dir /Volumes/KINGSTON/AIVERSE-builds/macro -C Release -R '^macro_(screen|gpu_screen)$' --output-on-failure
python3 tools/skills/catalog.py check
```
