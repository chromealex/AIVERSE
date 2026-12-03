# MACRO Stage 20D — analytical crystals and snowflakes

Parent: `5dbcc9057f4582d18fc54e29b7a3de6034832c3e`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 20D: analytic hexagonal crystals and sixfold branched snowflakes. Layout 8 is a hexagonal prism, layout 9 is a central hexagonal prism plus six radial stems and twelve side branches (19 convex components). Exact clipped ray intervals choose the last exit for a primary ray or first entry for a light ray. Component chord is conservative for edge filtering, not integrated union coverage. Stable seeded lengths and a seeded material-chart rotation preserve sixfold symmetry within each flake. Shapes fit the existing bounded circular cell footprint and positive height envelope. Layouts 8/9 require minAspect=1; branch-width admission and fragment filtering avoid generating unresolved flakes. Shared normalized C++ shape contract is independent of scene/particle state; GLSL/MSL implement the same shapes and existing 64/32 primary/shadow candidate caps. Broad-phase slab rejection precedes piece clipping. No new mesh, GPU buffer, texture, pass or ABI. Explicit point/surfel reference falls back to aggregate for these non-ellipsoid shapes. Frost now uses hexagonal crystals; iceCrystals and snowflakes presets added, distinct from loose/packed snow and smooth ice. PBR optical parameters are unchanged. Studio layout 8/9 validation and explicit editing exposed. Airborne snowflakes, true volumetric ice optics, snow accumulation, and physically simulated crystal growth are not implemented. Authored CPU interval, symmetry, branch-gap, orientation, shadow, anchor, ABI, preset and Studio tests plus native hex/flake depth-gap, repeat, standalone/anchored/local/STRATA fixtures; full native build, shader compiler, physical GPU and catalog NOT RUN.

## Architecture and API
- `MacroCrystal.h`: reusable normalized shape contract with `CrystalVariation`, `CrystalInterval`, `crystalAxis`, `clipCrystalPlane`, and `intersectCrystalShape`. Six fixed hexagonal axes and bounded shared variation preserve sixfold symmetry. The hexagonal prism has one convex component; the snowflake has at most 19. Intervals are clipped against the requested ray segment, so an endpoint inside the shape may lack a physical exit normal. Surface primary rays use an unrestricted positive local exit range; shadow queries use their existing bounded interval. Extreme first/last interval selection is exact for these pieces; chord of the selected component is only an edge-filter proxy. Arbitrary local ray directions are supported by this CPU shape utility, but airborne rendering is not connected.
- `MacroAnalytic.h`, `MacroMicroShadow.h`, GLSL/MSL: same stable chart site, seed channels 12/13, rotation, metric radii and shape clipping. Existing view-angle/footprint fade, positive depth, composite substrate and 64/32 candidate limits remain; narrow branches use 0.075 times the outer diameter for conservative admission. No geometry buffer or new uniform layout. New shape work is conditional on layouts 8/9 and the slab broad phase; worst-case component work is greater than ellipsoids and not benchmarked.
- Material profile: append 8/9, require minAspect=1 and cell-contained diameter, preserve legacy layouts. Frost expands to 8, iceCrystals to 8, snowflakes to 9, snow stays granular aggregate, packed snow retains continuous height, smooth ice remains PBR-only. No automatic optical overrides. Unsupported explicit point/surfel references stay aggregate instead of drawing false solid ellipsoids. Studio explicit layout fields/validation extended; preset selector/default expansion UI remains pending.

## Verification
Authored CPU checks for finite ray intervals, sixfold symmetry, branch variation, real open gaps, facet normals, first/last interval selection, downward and horizontal ray directions, shadow coverage, anchor, filtering and ABI. Authored parser/preset and Studio schema/patch tests. Native fixture compares actual hexagonal and branched depth coverage, requires open gaps, repeat identity, anchored path, local replay and portable STRATA parent/leaf parity; strict evidence parser requires fixture marker. Replacement anchors and feature JSON checked. Isolated Linux C++20 smoke test compiled the exact committed MacroCrystal.h (git blob be99da68b0f7c9eb4b4bb107aaa28b72cd8f136a), using minimal stand-ins for the two dependency headers; -Wall -Wextra -Werror -pedantic. PASS: 8,820 symmetry/branch/gap/interval checks across 441 variations, plus basic hexagonal and bidirectional ray checks. This is not a full engine build, shader test, or native acceptance result. Native C++ build, shader compilation, physical Metal/Vulkan, Studio runtime, catalog, visual and performance acceptance NOT RUN. No main merge.

## Next
20E: material-specific microfacet/roughness/anisotropic reflection and ice/snow optical integration. Separate SpectraFX adapter should reuse the crystal contract for airborne flakes; PHYSIS/TerraWeave should own genre-independent accumulation, transport, compaction and melting. Do not model these in the MACRO renderer. Signed-depth recess and arbitrary fracture topology remain separate. Test focused MACRO suites on the Mac GPU after feature work.

## Changed paths
- `engine/render/MacroMaterialBlock.h`
- `engine/render/MacroMaterial.h`
- `engine/render/MacroAnalytic.h`
- `engine/render/MacroMicroShadow.h`
- `engine/render/Macro.cpp`
- `engine/render/MacroSurface.cpp`
- `engine/render/MacroCrystal.h`
- `engine/render/MacroAnalyticShaders.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_analytic.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `apps/studio-native/tests/StudioMacroMaterialPatchTests.cpp`
- `apps/studio-web/src/panels/materialSchema.ts`
- `apps/studio-web/tests/materialSchema.test.mjs`
- `tools/macro/verify_ctest.py`
- `tools/macro/test_verify_ctest.py`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/handoffs/macro-stage20d-crystals-snowflakes-2026-12-01.md`
