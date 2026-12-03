# TerraWeave Geometry Clipmap — stage 6c7k8d2

Parent: `5f497ac81ab4401d50047d7a9f5baf95c5cbc978`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k8d2 — CPU UV-aware filtered visibility reference

`GiCpuAlphaVisibility` builds exactly one original triangle per input, reuses the existing BVH topology and keeps an immutable UV/material sidecar reordered with the BVH source permutation. A rejected alpha intersection does not shorten traversal; the next opaque hit, including another triangle at the same distance, remains eligible. It supports explicit nearest or bilinear base-level sampling, explicit trilinear mip chains (including supplied coverage-preserving alpha bytes), independent clamp/repeat addressing, interpolated vertex alpha, base alpha and cutoff. Ray-wide LOD is an explicit input, not a raster derivative. Caps: 65,536 triangles, 256 images, 64 MiB retained single-channel alpha and 4096x4096 per base level; malformed sources/rays refuse. The legacy 64-byte GPU triangle ABI and 8192 legacy BLAS cap are unchanged. This is a CPU reference, **not** an admitted native Luma/RT caster packet: no upload provenance, live material capture, ray-footprint policy, GPU sidecar binding, native shader parity or production activation yet. Authored regression cases in the existing visibility caster test; full build, CTest, catalog and native GPU NOT RUN.

## Files
- engine/render/GiGpuBvh.h
- engine/render/GiCpuAlphaVisibility.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
Authored regressions for BVH reorder, transparent hit continuation, nearest/linear/trilinear sampling, clamp/repeat seam, invalid mip and image index, alpha multiplication and legacy opaque tracing. No executed build, CTest, catalog or GPU acceptance claimed.

## Next
Capture actual immutable filtered alpha mip generations and transformed UV sidecars from the retained ModelDraw owner, with source lifetime/revision proof and the existing shared inspection/triangle budgets. Then introduce a status-gated native sidecar route with per-hit footprint policy, exact mixed refit correspondence, Metal/Vulkan parity, actual foliage/impostors, Horizon retention, Caverns and analytical MACRO.
