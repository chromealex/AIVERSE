# MACRO Stage 20N3 — native jitter graph hit provenance

Parent: `9a513b277531555a59bd505c3a48b14a1031dd4e`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20N3 — native jitter graph hit provenance

A separate experimental opt-in `AIVERSE_MACRO_SURFACE_RAY_JITTER_HISTORY=1` requires the existing graph temporal, graph history, point history, canonical PRISMA temporal/receiver and jitter opt-ins. The rigid graph proof pins the actual raster projection and NDC jitter / 2. Require a finite nonzero phase strictly inside 0.499 native texel per axis, the canonical PRISMA-owned phase and projection, a 1:1 native/output extent, no earlier jitter removal/resampling, stable immutable generation and the existing point-mapping eligibility. Exact integer-grid rows remain unjittered. A native jitter point candidate maps only another native jitter proof with the stored prior phase; ordinary and unjittered graph routes cannot map it.

Full graph hits in the dedicated native-centre replay use raw route 4 (U7.w=2), losslessly packed into the existing RGBA16F metadata tag range 193..224. On the native jitter route, the stable output slot and native raster slot share the same index, not the same physical ray. Resolve and store read the same native texel's label and D32 at its centre. Current and prior HDR use integer texel reads for route 4, not bilinear de-jittered colour mixed across graph samples. Other routes retain their existing reconstruction. The current native colour is intentionally not spatially de-jittered for those labelled graph pixels. The point route projects into the actual previous jittered projection and tests one nearest previous native texel; no second phase subtraction, same labelled owner/route, strict two-ULP projected prior D32, Stage 20N2 physical and numerical uncertainty budget, and maximum 0.25 history weight. No relaxation of tolerances and no new textures, passes, UBO size or per-pixel ray tracing. The same 32 x 80-byte array supports at most 16 point candidates after exact/ordinary priority. Camera cut, resize, missing/incompatible phase or history invalidate reuse. This is a conservative near-point heuristic; typical full-amplitude jitter or camera motion can still reject every pixel, and rejected graph pixels can shimmer. It is not complete jitter antialiasing or a true previous-ray reintersection.

`PrismaStats::macroSurfaceRayJitterHistoryMappedSources` counts CPU-admitted jitter point candidates, not GPU-accepted pixels. CPU assertions cover phase identity, disabled/mixed route rejection, exact-grid veto and all compact route-4 tags. The native perspective fixture uses a deliberately tiny 1/256-pixel Halton amplitude, matched second phases across independent warm/cold views, native HDR/D32 equality, exact packed D32/route parity, actual projected prior texel and metric/depth checks for every changed accumulated pixel, nonzero blended count and camera-cut rejection. No assertion here establishes real GPU success or general perspective/jitter acceptance. Native compilation, shader compilation, CTest, Metal/Vulkan, Studio and skill catalog NOT RUN.

## API / compatibility

- `SurfaceRayHistoryProof::nativeJitterGrid`, `jitterUv` retain the actual raster phase. `surfaceRayHistoryGridMatches` validates the grid identity.
- `GraphReceiverMappingContext` carries the current/prior native jitter phase; exact grid matching remains unjittered. `TemporalView::receiverNativeJitterGrid` describes the last stored history and resets with history retirement/cuts.
- Route 4 is private to full native graph replay and its compact history, disjoint from routes 1–3. Existing RHI, material and UBO ABI sizes are unchanged.
- `PrismaStats::macroSurfaceRayJitterHistoryMappedSources` is CPU-only diagnostic.

## Changed paths

- `engine/render/MacroSurfaceRayHistory.h`
- `engine/render/MacroTemporalReceivers.h`
- `engine/render/MacroTileModelShaders.h`
- `engine/render/Renderer3DModels.cpp`
- `engine/render/PrismaMacroReceiverShaders.h`
- `engine/render/Prisma.cpp`
- `engine/render/Prisma.h`
- `tests/render/macro_scene.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20n3-native-jitter-graph-history-2026-12-01.md`

## Verification

Source anchors and JSON structure checked. CPU/native/shader assertions authored but not executed. Required focused tests: macro_scene, macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, macro_renderer_icb_metal, skill_catalog and skill_audit. Require nonzero `PASS native graph jitter history` stored/prior/blended counters on actual GPU. No claim of full-amplitude jitter convergence, visual quality, performance or general motion acceptance. No main merge.

## Next

True previous graph intersection/material-point proof (Stage 20O), then thin/masked/transmitting and LumaWeave. Native acceptance/fixes after feature implementation.
