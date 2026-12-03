# PHYSIS / TerraWeave / MACRO Stage 20I5B2b1 — physical planetary contact triangles and collision source

Base: `e95c257c2f270086606200829d385064cca82216`. Implementation and docs checkpoint: `a959794d59b87b27dfdf7218f4ac1b63b663272d`. Staging: `feature/macro-stage20i5b2b1-planet-snow-mesh-20261202`; target: `feature/macro-microgeometry-20261130`. No main merge.

## Delivered
- `TerraWeaveSnowNestedGrid.h`: extract shared nested topology; old planar signatures and 8x admission retained. Explicit limited overload permits ratios up to 128, vertex grid <=129. Exact triangle count, edge collapse, degeneracy omission, consistent outward CubeSphere winding. 
- `TerraWeavePlanetSnowMesh.h`: standalone Q16 body-local mesh generator for one marked coarse cell. Preserve the existing actual (00,11) chord diagonal, interpolate coarse top and existing physical depth using integer barycentric weights and signed half-up rounding, then apply bounded contact residual along canonical radial up. Retain depth and local UV with each referenced vertex; no unused collapsed vertices. Powers of two 2..128, no camera or render input, reject malformed/inverted/degenerate geometry. Shared mesh indices are suitable for subsequent render/GI/material consumption.
- `PlanetSnowFineMeshSet.h` / `TerraWeavePlanetSnowFineSurface.h`: opt-in `freezePlanetSnowFineSurface(world,substrate,PlanetSnowFineConfig,previous)` composes the existing committed coarse snow and seam-continuous contact field at the same tick. Default factor 16; max 4096 marked cells, 4M fine triangles, body face size 2..512 and existing body-local radial bound. Preflight total before fine mesh allocation. Canonical rational chart aliases selected before direction and residual queries; all shared sampled boundary positions and physical depths compared, corners incident to unmarked cells must stay coarse. Reuse unchanged cell meshes and complete fine identity; empty track field restores coarse path. No new persisted state or PHYSIS volume mutation.
- `PlanetTerrainCollision::publish` accepts optional shared fine set on the same coarse Surface. Replace coarse triangles only for marked cells, weld exact Q16 positions within original collision tile, retain unchanged handles by coarse heights and fine-cell identity. Coarse path unchanged. Enforce existing Scene caps (65536 vertices/131072 triangles per tile) and outward nondegenerate float geometry before native writes. Existing per-body transactional creation/retry, pin sets and handle retirement preserved; no overlapping physics owner.
- `PlanetSnowTerrainPublication::publish` requires explicit `acceptsFineMesh=true` before any fine native writes, validates fine snapshot, uses fine identity in epoch retry lease, passes same fine snapshot to renderer callback, and tracks previously affected bodies for melt/rollback. Multi-body/render publication still requires exclusive readers and retry quarantine, not global rollback.
- GameView currently refuses/quarantines any fine snapshot rather than silently displaying the old coarse triangles. **No production fine renderer, GI, MACRO material binding or visual acceptance in this stage.** The explicit opt-in native regression uses a test oracle callback only.

## Verification actually executed
Standalone exact Git blobs copied into an isolated Linux directory and compiled using BOTH Clang and GCC:
```bash
for CXX in clang++ g++; do
  for T in terraweave_planet_snow_mesh_test terraweave_snow_refinement_test; do
    "$CXX" -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic \
      -fsanitize=undefined -fno-sanitize-recover=all tests/$T.cpp -o /tmp/$T && /tmp/$T || exit
  done
done
```
Both mesh runs PASS: each 672 stitched meshes, 4146624 triangle visits, 3132 shared synthetic cube edge segments (all six faces, seven factors 2..128, all 16 masks, outward winding, actual seam segment matching on uniform edge masks, mixed factor corner, malformed/degenerate rejection). Both old planar topology reruns PASS: each 736 meshes, 3709504 triangles, 2000 randomized plans. Combined 2816 meshes, 15712256 triangle visits, 6264 synthetic cube edge segments and 4000 randomized planar plans. Exact Git blob hashes verified against the locally compiled files after publication:
- nested grid `ce6f3321dcacd09f32aa68c4584233a027fcffa7`
- mesh kernel `3abcfe7e11761f32df4fb7fc37ff122a47cebc3a`
- mesh fixture `3ac18ad12610f954b8cbee9629c2d1c45d65684a`
- planar wrapper `29173cf3b3a247675239019d9842c635c607cd1b`
- unchanged planar fixture `3c5c159e477b2325c53b89205f781f5baa1a650f`
New CMake target `aiverse_terraweave_planet_snow_mesh_test`, CTest name `terraweave_planet_snow_mesh`. Extended optional real Box3D fixture `terraweave_planet_snow_collision` with committed PHYSIS seam contact, capture tick guard, same-water check, budget refusal, seam neighbor mesh, explicit fine consumer gate, raycast indentation, identity reuse, unchanged far handle and melt restoration. **Native fixture NOT RUN or compiled in full engine.** Actual CubeSphere direction+ECS adapter, full CMake, engine, Box3D, GPU, Studio, catalog, merged-tree Mac quick gate, visuals and performance NOT RUN. The standalone cube oracle is synthetic, not a linked spherical runtime test.

## Limits and next
Default 16x can undersample the 64-bin PHYSIS contact lattice; a 128x grid can sample 64 power-of-two bin centres, but total and per-tile budgets can reject heavy requests. Shallow snow below the existing coarse 1/16m offset quantization may not show fine relief. Chord interpolation is a physical coarse-triangle refinement, not a new curved surface or exact volume reconstruction. No auto pinning, sub-tile collider splitting or dirty streaming optimization yet. 
20I5B2b2: integrate immutable fine mesh in the native PlanetRenderer/GameView with exact replacement of affected leaf chunks, forced leaf descent and no morph over fine geometry, independent collision residency, proper bounds/retirement, reject detail/cave conflicts, same triangle positions for GI and material buckets; use the existing MACRO coating policy. Real renderer/Box3D/GPU captures and acceptance after source feature work. Then canopy snow, optimization and acknowledged NEREID meltwater delivery.

## Changed paths
- CMakeLists.txt
- engine/world/TerraWeaveSnowNestedGrid.h
- engine/world/TerraWeaveSnowRefinement.h
- engine/world/TerraWeavePlanetSnowMesh.h
- engine/world/PlanetSnowFineMeshSet.h
- engine/world/TerraWeavePlanetSnowFineSurface.h
- engine/world/TerraWeavePlanetSnowSurface.h
- libraries/include/aiverselib/world/PlanetTerrainCollision.h
- libraries/include/aiverselib/world/PlanetSnowTerrainPublication.h
- engine/view/game/GamePlanetView.cpp
- tests/terraweave_planet_snow_mesh_test.cpp
- tests/terraweave_planet_snow_collision_test.cpp
- docs/macro.md
- docs/physis.md
- docs/terrain/TERRAWEAVE.md
- docs/features/macro-microgeometry.json
- skills/visuals/aiverse-macro/SKILL.md
- skills/world/aiverse-physis/SKILL.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/handoffs/macro-stage20i5b2b1-plan-2026-12-02.md
- docs/agent-handoffs/physis-snowpack-stage20i5b2b1-2026-12-02.md
- docs/handoffs/macro-stage20i5b2b1-planet-snow-mesh-2026-12-02.md
