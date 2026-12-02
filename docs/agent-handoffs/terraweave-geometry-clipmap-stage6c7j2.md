# TerraWeave Geometry Clipmap — stage 6c7j2

Branch: `integration/terraweave-macro-20261130`. Parent: `28281023ca352e3c40628943f7157f236811b01a`. Keep isolated from main.

## Implementation
- Adds optional LumaRigidCasterDrawInputs to the existing generic rigid indexed collector. Existing static/STRATA callers retain their strict behavior. Explicit ModelDraw adapter uses actual current node matrices and instance transform, live material and per-node overrides, node/material masks and primitive filter. Respects visibility layers and no-cast/transparent draw exclusions. No independent scene/LOD selection.
- captureLumaRigidModelDraws uses the existing synchronous Renderer3D ModelPacketTap, chains the previous observer and restores it on normal/exceptional exit. Registers the owner's original submissions exactly once, captures only an atomic bounded complete caster roster, and does not keep borrowed ModelDraw pointers. The caller must not include owners already collected by another roster.
- EcsLumaModelRender.h offers drawEcsStaticModelsWithLumaCasters over the actual universal ECS hierarchy/asset/stable-ID draw adapter. Dynamic rigid node matrices are admitted by the generic capture, without new simulation state, ECS component or mesh owner. The host remains responsible for complete source coverage and common coordinate origin.
- Fail closed on missing CPU geometry, active automatic LOD chain, custom GPU index/vertex streams, skin/morph or unsupported material/deformation/coverage. Existing draw behavior unaffected by a capture refusal; no retry or duplicate submission.

## Verification
Added CPU rigid draw transform, moving node, live material override, masks, view layers, no-cast, unsupported vertex override/dissolve/LOD and disabled-LOD cases to geometry_clipmap_gpu_contract. Source edits/structural verification only; repository build, CTest, catalog, actual native Metal/Vulkan and performance NOT RUN.

## Remaining
GPU-authored STRATA/ordinary LOD frontier publication, skinned/morphed/compute-deformed caster sources, exact material cutout/analytic MACRO parity, vegetation/building owners, streamed world-scale visibility, indirect GI, hardware RT and native acceptance. Do not merge main.
