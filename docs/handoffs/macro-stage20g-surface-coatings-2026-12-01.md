# MACRO Stage 20G — independent surface coatings

Parent: `dcc2f468dc987cc4efa88d780e4da85002b82606`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 20G: one independent effective opaque surface coating (wet, dust, rust, snow). CoatingProfile separates kind, nominal coverage, optical thickness in metres and patch scale in metres from substrate geometry and appearance. Existing U6 48/112-byte ABI retained: keys.z high byte kind; keys.w low byte existing analytic layout, high bytes UNORM8 coverage, square-root-coded thickness 0..0.05 m, log2-coded scale 2^-16..1 m. Local geometry/shadow kernels mask the layout byte; coating reads the original packet. Legacy disabled packet and hash retained. Stable independently salted canonical source-chart field modulates coverage; footprint/scale fade 0.125..0.5 resolves to nominal coverage instead of removing the layer. Invalid chart precision retains nominal coverage. Coating-only route remains admitted at unresolved distances. Optical weight is coverage*(1-exp(-thickness*illustrative extinction)); fixed type-specific effective linear color/roughness/metal response blends with existing material, and suppresses substrate anisotropy/IOR coupling in proportion to coverage weight. Wet darkens dielectric base and reduces roughness without changing metal fraction; dust/rust/snow blend toward nonmetallic targets. Source-chart mask stays fixed as analytic hit UV changes; no new depth, normal, alpha, mesh, GPU buffer, texture, pass or material permutation. This is a one-coating effective PBR approximation, not a physical layered BSDF, added snow geometry, snow mass/accumulation, transparent dust layer, or arbitrary stack; active slab transmission plus active coating is rejected. Existing opaque/normal-map/conflicting-pass admission still applies. CPU, parser, packing/hash, source, native coating HDR/D32/automatic mean/composite/local/STRATA, Studio and strict evidence fixtures authored. Full build, shader compilation, physical GPU and catalog NOT RUN.

## Architecture and API
- `CoatingProfile` is independent of `GrainProfile`, `AppearanceProfile`, and `TransmissionProfile`. Four kinds plus None. Validated coverage [0,1], optical thickness [0,0.05] metres and mask scale [2^-16,1] metres. Active slab and coating are explicitly incompatible; disabled/dormant fields can be retained by the existing library validation. No hidden PBR flags or runtime state.
- `MacroAppearanceShared.h`: encode kind in the high byte of keys.z and coverage/sqrt(thickness/0.05)/log2 scale in the upper three bytes of keys.w. Geometry uses the unchanged low byte. Quantization can suppress sub-half-LSB coverage/thickness; legacy inactive packets remain unchanged. `MacroAnalytic.h` preserves high bytes when inserting the layout. GLSL/MSL geometry and short-range shadow entry points mask their local by-value word; the main fragment retains all coating data. U6 and existing ICB sizes unchanged. Hash/equivalence include the active authored coating. `MacroProjectedDetail.h` retains appearance admission for resolved or unresolved coating; per-fragment noise work stops at unresolved scale.
- `MacroCoating.h` and GLSL/MSL: identical independently salted coherent single-band coverage, using original source-chart UV/derivatives captured before analytic hit substitution. Coverage variation is bounded by min(C,1-C) and fades to C over footprint/scale 0.125..0.5. Invalid/precision-limited chart retains C. Optical weight uses thickness-dependent exponential hiding power. Artistic targets: wet extinction 20000/m and roughness .12; dust 3000/m/.88; rust 1800/m/.83; snow 900/m/.75. Effective blend modifies existing PBR color/roughness and, for particulate coatings, reduces metallic. Existing specular AA follows; substrate optical detail is attenuated by remaining weight. No separate lighting lobe, depth, normals or transparent background read. No claim of energy-conserving multilayer BRDF.
- Studio adds four typed coating fields; library and glTF extras parse the independent block. Existing preset selector expansion UI remains pending. Substrate and coat remain separate; this is presentation, not simulated accumulation or transport.

## Verification
Authored CPU checks for all kinds, bounds, disabled identity, stable patch noise, nominal far/invalid fallback, monotonic thickness, packed geometry coexistence; parser, material hash, shader anchors, Studio schema/patch tests. Native fixture checks actual four coating-only HDR variants at identical D32, repeat, thickness response, zero coverage, automatic unresolved mean, composite D32/local replay and portable STRATA parent/leaf parity. Strict evidence parser requires native marker. Source anchor counts and manifest JSON validated. Full native compile, actual shader compilation, physical Metal/Vulkan, Studio runtime, catalog, visual and performance acceptance NOT RUN. No main merge.

## Next
20H: integrate normalized crystal shapes with SpectraFX airborne particle rendering (no per-flake mesh asset). 20I: PHYSIS/TerraWeave authoritative accumulation/melt/compaction/transport, with explicit presentation adapter to coating/geometry. Layered geometry, snow scattering, transparent coatings and multiple optical layers remain separate follow-ups. Run native acceptance after feature development.

## Changed paths
- `engine/render/MacroMaterialBlock.h`
- `engine/render/MacroMaterial.h`
- `engine/render/MacroMaterialAuthoring.h`
- `engine/render/MacroAppearanceShared.h`
- `engine/render/MacroAnalytic.h`
- `engine/render/GpuMaterialState.h`
- `engine/render/MacroProjectedDetail.h`
- `engine/render/MacroCoating.h`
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
- `docs/handoffs/macro-stage20g-surface-coatings-2026-12-01.md`
