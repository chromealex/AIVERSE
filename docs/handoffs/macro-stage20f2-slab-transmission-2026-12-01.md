# MACRO Stage 20F2 — dielectric slab transmission

Parent: `a089297ac9226b90044168a84fca06ffb7a9cbd2`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 20F2: opt-in single-layer dielectric slab transmission for ordinary alpha-blended HDR PBR models. Independent TransmissionProfile strength, IOR, metric thickness and RGB absorption coefficients; bounded parallel-interface Snell displacement, exact unpolarized Fresnel at entry and exit, first-pass Beer-Lambert transmission and existing approximate GGX/environment/local reflection. No energy added by omitted internal reflections. Reuses Renderer3D's existing opaque HDR/color-depth snapshot and depth-restoring blit; may trigger that capture/blit and its size-cache allocations when no other consumer requested them. Separate phase-2 shader key and 32-byte U6 packet; opaque MACRO1/2/3 48/112-byte ABI, depth output and GPU ICB remain unchanged. Single-sided rigid normal-mapped nonmetallic AlphaMode::Blend, with ordinary alpha as coverage and no transparent depth-after flag. Original sorted blend/depth test retained; same-pixel opaque depth and color checked against virtual exit, 32-pixel displacement clamp, one distorted and one undistorted fallback at most, legacy PBR on failure. Current-view capture readiness reset on entry and after phase 2; no attachment feedback. Excludes low quality, non-HDR, loaded main attachments, mirrors, conflicting forward SSR/RT, local MACRO tile replacement, environment/SSS/graph/VT/dynamic GI and unsupported draw routes; no automatic transparency or shadow flag mutation. clearGlassSlab and clearIceSlab presets plus typed Studio fields. Only the opaque background is refracted, not other translucent layers, and no offscreen/world ray march, caustics, spectral dispersion, true closed-mesh thickness, or volume scattering. CPU reference, parser, source shader, native HDR color-boundary/absorption/depth/repeat/fallback and Studio fixtures authored; full native build, shader compilation, physical GPU and catalog NOT RUN.

## Architecture and API
- `TransmissionProfile` stores strength, IOR, thickness in metres and RGB extinction coefficients in inverse metres. Strict finite validation; enabled profile is Normal / detail cap 1. The new presets are explicitly selected, never activate ordinary transparent materials by inference. Existing library/glTF extras parse the independent `transmission` block; Studio edits six typed numeric fields. Existing material ownership and normal-map admission retained. Material equivalence and hash include the active transmission profile, disabled defaults preserve the original hash. No hidden alpha, metallic, shadow or SSS edits.
- `MacroMicroOptics.h`: pure slab CPU reference computes refracted direction, thickness-adjusted path, parallel-interface lateral displacement, first-pass transmission and front reflectance, with validation of unit vectors and grazing angle. The separate aligned `TransmissionGpuParams` is 32 bytes, not a change to the opaque 48/112-byte ABI.
- `Renderer3D`: admit only ordinary direct phase-2 single-sided rigid blended dielectric materials with a resident normal texture and compatible main HDR capture. Reuse existing scene-color/depth owner, request the normal capture/blit once when needed, reset readiness every render and after blended phase. Existing reflection/RT/mirror/local tile/conflicting material paths fall back. The separate `ModelShaderKey::macroSlab` selects the optional shader, binds U6 and the immutable capture, and retries base on failure. Do not group admitted slabs into instance draws. Stats count actual encoded draws; no GPU timing claim. Shared size cache may allocate two existing textures; one existing fullscreen blit is necessary if no other capture consumer exists.
- `MacroSlabTransmissionShaders.h`: parallel slab approximation at resolved shading normal, exact air/dielectric Fresnel, RGB Beer-Lambert, projected lateral displacement clamped to 32 pixels, match depth and color texel, reject samples before the virtual exit. Distorted and undistorted fetch, then preserve PBR if both fail. The background is already linear HDR and fogged; no second fog or tone mapping of transmitted scene color. Existing direct GGX and approximate environment/local reflection reused with slab IOR; internal bounces omitted. Source alpha coverage, depth test and no depth write retained; no geometry stage, compute pass, new persistent state or dedicated texture pool.

## Verification
Authored CPU checks for slab geometry/energy bounds, normal and oblique incidence, index matching, RGB absorption, packed parameters and invalid inputs. Parser and Studio tests check strict bounds and independent fields. Shader-source fixture exercises atomic injection and the existing GLSL ES/GL/Vulkan compile target when available, verifies no fragment depth write. Native fixture places a red/green opaque boundary behind the transparent pane, isolates lighting, checks actual encoded draw count, index-matched background, measured FP16 RGB absorption against Beer-Lambert, color-boundary displacement, unchanged D32 between slab variants, repeat and incompatible double-sided fallback. Strict native evidence marker required. Source replacement anchors and manifest JSON validated. Full engine build, compiler execution, actual native GPU readback, Studio runtime, catalog, visual assessment and measured GPU timings NOT RUN. No main merge.

## Limitations and next
Single-slab screen-space approximation, no physically composited overlapping transparent layers, curved/closed volumes, per-pixel true back-face thickness, offscreen rays, caustics, spectral dispersion or snow volume scattering. Compatible HDR snapshot is required; excluded modes keep ordinary PBR. Existing opaque micro-optics still separate from this path. Next stage 20G: layered microstructure, independent coverage/physical thickness/weight and transition policies for coatings, wet surfaces, snow and dust; later 20H SpectraFX flakes, 20I PHYSIS/TerraWeave snow state. Snow scattering and full volume optical transport remain explicit follow-ups, not completed by slab refraction. Run focused acceptance on Mac after feature development.

## Changed paths
- `engine/render/MacroMaterialBlock.h`
- `engine/render/MacroMaterial.h`
- `engine/render/MacroMaterialAuthoring.h`
- `engine/render/GpuMaterialState.h`
- `engine/render/MacroMicroOptics.h`
- `engine/render/MacroSlabTransmissionShaders.h`
- `engine/render/Renderer3D.h`
- `engine/render/Renderer3D.cpp`
- `engine/render/Renderer3DModels.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_appearance.cpp`
- `tests/render/macro_appearance_shaders.cpp`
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
- `docs/handoffs/macro-stage20f2-slab-transmission-2026-12-01.md`
