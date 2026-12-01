# TerraWeave Geometry Clipmap — stage 6c7k8c1

Branch: `integration/terraweave-macro-20261130`. Parent: `ec830f60196f7d597a141557c586388b5ff32a7d`.

## Implementation
### Stage 6c7k8c1 — canonical rigid canopy vertex motion

The checked CPU reference evaluates the actual built-in canopy wind graph
using retained vertex position/RGBA8 alpha, pre-offset rebased world
position, actual node/instance matrix and borrowed rigid draw parameters.
Object-space offset is applied before the same world transform, not a
second forest mesh or collision proxy. Only the canonical graph identity
is admitted; arbitrary ShaderGraph, skin/morph, baked/lightmap parameter
aliasing and alpha coverage still refuse. Explicit rigid LOD may now
retain its authored selection with this known topology-preserving graph.
The mixed roster only enables the reference while capturing the actual
Renderer3D ModelDraw, with a live Metal/Vulkan graph sampler route and
no competing baked GI, dynamic GI or environment. The borrowed renderer
proof is rechecked at seal/publication. Direct collectors default to
strict refusal. Parameter/coordinate ranges are bounded; native GPU
floating-point position parity is NOT yet verified. Hierarchical packed
WindRig, Horizon spatial/field graphs and alpha coverage remain pending.

## Files
- engine/render/ModelCanonicalVertexMotion.h
- engine/render/ModelHostRigidLod.h
- engine/render/Renderer3D.h
- engine/render/LumaRigidModelCasterSource.h
- engine/render/LumaModelDrawCasterSource.h
- engine/render/LumaMixedCasterRoster.h
- tests/render/rt_deform_visibility_caster.cpp
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
- Authored recording reference/zero-root/foreign graph/lightmap/invalid parameter refusal scenarios. Full repository build, CTest, catalog and native GPU position parity NOT RUN. Not a production switch.
- Next: packed WindRig data identity and exact normal/parameter evaluation, then native wind parity, alpha-mask coverage, Horizon and Caverns.
