# TerraWeave Geometry Clipmap — stage 6c7k8b1

Branch: `integration/terraweave-macro-20261130`. Parent: `23e478bb6bada9c85feb5e6edee135b869864c0e`. Keep isolated from main.

## Implementation
- Universal explicit rigid ModelDraw LOD policy: the existing forcedModelLod selection is shared by ordinary raster and retained caster source, including when automatic LOD is off. Disable static packet replay, independent shadow LOD and GPU screen-size LOD substitution for admitted explicit draws; invalid requests remain on the ordinary renderer route and checked caster collection refuses.
- No alias mesh, extra GPU allocation or new selector. The selected primitive keeps its actual node/instance matrix. The roster charges the selected primitive and material inspections against its existing global work limit.
- Strict rigid eligibility: no graph, morph, skin, custom GPU stream, independent index selection or material technique. Alpha/cutout coverage remains subject to existing refusal. Default draw policy unchanged.

## Files
- engine/render/ModelHostRigidLod.h
- engine/render/Renderer3D.h
- engine/render/Renderer3DModels.cpp
- engine/render/LumaRigidModelCasterSource.h
- engine/render/LumaModelDrawCasterSource.h
- engine/render/LumaMixedCasterRoster.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json

## Verification
- Authored recording selected-range/clamped level/current node transform and invalid range refusal regression. Full repository build, CTest, catalog, native Metal/Vulkan NOT RUN. No native PASS or full raster parity claim.

## Next
Stage 6c7k8b2: actual Forest prototype/roots retention, tier submission and named WorldScene capture. Then wind graph, alpha coverage, Horizon, Caverns and analytical MACRO.
