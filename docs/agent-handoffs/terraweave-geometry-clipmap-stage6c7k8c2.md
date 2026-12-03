# TerraWeave Geometry Clipmap — stage 6c7k8c2

Parent: `a8d3f0f9a444c487f7deb81e3deab2d138ea46ae`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k8c2 — texture-free spatial and exact-field vertex motion

The existing canonical rigid CPU position reference now admits the engine-owned spatial and exact-field Horizon wind program identities in addition to canopy/grass. It decodes the submitted RGBA8 vertex payload and actual I.anim rather than querying or resampling the wind field, and applies the same object-space offset before the node/instance transform. The same renderer proof (Metal/Vulkan, graph sampler budget, no baked/dynamic GI or environment) now also excludes RT and wind debug and rechecks renderer policy at publication. The existing named roster and rigid LOD contract are reused. Unknown graphs, alpha coverage, lightmap/skin/morph aliasing and unavailable graph routes refuse. Horizon owner capture and exact CPU retention of mutable GPU-updated vertex generations are still separate pending work; no claim that all Horizon cards are representable. Texture-backed hierarchical WindRig remains pending. Authored reference cases, not driver parity; full build/CTest/catalog/native GPU NOT RUN.

## Files
- engine/render/ModelCanonicalVertexMotion.h
- engine/render/ModelHostRigidLod.h
- engine/render/LumaRigidModelCasterSource.h
- engine/render/LumaModelDrawCasterSource.h
- engine/render/Renderer3D.h
- engine/render/LumaMixedCasterRoster.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
Authored recording spatial direction/amplitude and signed exact-field velocity checks, zero root and neutral wind, explicit selected rigid mesh and no-certificate refusal. Full repository build, CTest, catalog and native parity NOT RUN. No production activation.

## Next
Packed hierarchical WindRig generation, real uploaded table/atlas identity and normal reconstruction; then alpha-mask coverage and Horizon mutable vertex retention/owner wiring, Caverns and analytical MACRO.
