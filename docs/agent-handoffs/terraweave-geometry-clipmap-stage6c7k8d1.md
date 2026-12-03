# TerraWeave Geometry Clipmap — stage 6c7k8d1

Parent: `401399337374c8721aac9b9d05bbcc50f44a60d9`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k8d1 — bounded nearest-mask caster coverage

The checked retained caster path can represent clamp-addressed nearest RGBA8 alpha masks with the existing 64-byte BVH triangle ABI. It clips original deformed triangles in barycentric space against the opaque texel-cell runs, using actual transformed UVs, base alpha, cutoff and the certified uploaded pixel generation. Transparent holes contribute no triangles. Raster ModelDraw and GPU meshes remain unchanged; generated triangles belong only to the existing checked BVH packet. All examined cells, including empty cells, charge the shared inspection budget, and emitted triangles charge the existing global triangle budget. Pixel-generation/handle/model revision receipts are capped and rechecked at publication. Ordinary direct collectors remain strict by default. UV rotations and clamp edges are handled; nearest boundary ties and native precision still require acceptance. Linear/mipmapped, repeat, VT, compressed, procedural, hair/eye and differing vertex-alpha/shadow coverage remain explicitly unadmitted. Standard foliage/impostor textures are often linear/mipmapped and are NOT claimed supported by this stage. Native build, CTest, catalog and GPU parity NOT RUN.

## Files
- engine/render/ModelCheckedNearestCutout.h
- engine/render/Model.cpp
- engine/render/LumaRigidModelCasterSource.h
- engine/render/LumaModelDrawCasterSource.h
- engine/render/LumaMixedCasterRoster.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
Authored recording test with actual retained 2x1 RGBA8 texture, one transparent and one opaque region, CPU BVH miss/hit, atomic triangle/inspection budget refusal and stale image rejection. Full build, CTest, catalog, native Metal/Vulkan NOT RUN. No production activation.

## Next
A scalable UV-aware ray alpha route for filtered/mipmapped coverage and actual foliage/impostors; then Horizon owner/retention, Caverns, analytical MACRO and comprehensive native QA.
