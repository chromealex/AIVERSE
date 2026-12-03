# TerraWeave Geometry Clipmap — stage 6c7h2

Branch: `integration/terraweave-macro-20261130`. Parent: `e977df3bdacf0fbb9b9c0d16590619fd5ca730b6`. Keep isolated from main.

## Implementation
- Shared LumaSceneCasters types and CPU-only appendLumaRigidModelCasters read the existing finalized retained Model vertex/index ranges and exact ModelDraw/node transform. No collision proxies, no new mesh or GPU resource. Strict ordinary rigid opaque casters only; missing retained geometry, deformable/skin/morph, alpha/graph and analytical relief profiles fail closed. No color approximation (visibility only).
- WorldScene explicitly opts into existing uploadModel geometry retention through manifest retainLumaCasterGeometry (default off). Existing shared model ownership and reservation remain. Enumerates actual resident rigid model draws with the same offset and instance transforms, requires LOD off and matches authored-ground suppression to actual runtime resident replacement cells. Corrects the existing authored-ground skip predicate to use actual terrain model presence rather than the forest-only terrain height snapshot.
- TerrainMutationCoordinator can opt into retained CPU visual geometry before first residency. Retention follows the actual committed visual/adaptive LOD model across publish/replaceVisual and reuses the draw's presentationTransform. The existing GPU/collision swap and residency rules are unchanged.
- GeometryClipmapLumaPublicationRequest optional synchronous additionalCasters source sees the exact certified immutable mask and remaining caster budget after selected terrain and external casters. makeTerraWeaveWorldLumaCasterSource collects WorldScene and unsuppressed runtime visual fallback, validates same tile scale and presentation origin, and skips selected terrain before CPU enumeration. The host must still explicitly certify and supply every other caster owner, excluding the automatic ones. No callback kept after publication.
- Expanded paged mode from 6c7h1 remains optional; CPU geometry retention/collection consumes bounded work and memory but not sparse GPU upload. Default production path is unchanged except the authored-ground skip correction.

## Verification
Added retained rigid source transform, atomic budget and invalid index, alpha refusal, non-casting and missing CPU regression cases to geometry_clipmap_gpu_contract. Source-level edit checks only; repository CTest, catalog, native Metal/Vulkan, visual and performance acceptance NOT RUN.

## Remaining
Actual selected runtime LOD/STRATA/GPU-driven dynamic model caster extraction (current automatic path requires model LOD off), complete vegetation/building/cave/dynamic owners, GPU sparse page upload, streamed world-scale visibility, nonzero undisplaced morph, indirect GI/material albedo, hardware RT and analytical MACRO parity, production routing and native acceptance. Do not merge main.
