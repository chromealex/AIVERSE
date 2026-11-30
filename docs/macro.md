# MACRO — Virtual Microgeometry

Status: Stage 1 CPU reference source, in progress. This is not a production renderer.
A virtual grain lattice allows materials such as sand, snow, dust, soil, gravel,
crystals, rust and other microgeometry to use a bounded, camera-dependent representation.
The design is genre independent, works in an arbitrary local surface frame, and
does not create an entity for every grain or a parallel physical world.

## Stage 1 native API

`#include "engine/render/Macro.h"`, target `AIVERSE::macro` (in-tree).
`aiverse::render::macro::Patch` is a read-only render snapshot: canonical surface ID,
absolute cell origin, power-of-two side length, profile, and local tangent frame.
One virtual grain per lattice cell; up to 32768^2 = 1,073,741,824 per patch.
`sampleGrain` is an O(1) CPU reference sample; identity is the tuple of surface ID,
seed and absolute lattice cell, not a 64-bit hash alone. Repartition and rebase
preserve attributes when the owner preserves this tuple and the cell scale.
Positions are local patch metres. The caller must handle curved surfaces,
surface discontinuities, render-origin precision and patch lifetime.
`planView` accepts per-pass matrix, camera, projection scale and budgets.
It returns disjoint quadtree regions, not draw calls. Each grain belongs to a
culled, aggregate or explicit region; each explicit region uses Point, Surfel
or Mesh. Aggregate retains the source material. Defaults .5, 2, 8 pixels are
starting thresholds, not profiled quality settings. A conservative bounding
sphere determines visibility and projected size; refinement is bounded by
node, region and explicit-grain limits. Unrefined regions fall back to aggregate.
It does not generate a billion particles, simulate them or render them.

```cpp
#include "engine/render/Macro.h"
using namespace aiverse::render::macro;
Patch p;
p.surfaceId = 42; // stable ID provided by the owning surface
p.sideCells = 32768;
p.profile.seed = 13;
ViewConfig view;
view.frustumCull = false; // reference example only; runtime uses actual pass matrix
view.orthographic = true;
view.pixelScale = 20000.f;
view.maxExplicitGrains = 4096;
ViewPlan plan;
if (planView(p, view, plan)) {
    // Consume metadata only. Renderer integration is NOT implemented.
}
```

## Owners and milestones

- MACRO: read-only material microgeometry, virtual page selection, render
  representations, quality budgets, procedural variation.
- Renderer3D and existing RHI: submission, GPU resource lifetime, material/depth/
  shadows/lighting/reflection integration; STRATA is reused for mesh detail where valid.
- TerraWeave: canonical terrain and soil; GRANULAR: ECS loose-solid state;
  PHYSIS: authoritative environmental fields; NEREID: water contact and flow;
  SpectraFX: detached dynamic effects. MACRO must never author their state.
- LENS: independent pass/camera plans. PRISMA: final scene effects, not grains.

Stage 2: shared scene/view budgets, GPU packing and deterministic generator,
actual draw path (CPU fallback, Metal and Vulkan first; no pretend draws).
Stage 3: depth-correct analytic surfels, micro-mesh instancing, point splats,
material shading, shadows, transition/coverage conservation and anti-aliasing.
Stage 4: surface binding (mesh/terrain/planet), asset persistence and ECS-derived
revision/dirty regions, GRANULAR/TerraWeave/PHYSIS/NEREID/SpectraFX adapters.
Stage 5: Studio, Inspector, MCP, skill and shader graph/material integration,
mobile/web fallback, examples, real device captures and performance evidence.

## Verification

Focused CTest: `macro_reference`. On macOS reuse a compatible build directory
on KINGSTON; configure the branch with tests enabled, then:
```sh
cmake --build /Volumes/KINGSTON/AIVERSE-builds/macro --target aiverse_macro_tests --config Release
ctest --test-dir /Volumes/KINGSTON/AIVERSE-builds/macro -C Release -R '^macro_reference$' --output-on-failure
python3 tools/skills/catalog.py check
```
The branch is not ready for main; no GPU/backend/frame or merged-tree gate has run.
See docs/features/macro-microgeometry.json for evidence status.
