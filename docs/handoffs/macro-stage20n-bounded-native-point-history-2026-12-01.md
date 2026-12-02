# MACRO Stage 20N — bounded previous native graph-hit point history

Parent: `f91a1881f290214bba1f91e84f6407f933a8b3d3`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20N — bounded previous native graph-hit point history

A separate experimental opt-in `AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY=1` (requires Stage 20L graph history, canonical temporal and receiver opt-ins) permits approximate near-point history for independently moving rigid cameras/objects, including subpixel motion and perspective. It is not continuous previous-view graph reintersection. Exact grid and ordinary rows keep priority. A point row occupies two adjacent slots within the existing 32 x 80-byte uniform array: negative prior high word stores the metric tolerance, the zero-owner second slot stores the inverse mapped projection. No increased UBO, texture, pass, or per-pixel ray trace. At most 16 point sources, fewer when exact/ordinary rows are present.

Require the same immutable graph generation, actual selected index range, minimum graph morphology scale, stable keys/revisions, rigid poses, projection kind, depth convention and native dimensions, checked invertible projections and no jitter/resampling. Reconstruct the current actual hit, project to the previous native grid, select one nearest texel, and require previous labelled full hit and matched owner, D32 within two ULPs of projected depth, and 3D metric separation including both +/-2 ULP uncertainty intervals and a coordinate-magnitude precision reserve of no more than min(50 micrometres, minimum feature/64). The prior inverse transforms that hit into current world coordinates. No bilinear previous graph sampling. Approximate history weight capped at 0.25; exact grid unchanged. This is a conservative near-point heuristic, not exact material identity or a proven error bound for every driver/matrix rounding case. Visibility, discontinuities, poor depth precision or failed matrix checks may discard all pixels. No broad depth threshold. Jitter remains rejected.

`PrismaStats::macroSurfaceRayPointHistoryMappedSources` counts CPU point candidates only, not GPU-accepted pixels. CPU assertions cover priority, saturation, perspective mapping, singular projection and metric/quantization rejection. Native small-subpixel orthographic test authors warm/cold native HDR/D32 equality and real full-hit/metric-checked accumulated colour. Arbitrary perspective acceptance, jitter, thin/masked/transmitting and LumaWeave remain open. No native compile, shader compiler, GPU, CTest, Studio or catalog run.

## Changed paths

- `engine/render/MacroSurfaceRayHistory.h`
- `engine/render/MacroTemporalReceivers.h`
- `engine/render/PrismaMacroReceiverShaders.h`
- `engine/render/Renderer3DModels.cpp`
- `engine/render/Prisma.cpp`
- `engine/render/Prisma.h`
- `tests/render/macro_scene.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20n-bounded-native-point-history-2026-12-01.md`

## Verification

Source anchors and JSON structure checked during authoring. CPU/native assertions added, not run. Run macro_scene, macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, macro_renderer_icb_metal, skill_catalog and skill_audit. Native must report `PASS bounded graph point history` with nonzero blended pixels. Native perspective/jitter acceptance and visual quality/performance are NOT established. No main merge.

## Next

Real device compile and acceptance/fixes. True prior-view graph reintersection for larger changes or jitter requires extra per-hit provenance and bounded workload; do not broaden depth tolerance. Continue thin/masked/transmitting and LumaWeave.
