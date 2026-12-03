# MACRO Stage 20F — resolved dielectric micro-optics

Parent: `c997911bc00af51ac37b32d46c964c53d99747c1`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 20F: resolved dielectric micro-optics on the existing opaque MACRO PBR path. AppearanceProfile adds dielectricIor (0 legacy, 1..2.5 authored) and diffuseCoupling (0..1), packed into U6 keys.z bits 8..15 and 16..23; tier remains low 8, reserved top byte stays zero, 48/112-byte ABI unchanged. IOR is quantized to 255 valid codes with 0 disabled. Micro-optics-only materials admit the existing appearance path at zero albedo/roughness/anisotropy strength. Conservative source or widened analytic-hit metric footprint fades the correction to the original PBR at unresolved scales. Dielectric F0 uses ((IOR-1)/(IOR+1))^2; exact unpolarized air-to-dielectric Fresnel corrects the existing direct-sun Schlick lobe only for the dielectric fraction. Existing ambient/local-light/SSR approximations use the adjusted scalar F0 where already supported by admission, not a new BRDF or new capture. Optional diffuse coupling multiplies existing direct diffuse by a bounded incident/exit interface transmission factor, bypassing the authored thin-sheet and legacy SSS paths. No added light or volumetric scattering, no background read or transparent refraction, no depth/normal/alpha change. Shared CPU two-medium Snell/Fresnel/TIR and Beer-Lambert reference utilities are available for a future optical transport route; they are not yet a transparent renderer. Snow, packedSnow, frost, iceCrystals and snowflakes opt into illustrative ice IOR 1.31 and bounded coupling; frostedGlass is a new explicit opaque surface proxy with IOR 1.50 and micro-roughness. Existing glass/ice/polishedMetal Off defaults preserved; transparent and incompatible SSS/graph paths remain original PBR. Native parser/Studio fields, hashing, CPU/source/native fixtures and strict evidence updated. Full engine, shader compiler, physical GPU and catalog NOT RUN.

## Architecture and API
- `AppearanceProfile`: independent optional dielectric IOR and diffuse coupling with strict finite authoring bounds. Shared material ABI packs code 0 legacy or codes 1..255 for IOR 1..2.5, plus UNORM8 coupling into `keys.z` formerly unused upper bytes; all tier guards mask the low byte. Zero optical values preserve legacy hash/packet. Material equality/hash include authored values, so batching and temporal receiver revisions observe edits.
- `MacroMicroOptics.h`: pure CPU reference of exact unpolarized Fresnel, two-medium Snell transmitted cosine, total internal reflection and Beer-Lambert attenuation. Runtime opaque correction uses only the air-to-dielectric reflectance and existing diffuse term, not the absorption/transmitted-ray primitives. Independent optical-only U6 admission; no albedo changes or new shading permutation.
- GLSL/MSL: same IOR decode, footprint fade and exact Fresnel function; replace scalar dielectric F0 in original metallic workflow, correct direct-sun Schlick by exact-vs-Schlick difference weighted by resolved dielectric fraction, attenuate existing direct diffuse by optional two-interface transmission factor. No second specular/diffuse lobe, depth, alpha, normal or emissive change. Coupling bypasses thin sheets and legacy SSS; existing incompatible material routes remain untouched. Widened source derivatives on analytic hits, no discontinuous derivatives of hit UV. Existing scalar ambient/local-light/SSR approximations receive the corrected F0 only where admitted. This is not a full energy-conserving layered BSDF or subsurface transport.
- Presets: ice/snow microstructure families select resolved ice IOR and artistic coupling; `frostedGlass` is an explicit opaque proxy. Smooth glass and smooth ice defaults unchanged. Studio typed fields added; explicit per-material edit, not preset selection UI. No automatic authoring of transparent, thin-transmission or SSS material flags.

## Verification
Authored CPU checks for physical interface bounds, normal-incidence ice/glass, TIR, reciprocal interface reflectance, Beer-Lambert, packed IOR/weights, exact Fresnel correction, metallic isolation and footprint fallback. Parser, native Studio and web schema tests cover validation; shader source tests cover injection and analytic hit footprint. Native matched fixture checks IOR/coupling HDR changes at identical D32, repeat, no-sun coupling identity, full metallic identity, composite depth/local replay and portable STRATA parity. Strict evidence parser requires native marker. Source anchor counts and manifest JSON validated. Full native compile, actual shader compilation, physical Metal/Vulkan, Studio runtime, catalog, visual and GPU timing acceptance NOT RUN. No main merge.

## Next
20F follow-up: implement a dedicated, compatible transparent/refraction and snow/ice scattering path with explicit layer/thickness/coverage/occlusion ownership. The normalized crystal core and two-medium optics primitives can be reused by SpectraFX when airborne crystal rendering is integrated. Then 20G layered coatings/soil/snow, 20H airborne snowflakes, 20I PHYSIS/TerraWeave snow state. Preserve existing PBR and no unsupported refraction claim. Run native acceptance after feature development.

## Changed paths
- `engine/render/MacroMaterialBlock.h`
- `engine/render/MacroMaterial.h`
- `engine/render/MacroMaterialAuthoring.h`
- `engine/render/MacroAppearanceShared.h`
- `engine/render/MacroMicrofacet.h`
- `engine/render/GpuMaterialState.h`
- `engine/render/MacroMicroOptics.h`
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
- `docs/handoffs/macro-stage20f-dielectric-microoptics-2026-12-01.md`
