# MACRO Stage 20C — analytical pores and snow foundations

Parent: `523b2ff80c0e4956ebeaf4dab5d20bb676eec098`; branch `feature/macro-microgeometry-20261130`.

## Delivered
Stage 20C: analytic porous rims in existing MACRO3 positive-depth geometry. Grain layoutVersion=7 subtracts a central elliptical cylinder (normalized radius .45) from the bounded upper ellipsoid. Exact ray interval subtraction selects the nearest solid piece for the primary ray and first solid piece for secondary light rays; inward wall normals are geometric, cavity floor remains original base or compatible substrate. This is negative relief relative to the raised rim, NOT depth behind the original mesh, holes through objects, free-form crack networks or arbitrary signed depth. Own-cell microshadow exclusion remains for surface hits; cavity floor can see rim occlusion, but full self-shadowing and multi-bounce cavity optics are not certified. Shape remains cell-contained with bounded height, existing 64/32 primary/secondary candidates, rim-width footprint/admission filtering and existing 48/112-byte GPU ABI. Explicit point/surfel reference cannot model cavities and falls back to aggregate instead of emitting a false solid. Added porousStone, porousConcrete, leather and snow, packedSnow, frost, ice presets; loose snow and frost are distinct granular proxy profiles, packed snow uses normal-derived relief, smooth ice defaults Off so PBR owns optics. Snow presets do not override base colour, roughness, transmission or scattering. Hexagonal plates/columns, six-arm dendrites, snowflake instances and snow optics are next stages, not delivered here. Studio shape layout 7 exposed. CPU interval/shape/normal/filter/ABI/parser and Studio tests plus native pore floor/rim, repeat, standalone/anchored, local, STRATA and loose snow aggregate fixtures authored. Full native compilation, shader compiler, physical GPU, Studio and catalog NOT RUN.

## Architecture and API
- `GrainProfile` layout 7: subtract the interior of a radius-0.45 elliptical cylinder in normalized ellipsoid space. The surface owner and ordinary mesh coverage remain unchanged. The fixed hole ratio is versioned by layout, not a new authoring parameter. Actual rim width is the resolution bound. The original signed height source and its positive-only ray contract are unchanged.
- `MacroAnalytic.h`, `MacroMicroShadow.h` and GLSL/MSL: same bounded interval subtraction, stable seeded packed sites, select last solid interval for the camera, first for light. Bore walls use inward geometric normals; the original floor is retained on a miss. No positive-depth bound violation, new mesh, pass, buffer, texture or GPU ABI. Shadow rays still omit their own solid on a primary surface hit; full self-occlusion is deferred.
- `Macro.cpp` and `MacroSurface.cpp`: explicit point/surfel reference cannot represent the bore; direct sampling rejects layout 7, view planning returns aggregate, and granular patch configuration rejects the incompatible representation. The native analytic renderer is independent of that path. Height-only patch configuration uses ordinary height cells.
- Material presets: porousStone, porousConcrete, leather, snow, packedSnow, frost and ice. The snow/frost geometry is an approximation using prior faceted aggregate shapes. PBR optical values and transparent materials remain owned by PBR. Web/native Studio validation supports explicit layout 7; existing preset selection UI work remains open.

## Snow and crystal roadmap
1. MACRO crystal shape: bounded hexagonal prisms and plates with deterministic facet normals; width/footprint-based LOD and real depth.
2. MACRO dendritic snowflake shape: bounded sixfold branches, stable per-crystal seed and shape variations, deterministic silhouette within its supported representation. No false claim of volumetric scattering.
3. Shared shape contract for SpectraFX airborne snowflakes, camera-independent orientation and simulation/render separation; falling particles are not attached MACRO grains. For accumulated snow, PHYSIS/TerraWeave own thickness, compaction, melt and movement; MACRO owns visible surface microstructure. No inter-module implementation is claimed in this stage.
4. Ice/snow optical integration: separate roughness, transmission, Fresnel and scattering contracts; evaluate existing PRISMA/PBR/SSS interfaces before introducing new resources.

## Verification
Authored CPU interval, rim, bore, inward-wall, shadow, anchor, repeat, footprint, ABI, preset and incompatible explicit-reference tests; shader source anchors and Studio typed/schema tests. Native material fixtures exercise actual layout-7 standalone/anchored geometry, retained central floor, local replay, repeat and portable STRATA parent/leaf parity; snow aggregate matched base/native/repeat. Evidence reader requires actual fixture markers, not merely a CPU or source claim. Source replacement anchors and feature manifest checked. Full native build, shader compile, physical Metal/Vulkan, Studio runtime, catalog, visual and performance acceptance NOT RUN. No main merge.

## Next
20D: crystal plates, prisms and sixfold snowflake morphology; explicit signed recess and fracture topology need a separate validated coverage/depth contract. Then optical materials and layering. Run focused acceptance after feature development, including the new native evidence markers.

## Changed paths
- `engine/render/MacroMaterialBlock.h`
- `engine/render/MacroMaterial.h`
- `engine/render/MacroAnalytic.h`
- `engine/render/MacroMicroShadow.h`
- `engine/render/Macro.cpp`
- `engine/render/MacroSurface.cpp`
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
- `docs/handoffs/macro-stage20c-analytic-pores-snow-2026-12-01.md`
