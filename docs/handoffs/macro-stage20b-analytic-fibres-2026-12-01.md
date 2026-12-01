# MACRO Stage 20B — analytical fibre segments

Parent: `a9c4736a5c054459e43561c7e33b775d70cb4f6b`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 20B: bounded analytic fibre segments in existing MACRO3 geometry. Grain layoutVersion=5 aligns the major axis with metric chart U, 6 with V. Each is a seeded tapered upper-half ellipsoid with cell-contained footprint, authored length in min/maxDiameter, transverse aspect sampled [minAspect,min(.25,2*minAspect)] with valid minimum .02.. .25; max length <= cell, existing height envelope. New layouts skip facet clipping (3/4 only). Existing ray intersection yields actual depth/normal, standalone and normal-derived substrate composite, stable IDs/pigment, short-range directional visibility from the same shapes and existing 64/32 candidate caps. Coarse admission and footprint fade use transverse width, not length. Existing U6 keys.w and 48/112-byte ABI; no new geometry buffers, texture allocations, passes or ECS state. Wood preset now expands to Granular cap 3/layout 5 with normal-derived substrate; fabric remains colour-only pending weaving. Studio explicit layout 5/6 and appearance pattern editing exposed, typed native patch validation extended. Preset expansion/selection UI still pending. Reference explicit-point sampler retains its distinct historical surfaceId/64-bit namespace, adds aligned bounded morphology (not exact native point/depth parity). Authored CPU ray/shape/filter/anchor/secondary/ABI and native standalone/anchored U/V/repeat/local/portable STRATA evidence; Studio tests authored. This is finite fibre segments, not continuous curved fibres, bundles or woven topology. Native compilation, shader compiler, physical GPU and catalog NOT RUN.

## Architecture and API
- `GrainProfile` layout 5/6 is a geometric morphology, independent of `AppearancePattern`. Long-axis diameter fits one canonical cell. Width ratio is bounded .02.. .25, variation capped at 2x minimum. Cell-contained footprint, aligned axis, unchanged deterministic height and site hash channels. No change to old layouts. `grainMaximumTransverseMetres` gives the conservative admission upper bound; fragment visibility still uses actual minor diameter and existing view-angle fade.
- `MacroAnalytic.h` and GLSL/MSL primary/secondary evaluators use the same site, radii, aligned frame and rounded ellipsoid exit/entry. Facet clipping explicitly restricted to 3/4. Composite anchors use the same centre and existing displacement cap; primary and shadow candidate bounds remain 64/32. GPU packet layout unchanged. Exact existing material grain equality/hash already covers layout and aspect, so native batching/receiver revision observe changes.
- `Macro.cpp` explicit-point reference retains its prior 64-bit surface namespace and adopts aligned cell-contained descriptors for 5/6, not an assertion of matching native ray identities. Continuous relief patch config resets a dormant fibre layout for height-only cells. Wood defaults now include actual finite fibre geometry; explicit material overrides remain. Studio native/editor typed field accepts new layouts and appearance pattern, no preset selector or full preset-default UI expansion.

## Verification
Authored CPU checks for U/V cell containment, width, actual near/edge normal and depth, resolution fade, exact repeat, anchored height, shadow entry, material equivalence and packed keys. Native renderer tests use closer matched real opaque chart, both axis modes, standalone and anchored depth, repeat and local replay, exact portable STRATA parent/leaf parity. Strict evidence parser requires actual fixture marker. Studio patch tests and web schema tests authored. Source anchors and manifest parsed during authoring. Full compile, shader compiler, physical Metal/Vulkan, Studio runtime, catalog, visual and performance acceptance NOT RUN. No main merge.

## Next
Build/test focused MACRO CPU and native material/ICB acceptance, then implement continuous/denser fibre families or pores (bounded negative microstructure requires a distinct signed-depth contract). Woven yarns and arbitrary direction maps remain separate. Earlier non-native MACRO focus and GPU LOD identity work remain open.

## Changed paths
- `engine/render/MacroMaterialBlock.h`
- `engine/render/MacroMaterial.h`
- `engine/render/Macro.cpp`
- `engine/render/MacroSurface.cpp`
- `engine/render/MacroAnalytic.h`
- `engine/render/MacroMicroShadow.h`
- `engine/render/MacroAnalyticShaders.h`
- `engine/render/MacroProjectedDetail.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_analytic.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `apps/studio-native/StudioMacroMaterialPatch.h`
- `apps/studio-native/tests/StudioMacroMaterialPatchTests.cpp`
- `apps/studio-web/src/panels/materialSchema.ts`
- `apps/studio-web/tests/materialSchema.test.mjs`
- `tools/macro/verify_ctest.py`
- `tools/macro/test_verify_ctest.py`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/handoffs/macro-stage20b-analytic-fibres-2026-12-01.md`
