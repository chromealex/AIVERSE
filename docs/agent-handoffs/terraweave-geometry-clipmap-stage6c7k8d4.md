# TerraWeave Geometry Clipmap — stage 6c7k8d4

Parent: `4f2f454201c32b686cddb3d3bdd17f0cfb721e2d`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k8d4 — native UV-aware direct shadow candidate

The existing Luma producer has an explicit checked CPU-authored alpha geometry route on Metal and Vulkan. It packs one UV/material sidecar per original BVH triangle (in sorted order), image/mip descriptors and four alpha bytes per uint into the meta lanes of physical nodes after the logical traversal prefix. This reuses the existing two fence-protected paged slots, 64-byte triangle/48-byte node ABI and four Vulkan storage bindings; no extra scene/GPU geometry owner. Native alpha bytes cap is 16 MiB (CPU reference remains 64 MiB), and physical node storage is separately bounded. A dedicated PBR compute variant continues traversal after transparent intersections and samples nearest/bilinear/trilinear clamp/repeat alpha. Explicit per-hit ray-cone policy uses receiver pixel footprint, light source radius, world-plane UV gradients and bounded oblique projection; it is not raster derivative equivalence. CPU-authored data is validated and uploaded transactionally; failed writes preserve the previous active slot. Frame/fence/scene/revision, checked receiver publication, no diffuse substitution and no persistent/temporal history are enforced. Ordinary opaque and status-gated GPU-refit routes remain distinct. The mixed GPU-only refit/STRATA/RtDeform and terrain-mask integration still need an index-corresponding alpha sidecar tail and status proof; this stage does NOT admit those filtered casters or activate production. Recording tests authored for packing, ordering, both backend publication, failure/expiry/legacy transition; native shader compilation, CTest, catalog and GPU parity NOT RUN.

## Files
- engine/render/GiCpuAlphaVisibility.h
- engine/render/GiGpuBvhMetalShader.h
- engine/render/LumaWeavePbrMetalShader.h
- engine/render/LumaWeaveVulkanShaders.h
- engine/render/LumaWeavePagedGeometryUpload.h
- engine/render/LumaWeaveScreenMetal.h
- engine/render/LumaWeavePostProcess.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/terrain/AGENT_HANDOFF.md
- engine/render/LumaGpuAlphaPacket.h

## Verification
Source-level recording regressions only, no executed full build, CTest, catalog or native GPU acceptance. No production enablement or main merge.

## Next
Integrate the alpha-aware sidecars with the actual mixed owner roster, terrain suppression/registration barrier and fixed-index GPU refit/status tail. Admit real foliage and impostor sources only after exact retention proof; Horizon, Caverns and MACRO remain separate.

## Source review follow-up
The native packet now owns its original BVH snapshot, moves that ownership into the existing physical publication transaction, rejects moved-from packets, and uses explicit MSL float literals and finite ray-footprint handling in both languages. Previous implementation commit: `d12ca6c3e2908185ceb75ca5e227217745ea2d82`. No native compile/test execution claimed.
