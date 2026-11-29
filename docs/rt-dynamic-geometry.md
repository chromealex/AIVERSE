# Ray tracing scene: dynamic geometry, terrain, vegetation, custom renderers

The hardware ray tracing scene (`engine/render/RtScene.h`, `Renderer3D::setRayTracingScene`) holds what
RT reflections (PRISMA `rayTracedReflections`) and the debug views trace. This page covers the geometry that
is not a plain rigid model: deforming characters, terrain chunks, trees and grass, and geometry of custom
renderers. Everything here is genre-independent engine code (NO GENRE SPLIT) and costs nothing while the RT
scene is off.

## Deforming geometry (skinning, morphs, baked animation, VIVID)

Any `drawModel` primitive that the raster deforms in the vertex shader is traced through a **pose buffer**:

| Raster path (ModelShaders.h) | RT pose job (`RtDeform`) |
|---|---|
| `SKINNED`: joint palette from `ModelDraw::nodeWorld` | `kRtDeformSkin`: the same `paletteMatrices` rows |
| `BAKED`: `Model::baked.tex` rows A/B + mix from `ModelDraw::baked` | `kRtDeformBaked`: the same rows, palette slot -> joint |
| `MORPH`: sparse weights (`ModelDraw::pose` or node weights), deltas in `Model::morphTex` | `kRtDeformMorph`: the same weights and texels |
| `ModelDraw::vertexOverride` (VIVID face morphs, Metal) | source stream = the override, then skinning as above |

- `RtDeform` (`engine/render/RtDeform.h`) owns one Storage buffer per drawn object (60-byte `ModelVertex`,
  model-relative indices, the layout of `Model::vb`) and a compute kernel (GLSL + MSL) that writes the pose:
  morphs first, then linear blend skinning. Positions, normals and tangents are deformed; UV, colour, joints
  and weights are copied. The RT instance record points at this buffer, so hit shading reads normals and UVs
  of the traced pose, never of the bind pose.
- The BLAS belongs to the object (not to the mesh) and is built with `kAccelAllowUpdate`. RtScene calls its
  **pose updater** right before the BLAS build or refit it encodes; the updater dispatches the pose job. A
  pose that did not change (hash of the joint rows / baked rows / morph weights) is neither recomputed nor
  refit, and the TLAS stays untouched.
- Budget (`Renderer3D::setRayTracingRefitBudget`, `RtSceneSettings`):
  - `maxBlasRefitsPerFrame` (32): the rest waits; the longest overdue object goes first, then the nearest.
  - `refitFullRateDistance` (16 m): nearer objects refit every frame, farther ones every
    `ceil(distance / refitFullRateDistance)` frames, at most `refitMaxInterval` (8).
  - `rebuildAfterRefits` (120): a full BLAS rebuild after that many refits (refit BVHs degrade as the pose
    drifts from the build pose); a refit the device refuses is replaced by a rebuild as well.
  - Pose buffers are charged to the device's `GpuAllocationBudget` (refused = the object stays untraced) and
    retired through the GPU fence when unused for longer than the BLAS eviction.
- Stats: `RtSceneStats::deformingInstances`, `blasRefitsThisFrame`, `refitsDeferred`,
  `deformRebuildsThisFrame`, `blasRefits`, `deformRebuilds`, `poseUpdates`, `skippedPose`;
  `Renderer3D::rayTracingDeform()->stats()` (dispatches, buffers, bytes).
- Bounds for the distance selection: skinned primitives use the bind bounds through every palette matrix;
  morphs widen the bind bounds by half; baked clips (matrices only on the GPU) double them.
- A compute vertex stream is traced only where the raster accepts it (today: Metal, not static, not baked),
  so nothing appears in reflections that is not drawn.

## Terrain

`TerrainRenderer` (`engine/view/game/GameTerrainRender.cpp`, the RTS / heightfield terrain drawn through
`drawCustomOpaque`) adds every resident chunk to the RT scene while it is on:
- one source per chunk, **coarse LOD** (CDLOD level 2 = 4-cell steps when built, else the nearest built
  level), visible or not, so hills behind the camera appear in reflections; streaming follows the chunk
  geometry (only resident chunks, the traced detail LOD is kept resident like a drawn one);
- vertices are the chunk vertices themselves (36 bytes: position, normal, RGBA8 colour, morph data), world
  space, traced with the Mesh vertex layout;
- **hit material (simplification):** the chunk vertex colour (the cell-kind colours of the classic tier) lit
  with the terrain roughness (`terrain.pbrRoughness` with PBR, else 0.9). Splat layers, cliff textures and
  normal maps are not sampled at hits.

TerraWeave terrain patches, Caverns meshes, Horizon HLOD and forests draw through `drawModel`, so they are
already rigid RT sources.

## Trees and grass

- Arbor / TerraWeave trees (`ArborForestAdapter::submit`) draw through `drawModel`: trunks and branches are
  opaque (mask bit0), leaves with `AlphaMode::Mask` are alpha-tested (mask bit2, non-opaque BLAS; the ray
  query kernel runs the alpha test with the material cutoff). Every copy of a species shares the BLAS of each
  primitive and is a separate TLAS instance; branch wind poses (`nodeWorld`) only change instance transforms
  (TLAS refit).
- Grass (`GrassPatchRenderer`, and grass-habit flora in `ArborForestAdapter`) is marked `kDrawRtFoliage`
  (`RtSourceClass::Foliage`) and stays out of the TLAS unless `Renderer3D::setRayTracingFoliage(true)`.
  Any renderer can mark its own dense small plants the same way.

## Hooking up a custom renderer

Geometry drawn through `drawCustom` / `drawCustomOpaque` is invisible to the RT scene until its renderer
publishes it. Two ways, both frame-scoped and free while RT is off:

1. **In the draw call** (after `beginScene`, before `render`), as TerrainRenderer does:

```cpp
if (renderer.rayTracingSceneEnabled()) {
    render::RtSourceItem s;
    s.owner = this;                          // identity only, never dereferenced
    s.ownerRevision = chunk.revision;        // bump when the geometry changes (new BLAS)
    s.objectId = stableIdOf(chunk);          // stable per object: TLAS row and history
    s.primitive = (uint64_t(vb.id) << 32) | ib.id;
    s.geometry.vertexBuffer = vb;            // Vertex / Index / Storage buffers on the GPU
    s.geometry.vertexStride = sizeof(MyVertex);   // position (Float3) at offset 0
    s.geometry.vertexCount = vertexCount;
    s.geometry.indexBuffer = ib;
    s.geometry.indexType = gfx::IndexType::UInt32;
    s.geometry.indexCount = indexCount;
    s.vertexLayout = uint8_t(render::RtVertexLayout::Mesh);   // normal at 12, RGBA8 colour at 24
    s.material = &myLook;                    // one RT material entry per distinct pointer
    s.meshRoughness = 0.8f; s.meshMetallic = 0.0f;
    s.mask = gfx::kAccelMaskOpaque;          // or kAccelMaskTransparent / kAccelMaskAlphaTested
    std::memcpy(s.world, world.m, sizeof s.world);   // column-major object -> world
    s.hasBounds = true;                      // object-space bounds: distance selection
    /* s.boundsMin / s.boundsMax */
    renderer.addRayTracingSource(s);
}
```

2. **A provider** registered once: `renderer.addRayTracingProvider(id, [this](render::Renderer3D& r) { ... r.addRayTracingSource(s); })`.
   It is called once per scene, only while the RT scene is on, right before the TLAS build. Remove it with
   `removeRayTracingProvider(id)` before its owner dies.

Rules:
- Vertex layouts the hit shader reads: `RtVertexLayout::Model` (60-byte `ModelVertex`: UV, tangent, the
  model material) or `RtVertexLayout::Mesh` (any stride >= 28 with the MeshVertex prefix: lit vertex colour
  x tint). Other layouts must be copied into one of these (for instance a small compute pass, as RtDeform).
- The buffers must stay alive until the GPU finished the frame (retire them through the fence, as
  TerrainRenderer's `retiredMeshes_`). The BLAS copies the triangles; a geometry change needs a new
  `ownerRevision` (or a deforming source with a pose updater).
- Water and particles are not traced (water is animated in the vertex shader; particles have no stable
  surfaces). Do not publish them.

## Tests

- `rt_scene_contract` (CPU): deforming BLAS flags, pose updater before build / refit, refit only on a pose
  change, refit budget and deferral order, distance rate, rebuild cadence, refused refit -> rebuild, pose
  refusal, foliage switch.
- `rt_dynamic_geometry_vulkan` (lavapipe): skinned quad pose changes move the ray hit (t 15 -> 13.1) with
  one BLAS build and refits; pose buffer positions / normals / UV; morph target; refit budget over 8
  objects; RtDeform copy mode; tree trunk bit0 / leaves bit2 with shared BLAS; grass switch; provider.
- `rt_terrain_vulkan` (lavapipe): terrain chunks in the TLAS, a ray hits the hill top, a mirror reflects
  the hill behind the camera with RT on, and the RT-off frame is deterministic.
