# TerraWeave Geometry Clipmap — stage 6c7k8c3

Parent: `bf3f82858ca35d1c75401dc5bc05e1a6500b6c75`. Branch: `integration/terraweave-macro-20261130`.


### Stage 6c7k8c3 — checked hierarchical packed WindRig

The existing canonical rigid caster route now evaluates the first-party WindRig graph using its actual resolved rig/atlas RGBA8 texture bindings, retained uploaded pixel generations, authored vertex node/flutter payload, submitted I.anim and the shader's cofactor/transpose normal convention. It reuses PackedWindRig rather than generating a second hierarchy. The reference checks dimensions, header, each bounded parent/mask path, live RHI metadata and finite affine transforms. Existing retention opt-in preserves only the required shared table/atlas CPU pixels; ordinary upload behavior is unchanged. Up to 256 unique source receipts are checked again at seal/publication against model revisions, exact image generation/handle and renderer two-slot admission. Missing generation (including uncertified pre-borrowed atlases), invalid data, unknown graph, lightmap/skin/morph/alpha coverage and unavailable native sampler routes refuse rather than approximating. CPU/reference only: no native shader position/raster parity claimed. No second mesh, ECS or BVH owner. Native build, CTest and catalog NOT RUN.

## Files
- engine/render/ModelCheckedPackedWindRig.h
- engine/render/Model.cpp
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
Authored recording test with actual packed table/atlas byte generations, mirrored nonuniform transform, hierarchy/flutter reference, missing certificate, wrong node and stale texture refusal. Recording RHI does not execute the native shaders; full repository build, CTest, catalog, Metal/Vulkan NOT RUN. No production switch.

## Next
Native WindRig shader position acceptance and alpha-mask coverage (including leaves and impostors), Horizon exact mutable vertex retention/owner, Caverns and analytical MACRO. Complete features before comprehensive QA.
