# MACRO Stage 20E — optical microfacet refinement

Parent: `d8cecbea19effcf969e3eda5a1ea66af84a43470`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 20E: independent optical microstructure for opaque PBR MACRO materials. AppearanceProfile adds roughnessVariation and anisotropy, each 0..1 and default 0. Packed into the formerly unused high two bytes of U6 keys.y; low band/pattern bytes, tier/layout and 48/112-byte ABI unchanged. Optical-only materials can select the existing appearance route even at zero albedo strength. Coherent metric, independently salted, single-band roughness field uses the authored firstScaleMetres and pattern axis scaling; signed variation is bounded by symmetric headroom around the existing roughness in [.045,1], then the original specular anti-aliasing runs. Anisotropic GGX direct-sun lobe with bounded alpha axes and height-correlated Smith masking smoothly blended from the legacy masking as strength increases; transformed UV axis reconstructed from source position/UV derivatives and projected onto final shading normal. Brushed/Fibres V chooses V, other patterns U. Optical fields fade with the existing conservative physical footprint, retain source derivatives and widen the field footprint for analytic hits. Directional appearance is not an explicit cut scratch or normal perturbation, and does not change depth. Local-light/environment BRDFs remain isotropic; they receive the refined scalar roughness. No added specular lobe, new mesh, texture, pass or GPU buffer. Existing F0, PBR ownership and depth admission remain. Defaults set in brushedMetal, wood and fabric; smooth glass/polished metal/ice stay unchanged. Parser, native library and Studio explicit fields updated; material hash/equality include optics. CPU, source/shader, native optical-only U/V, no-sun, roughness, depth, composite and STRATA checks authored. Full engine, shader compilation, physical GPU and catalog NOT RUN.

## Architecture and API
- `AppearanceProfile::roughnessVariation`, `anisotropy` are independent opt-ins (0..1); default zero retains legacy appearance. `microfacetEnabled` includes valid optical-only profiles in the existing appearance permutation; color oracle still requires actual color strength for grain pigment. Quantization uses nearest UNORM8 in keys.y bits 16..23 and 24..31. Low 8 bands, next 8 pattern, keys.z tier and keys.w geometry layout unchanged. Existing material equivalence and hash include authored optical values; legacy zero-valued materials preserve original hash. No additional resource ownership or pipeline permutation.
- `MacroMicrofacet.h`: pure CPU reference of the packed field, canonical axis scaling, independent seed salt, shortest-scale footprint, symmetric scalar roughness headroom and normalized anisotropic GGX distribution. The effective strength controls the alpha aspect and transition of the legacy visibility to height-correlated Smith. This is a bounded direct-sun approximation, not a fully anisotropic multi-light or environment BRDF certification.
- `MacroAppearanceShaders.h`: shared GLSL/MSL helper, derives chart direction from original transformed UV/world position derivatives before hit substitution; uses final shaded normal to form an orthonormal tangent frame. Invalid/degenerate frame retains original lobe. The signed roughness field fades by physical footprint and is applied before existing normal variance filtering. Existing direct-sun specular lobe is replaced conditionally, preserving F0, diffuse, depth and shadow ownership. Local lights, IBL and reflection probes remain on existing isotropic models (refined scalar roughness where admitted). No claim of directional local-light/environment reflections.
- `MacroAnalyticShaders.h`: uses hit UV and widened original footprint, never derivatives of discontinuous hit UV/position for the optical frame. Existing standalone, height and composite injection shared. `GpuMaterialState.h` observes optical edits in batching/receiver revision. Presets brushedMetal/wood/fabric add illustrative settings; no PBR metallic/roughness factor override. Studio explicit fields and validation added; full preset expansion UI still pending.

## Verification
Authored CPU checks for packing, independent optical-only route, signed coherent noise, footprint fade, direction transform, bounded roughness, near-zero continuity, U/V directional lobe, finite and invalid input, and unchanged albedo. Shader target checks hashing and insertion, analytic tests verify original derivatives and widened footprint. Native fixture checks optical-only admitted draw, HDR difference at fixed PBR/lighting, D32 parity, repeat and no-sun U/V identity, composite optical roughness and STRATA parity. Existing strict evidence parser requires native marker. Studio patch/schema and parser tests added. C++ source anchors and feature JSON checked; full engine compile, shader compiler, physical Metal/Vulkan, Studio runtime, catalog, visual/performance acceptance NOT RUN. No main merge.

## Next
20F: ice/snow/glass micro-optics with physically bounded Fresnel/transmission/scattering and explicit compatible PBR admission; true anisotropic local-light and IBL filtering remain open. Explicit scratched/recessed depth and direction-map support also remain separate. Continue 20G layered microstructure, 20H SpectraFX snowflakes, 20I PHYSIS/TerraWeave snow state. Run focused acceptance after feature development.

## Changed paths
- `engine/render/MacroMaterialBlock.h`
- `engine/render/MacroMaterial.h`
- `engine/render/MacroMaterialAuthoring.h`
- `engine/render/MacroAppearanceShared.h`
- `engine/render/GpuMaterialState.h`
- `engine/render/MacroAppearance.cpp`
- `engine/render/MacroMicrofacet.h`
- `engine/render/MacroAppearanceShaders.h`
- `engine/render/MacroAnalyticShaders.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_appearance.cpp`
- `tests/render/macro_appearance_shaders.cpp`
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
- `docs/handoffs/macro-stage20e-optical-microfacet-2026-12-01.md`
