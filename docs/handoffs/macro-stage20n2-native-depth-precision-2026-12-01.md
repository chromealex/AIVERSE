# MACRO Stage 20N2 — native depth precision and moving perspective

Parent: `852514c48943f3bb2a12f7a2352c2a8428de4ebb`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20N2 — native point depth precision and moving perspective fixture

The previous point-history coordinate-magnitude reserve could underestimate cancellation in the inverse view projection. For all six homogeneous reconstructions (the two actual native hits and both endpoints of each +/-2 ULP depth interval), accumulate absolute intermediate products per component, reserve a bounded relative error in W before division, and add an Euclidean precision margin to the metric separation. The CPU reference and shared GLSL/MSL helper use the same formula. Nonfinite, nonpositive W or inadequate precision reject point history. This is a conservative engineering reserve, not a rigorous bound on arbitrary ill-conditioned matrix inversion or driver arithmetic. Exact grid history, ordinary history, strict two-ULP projected prior D32, nearest prior texel, route and owner checks remain unchanged. No new allocation, shader ABI or ray traversal.

The standard orthographic projection uses near=-200 m and far=1000 m. On a near-zero sub-millimetre chart, both D32 uncertainty and inverse-projection cancellation can exceed the physical point limit. Do not expect positive approximate accumulation from that fixture. Stage 20N2 replaces that false expectation with an explicit rejection oracle and adds a genuine perspective camera at 10 mm distance with near=4 mm, far=40 mm, same framing and independently translated eye. The native fixture checks full hits, warm/cold native HDR/D32 equality, projected prior texel and strict D32/metric agreement for every changed history pixel; the perspective case requires nonzero accumulated pixels with changed native D32. Readback orientation follows the backend render-target flip flag. The camera API and default orthographic projection are unchanged. CPU assertions cover both clip conventions, wide-range cancellation rejection and narrow perspective precision. Native acceptance remains unrun; the new assertion is not evidence that perspective accumulation already passes on Metal/Vulkan.

## API / compatibility

- `surfaceRayPointUnproject(..., float* reserve=nullptr)` optionally reports reconstruction precision reserve; existing callers remain source-compatible.
- `surfaceRayHistoryPointMatch` adds all six reserves; point-history opt-in and tolerance unchanged.
- GPU point helper returns a negative W sentinel on failure, otherwise W is the reserve; this is private shader state, not the receiver ABI.

## Changed paths

- `engine/render/MacroSurfaceRayHistory.h`
- `engine/render/PrismaMacroReceiverShaders.h`
- `tests/render/macro_scene.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20n2-native-depth-precision-2026-12-01.md`

## Verification

Source anchors and JSON structure checked. CPU/native/shader assertions authored, not executed. Required focused tests: macro_scene, macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, macro_renderer_icb_metal, skill_catalog and skill_audit. Require wide ortho eligible=0 blended=0 and perspective positive eligible/blended/changedDepth counters. Real GPU, compilation, Studio and catalog not run. No main merge.

## Next

Native acceptance and fixes. Jitter needs actual sample-grid provenance and a previous-hit certificate; true previous graph reintersection is still open, as are thin/masked/transmitting surfaces and LumaWeave.
