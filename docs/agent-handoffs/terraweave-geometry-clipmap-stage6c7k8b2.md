# TerraWeave Geometry Clipmap — stage 6c7k8b2

Branch: `integration/terraweave-macro-20261130`. Parent: `faeb55ec7e5905267f4288237f42e1921407cdd8`. Keep isolated from main.

## Implementation
- Retain real forest prototype and exposed-root CPU geometry at upload; optional explicit Flora tier selection for merged and per-branch rigid models. Shared host LOD contract from 8b1 uses one selected mesh in both ordinary raster and retained caster source. A refused explicit request uses base geometry in ordinary raster, not an invalid LOD index.
- Named embedded forest capture at actual WorldScene submission, duplicate external identity rejection, monotonic presentation revision checked through the existing masked world guard. Reject pending root upload/debug skeleton/vertical origin mismatch; ordinary draw still submits once.
- No second scatter, per-tree mesh, extra GPU allocation or ECS/BVH owner. CPU node pose matrices are consumed synchronously. GPU wind graphs and cutout/impostor coverage are NOT approximated; unsupported coverage remains refused. Default forest/renderer policy unchanged until explicit opt-in.

## Files
- engine/render/TerraWeaveForestAdapter.h
- engine/world/TerraWeaveForestScene.h
- engine/world/TerraWeaveForestManifest.h
- engine/world/WorldScene.h
- engine/world/WorldScene.cpp
- engine/world/TerraWeaveLumaWorldCasters.h
- engine/world/TerraWeaveMixedLumaScene.h
- engine/render/Renderer3DModels.cpp
- tests/terraweave_forest_scene_test.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
- Authored actual forest adapter tier/revision regression; 8b1 authored selected-range/current node pose and invalid range refusal regression. Full repository build, CTest, catalog, native Metal/Vulkan NOT RUN. No native PASS or full forest visual parity claim.

## Next
Stage 6c7k8c: exact GPU wind/vertex deformation for forest and grass; then alpha-masked foliage/impostors, Horizon, Caverns and analytical MACRO coverage. Finish feature coverage before comprehensive native QA and production activation.
