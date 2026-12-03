# TerraWeave Geometry Clipmap — stage 6c7k11a

Parent: `935ee6a651e36645b232ecdf6d9ad3a902e3c8fc`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k11a — standalone MACRO3 direct ray grain visibility

Opt-in ray-only diagnostic for actual retained opaque rigid base ModelDraw charts. Reuses the existing MACRO seed, cell jitter, density, ellipsoid dimensions, metric UV transform and bounded 3x3 intersection/fade. A grain-tagged sidecar in the existing alpha packet carries metric UV and compact parameters, not another mesh or persistent point cloud. Flat and mixed GPU-refit publications retain original triangle/node ABIs and four Vulkan storage bindings. The maximum positive ray correction is bounded by two grain heights and the 0.6 direction admission; traversal visits base intersections up to best+padding, then updates best only for an accepted closer positive hit. CPU oracle, MSL and GLSL implement the same projected-footprint policy. Grain chart/normal/precision and normal texture binding proof are checked; a fixed refit tail must match actual grain prefix triangles byte-for-byte, and GPU-only suffix remains strict. Shared global limits plus a maximum of 8192 grain triangles. Model capture, GeometryScene's actual retained base route and TerraWeave host explicitly opt in, sharing existing alpha publication lifetime and opaque fallback rules. Material/geometry revision or source changes refuse publication. This is not a continuous height-field or composite grain-on-height implementation, not a fully displaced receiver, and not a general solid (base footprint clipping, front-facing and steep-ray restrictions remain). Luma's existing 20 mm receiver bias and 1 mm hit cutoff remain unchanged; this does not prove micrometre self-shadowing. Checked terrain analytic palette/combined height, nonplanar or nonmetric charts, alpha+grain, GPU-only MACRO and displaced receiver parity remain excluded. No production activation. Authored recording/CPU regressions for positive hits beyond base segment, nearest ordering, footprint fade, chart refusal, exact fixed prefix matching, both backend publication and actual retained ModelDraw. Full build, CTest, catalog, shader compilation, real GPU rendering/performance NOT RUN.

## Files
- engine/render/GiGpuBvh.h
- engine/render/GiCpuAlphaVisibility.h
- engine/render/LumaGpuAlphaPacket.h
- engine/render/GiGpuCasterRefitMetal.h
- engine/render/LumaWeaveScreenMetal.h
- engine/render/GeometryClipmapLumaPublication.h
- engine/render/MacroRayGrainVisibility.h
- engine/render/GiGpuBvhMetalShader.h
- engine/render/LumaWeaveVulkanShaders.h
- engine/render/ModelCheckedAlphaDrawSidecars.h
- engine/render/LumaRigidModelCasterSource.h
- engine/render/LumaCpuAlphaDrawCapture.h
- engine/render/LumaMixedCasterRoster.h
- engine/world/TerraWeaveMixedLumaScene.h
- engine/render/GeometryScene.cpp
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/terrain/AGENT_HANDOFF.md
- docs/agent-handoffs/terraweave-geometry-clipmap-stage6c7k11a.md

## Usage
After enabling the existing retained geometry and checked alpha publication, enable `TerraWeaveMixedLumaEmbeddedOwners::macroVisibility` (requires `alphaVisibility`) or explicitly call `LumaMixedCasterRoster::enableMacroVisibility()` before owner capture. The CPU reference `LumaCpuAlphaDrawCapture::enableMacroVisibility()` is likewise explicit. Actual rigid material must be opaque granular MACRO3, without active derived height, skin, graph motion, alternate LOD, double-sided or uncalibrated chart. Existing normal texture binding must be valid; its height is not invented from its name. For reference use `GiCpuAlphaVisibility::traceWithCone` to supply receiver/source world radii; `trace` has zero radius. Do not separately submit a second grain mesh or flatten unsupported MACRO to an opaque base packet. The caller still proves complete, frozen disjoint owners, view and terrain. `macroVisibilityBound` denotes host mode binding only, not GPU completion.

## Verification
Only authored tests and source-level edits. No full repository build or CTest, native MSL/GLSL compile, native GPU render/pixel comparison, skill catalog check or performance measurements. Existing macro raster depth is disabled in checked Luma material capture; this ray-only opt-in is intentionally not raster depth parity. Existing biases are not suitable for proving very small self-shadow effects.

## Next
Integrate continuous texture-derived relief and the actual selected terrain chart/palette, then address displaced receiver parity and bounded micro-scale bias before production. Run consolidated native acceptance, including all earlier integration blocks, before main merge.
