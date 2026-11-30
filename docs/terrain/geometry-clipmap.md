# Geometry Clipmap — TerraWeave presentation

Status: stage 2, topology, camera plan, revisioned CPU height pages and checked
RHI upload adapter implemented in source. Runtime shader draw, resource owner,
control map and native acceptance are not implemented yet.
The default terrain renderer is unchanged.

## Ownership

`engine/render/GeometryClipmap.h` is a C++20, graphics-backend-independent
presentation primitive for sampled X/Z heightfields. It owns neither heights
nor simulation, and does not include TerraWeave, a game module, ECS or RHI.
TerraWeave/Earthworks remains the authority for terrain; the existing fixed
collision, cave cuts, navmesh, GI geometry and soil revision contracts remain
intact. Each LENS observer can calculate a separate clipmap plan and reuse the
same templates. A future host must keep camera-dependent presentation strictly
separate from gameplay residency.

## Native API

- `GeometryClipmapSettings`: quarterCells (power of two, 4..64), 1..16
  levels, base sample spacing in integer centimetres.
- `GeometryClipmapTemplates(q)`: one immutable integer X/Z lattice and five
  index variants. Upload once per device/configuration in the future RHI host.
  `vertices()` and `indices(topology)` borrow spans valid for the template lifetime.
  The caller must keep templates alive; no GPU resource ownership is implied.
- `planGeometryClipmap(settings, cameraXcm, cameraZcm)`: allocation-free,
  per-observer plan with absolute world centimetres and topology IDs.
  Throws for invalid configurations or coverage outside +/-1e9 cm.
  Consume `active()` only from a valid plan returned by this function.

```cpp
#include "engine/render/GeometryClipmap.h"

using namespace aiverse::render;
const GeometryClipmapSettings settings{16, 8, 100};
const GeometryClipmapTemplates templates(settings.quarterCells);
const auto cameraA = planGeometryClipmap(settings, 0, 0);
const auto cameraB = planGeometryClipmap(settings, -4200, 9876);
// These are descriptors, not draw calls. Use each level's origin and spacing,
// shared lattice and selected index variant for a future heightfield shader.
for (const auto& level : cameraA.active()) {
    const auto vertices = templates.vertices();
    const auto indices = templates.indices(level.topology);
    // vertex X/Z world cm = level.origin + integer lattice * level.spacingCm.
}
```

## Geometry and seam contract

Each level is a 4q-by-4q square with a 2q-by-2q inner hole except level 0.
The sample step doubles outward. The centre snaps down to a multiple of
twice the level step; relative to its coarser neighbour, the finer centre
is offset by either zero or one coarse sample per axis. The ring hole is
selected from four possible offsets, so the union is gap-free in X/Z.

Odd outer-border vertices are removed from the indexed topology; degenerate
triangles are discarded. The remaining fine boundary segments exactly match
coarse hole segments, without skirts. A future height sampler must use the
same world-space sample at every shared edge vertex (including residency
fallback) to retain the seam in three dimensions. These are topological
seams, not a temporal geomorph or proof of GPU height parity.

Default q=16: 4,225 shared lattice vertices, eight level descriptors, five
precomputed index variants. The level plan has fixed capacity 16 and does
not allocate. No measured frame-time or draw-call improvement is claimed.
A ring is presently one indexed mesh, not a spatially culled group of tiles.

## Integration roadmap

1. **Stage 1:** immutable topology, signed-centimetre snapping and per-camera
   planning, plus CPU test source.
2. Stage 2: revisioned GPU height/control cache from the canonical Earthworks
   snapshot; dirty-page uploads, signed coordinates and missing-page policy.
3. Stage 3: RHI vertex displacement and draw integration, conservative bounds,
   height parity, temporal LOD morph and shadow/depth/secondary camera parity.
4. Stage 4: hybrid backend selection with existing adaptive terrain, one-quad
   flat patches, cave rims and STRATA. Never draw two representations of the
   same ground. Exclude clipped/non-heightfield topology from the regular path.
5. Subsequent stages: material palettes, detiling, displacement and MACRO,
   optional NEREID and planet adapters, LENS/Studio and performance acceptance.
   Existing scene owners retain their responsibilities.

The algorithm here is independently authored; no Terrain3D source or
Godot dependency was copied. Geometry clipmaps are a general published
terrain technique. The reference project is
https://github.com/TokisanGames/Terrain3D.

## Verification

`aiverse_geometry_clipmap_test` / CTest `geometry_clipmap` checks winding,
area, index ranges, manifold edges, exact world-space seam intervals, all
ring offsets, signed coordinates, invalid inputs and independent camera plans.

Native C++ build and CTest: NOT RUN at stage 1. An independent JavaScript
translation was executed during implementation, covering all 25 combinations
of five supported quarter sizes and five index variants for winding, area,
manifold edges and boundary intervals. This is not native test evidence.
At stage 1 there was no GPU path or visual acceptance.

## Stage 2: world height cache and observer atlas

`engine/render/GeometryClipmapHeightCache.h` owns a bounded LRU of 16x16
world-aligned sample pages keyed by spacing and signed page X/Z. Samples are
lazy and use the read-only canonical sampler. There is one page cache per
world; it does not depend on camera position. All cameras with matching sample
spacing can share pages. No gameplay or persistence state is stored in this
cache. No default height is fabricated if sampling fails.

`GeometryClipmapHeightStamp{epoch,revision}` identifies the stable world
snapshot. The host supplies a unique, never-reused epoch on restore/rollback
(including equal numeric revisions), base changes and world replacement. It
calls `advance` at a source barrier; sampling and uploads are owner-thread
operations against the same immutable snapshot. The cache keeps one complete
delta transition. An older view or missing delta triggers a full refresh;
a same-epoch revision rewind is rejected. Partial invalidation evicts
intersecting pages conservatively.

`prepareGeometryClipmapHeights` constructs a transactional batch against
the last successfully published per-observer window. Each level has a
(4q+1)^2 toroidal R32F slice in metres. The physical texel coordinate is
positiveMod(worldCm / spacingCm, side). Common samples remain in place when
the origin snaps. Only newly entering or dirty samples are uploaded. Wrapped
rectangles are split into physical non-overlapping rectangles. The current
planner scans a bounded mask on changed levels, does not scan unchanged levels,
and samples only the selected cells. Incremental-mask CPU cost, page-cache
miss cost and float precision at extreme elevations remain to be measured.

`publishGeometryClipmapHeights` validates the batch and publishes the new
window only after every transfer succeeds. A partial failure clears the
window; the existing renderer must remain the fallback until a complete
refresh succeeds. If the texel budget is insufficient, preparation returns
nullopt without changing the prior publication. Old publication may be used
only while its world stamp and coverage remain suitable; otherwise use fallback.

`engine/world/TerraWeaveClipmapHeightSource.h` binds Earthworks without
duplicating heights or changing soil. It validates ordered contiguous edit
revisions, expands dirty bounds conservatively by the source grid spacing
for bilinear sampling, and leaves a safe world-edge margin.

`engine/render/GeometryClipmapHeightRhi.h` specifies one nearest-sampled,
single-mip R32F Texture2DArray (one slice per level). It accepts a dedicated
host-owned texture and invokes checked Device::updateTextureRegion uploads.
Default q=16, levels=8: 135,200 payload bytes (about 132 KiB), excluding
backend overhead. This is a calculation, not measured GPU allocation.
The caller must prove exclusive write access: no pending GPU use or captured
reader, no active render pass, same dedicated texture/window pairing. On a
new texture clear the window before a full upload. The existing Device
allocation-budget/retirement owner must manage resource creation and lifetime.
There is not yet a production atlas owner, lease/ping-pong rotation, upload
scheduler or actual vertex shader draw. Unsupported backends retain fallback.

`aiverse_geometry_clipmap_height_test` / CTest `geometry_clipmap_height`:
source coverage of shared pages, scrolling, negative coordinates, dirty edits,
budget deferral, failure recovery, epoch reset, Earthworks interpolation and
RHI descriptor validation. No compiled native or hardware GPU test yet.
