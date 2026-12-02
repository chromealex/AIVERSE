# TerraWeave Geometry Clipmap — stage 6c7k8d5

Parent: `3f806a928d915df7c01239c823885fde68ebe949`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k8d5 — fixed-order mixed GPU alpha publication

The real mixed caster roster now has explicit `enableAlphaVisibility()` before owner capture. It shares the existing inspection/triangle budget and retained ModelDraw adapter, requires a live host completeness proof, checks actual retained image generations, and never exposes alpha-blind CPU spans to legacy callers. External strict opaque/already-clipped owners remain unchanged. The actual mask/suppression publication barrier preserves surviving CPU sidecar order, appends opaque masked terrain/owner coverage, and builds either the sorted CPU packet or a fixed-order tail for the existing mixed GPU refit. The fixed tail has exactly one sidecar per original prefix/reserved triangle; existing strict override, STRATA cluster reservations and RtDeform suffix are opaque, including empty reservations. The same inactive slot encodes tail upload before expansion/refit, with status mirror at the original Vulkan offset and alpha header following it; Metal uses its original separate status buffer. Combined PBR variants gate on the exact GPU status before UV-aware traversal. No extra BVH owner or ordinary fallback; frame/scene/revision, host/image proof and no temporal history remain enforced. No support is claimed for **filtered GPU-only** source vertices or material coverage not certified by the retained path, and production remains opt-in. Recording regressions authored for fixed order, wrong count rejection, combined publication, stale source and hidden legacy span. Native shader compile/build/CTest/catalog/actual combined scene GPU parity NOT RUN.

## Files
- engine/render/GiCpuAlphaVisibility.h
- engine/render/LumaGpuAlphaPacket.h
- engine/render/GiGpuCasterRefitMetal.h
- engine/render/LumaWeavePagedGeometryUpload.h
- engine/render/LumaWeavePbrMetalShader.h
- engine/render/LumaWeaveVulkanShaders.h
- engine/render/LumaWeaveScreenMetal.h
- engine/render/LumaWeavePostProcess.h
- engine/render/LumaMixedCasterRoster.h
- engine/render/GeometryClipmapLumaPublication.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/terrain/AGENT_HANDOFF.md

## Verification
Authored recording regressions only. No executed native build, CTest, catalog, actual mixed scene GPU acceptance or production activation.

## Next
Integrate the explicit alpha opt-in into the actual scene host/forest and Horizon owner lifetime contracts; retain authentic atlas/mip/vertex data and verify representative real foliage/impostors. Filtered GPU-only sources remain strict until a certified UV sidecar emitter exists. Caverns, analytical MACRO and native QA follow.
