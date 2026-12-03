# MACRO Stage 20M — material-local translated graph ray grids

Parent: `89e6c11d6621cc67dae9c0828a11f7868bbf9bfe`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20M — material-local translated graph ray grids

The existing opt-in Stage 20L labelled graph history now admits a rigid receiver translated by whole native orthographic pixels (including combined camera/receiver translation), with unchanged world 3x3 basis, linear view-projection coefficients, world ray direction and exact clip Z/W. Compute the previous-minus-current local clip translation in double from the separate world and view-projection coefficients; do not round a composed matrix and hide a depth change. Perspective remains current-only for independent camera/object movement; exact camera/receiver co-translation may map the identical local eye and all four unchanged local clip rows to the same pixel. No subpixel or jitter accumulation, rotation, scale, depth change, resampling, or arbitrary previous-view intersection.

The immutable generation, actual vertex/index buffers, first index, exact selected index count, base vertex, source revisions, owner and full-hit route remain mandatory. The same 80-byte mapping row and compact route 3 are reused. The GPU still accepts only one corresponding previous native texel with the same labelled owner/route and D32 agreement within two ULPs. No texture, shader ABI, persistent allocation or additional ray traversal. Ordinary receiver mapping is unchanged. Double CPU arithmetic is a conservative certificate, not a guarantee of driver rounding or visual equivalence; failed comparisons stay current-only.

CPU assertions cover integer receiver motion, camera compensation, exact perspective co-translation, subpixel/rotation/depth/extent/range rejection and changed eye/clip rejection. The native orthographic fixture compares warm/cold current HDR/D32, verifies the prior shifted full-hit pixel and strict depth for every changed history colour, and requires nonzero accumulated pixels; subpixel motion must reject. Native perspective co-translation is not tested yet. Full compile, native shader/GPU/CTest, Studio and skill catalog NOT RUN.

## API and ownership

- `SurfaceRayHistoryProof::indexCount` captures the actual selected triangle range; nonzero multiple of three, exact equality across frames.
- `surfaceRayHistoryPixelShift` keeps the public signature and existing experimental history opt-in. The shift is previous native pixel minus current native pixel. Only translations with unchanged material-local physical rays are admitted.
- `buildReceiverMotionMappings` retains the generic graph veto and existing labelled mapping; no RHI or shader change.

## Changed paths

- `engine/render/MacroSurfaceRayHistory.h`
- `engine/render/MacroTemporalReceivers.h`
- `engine/render/Renderer3DModels.cpp`
- `tests/render/macro_scene.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20m-material-local-ray-grid-history-2026-12-01.md`

## Verification

Source anchors and JSON structure checked during authoring; CPU/native assertions added, not executed. Run macro_scene, macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan and macro_renderer_icb_metal, plus skill catalog and audit. Physical GPU must report `PASS direct graph translated history` with nonzero blended pixels. Native perspective co-translation still requires its own fixture. No main merge.

## Next

Implement a bounded previous-view material-point/reintersection certificate before broadening history to subpixel or independently moving perspective rays. Thin/masked/transmitting surfaces and LumaWeave remain open.
