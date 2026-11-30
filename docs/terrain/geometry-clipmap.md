# Geometry Clipmap — TerraWeave presentation

Status: stage 1, topology and camera-plan source implemented. GPU height
sampling, runtime draw integration and native acceptance are not implemented yet.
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
No GPU path or visual acceptance exists yet.
