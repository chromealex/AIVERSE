# MACRO Stage 20K — continuous chart presentation transition

Parent: `c943864a63377d41c6d6d194f97881b97a87a6fe`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20K — continuous same-chart baked/graph presentation transition

The experimental native graph PSO now has a deterministic continuous transition based on the calibrated physical footprint and front-facing chart angle. The CPU admission still uses a conservative projected upper bound at 0.5 feature pixels; the actual shader blends at 1..3 resolved pixels of the largest contributing morphology and cosine 0.6..0.8. A positive constant far closure ignores the footprint factor, retaining its angle transition. The precision floor includes the possible ray excursion. No camera history, dither seed, geometry/texture/instance/uniform allocation, or new authored material setting.

The shader injector reuses the validated height-kernel chart-frame preamble and preserves the baked implementation. At zero weight evaluate only baked height; at weight one evaluate only the graph hit or certified miss. In the overlap, blend two certified positive-ray endpoints (a miss is the original source position) in position and UV along the same original camera ray, then reproject the blended position for depth. Blend the mapped PBR normal at that UV with the analytical normal, with exact endpoint handling and a finite/degenerate normalization guard. Interpolate the per-hit gradient footprint; never rotate a mapped slope twice. Invalid, near-contact or indeterminate graph results use the ordinary baked path, and a partial transition with an incomplete baked trace does not publish an uncertain blended result. Existing ray and height traversal limits remain; the overlap may evaluate both kernels (the existing fallback already could). Source specialization ABI increments to 2; the exact same specialized source is used by direct/instanced/MDI/ICB and selected STRATA replay.

This is a presentation approximation, not an exact intersection of an interpolated physical height field, not geometry geomorphing between distinct simplified STRATA meshes, and not a guarantee of invisible switching when the solver becomes uncertain, the material changes, or a hard budget/PSO/receiver admission fails. Graph temporal receivers remain current-only. Existing MACRO1 colour and baked-height filters are unchanged. No promise of a measured GPU speedup.

Authored CPU checks for continuous/monotonic footprint and angle weights, exact endpoint distances, positive baseline, and shader specialization/anchor checks. Native fixture compares actual HDR/D32 at matched physical zoom poses, including the zero-weight baked endpoint inside CPU admission and outside admission, and checks original source coverage/positive depth through the overlap. Native build, shader compilation, physical GPU/CTest/Studio/catalog NOT RUN.

## Native API

- `MacroSurfaceRayTransition.h`: shared physical threshold constants and CPU reference weight/distance.
- `SurfaceRayProgram::farPositive()` and `presentationBlendWeight(footprint,cosine)`: deterministic scale/angle policy; not GPU visibility.
- Source-specialization ABI revision 2; `macroTraceBakedHeight`, `macroTraceSurfaceGraph` and the presentation `macroTraceHeight` wrapper retain existing sampler/instance/depth ABI.

## Changed paths

- `engine/render/MacroSurfaceRayProgram.h`
- `engine/render/MacroSurfaceRayGpu.h`
- `engine/render/MacroSurfaceRayModelShaders.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `engine/render/MacroSurfaceRayTransition.h`
- `docs/handoffs/macro-stage20k-chart-transition-2026-12-01.md`

## Verification

Authored CPU/source tests and matched native acceptance in the existing MACRO material fixture. Run macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan and macro_renderer_icb_metal on real backends. Expect PASS surface graph footprint transition matched native endpoints after actual compilation and readback. None executed from this connector. Do not merge main before acceptance.

## Next

Native acceptance/fixes; physically certified previous-frame graph intersection and temporal history, stable transitions on genuinely different simplified geometry and hard-budget boundaries, thin/alpha surfaces and LumaWeave.
