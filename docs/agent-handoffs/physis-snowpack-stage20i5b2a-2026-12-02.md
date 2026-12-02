# PHYSIS / TerraWeave / MACRO Stage 20I5B2a — canonical planetary contact track field

Base: `be279371ac3102156bcdd94208e9426bc683dfae`. Implementation and docs checkpoint: `aa4d2b7d4ba19ba01048f64a9228d1b73ed0d1cb`. Staging: `feature/macro-stage20i5b2a-planet-snow-20261202`; target: `feature/macro-microgeometry-20261130`. No main merge or release readiness claim.

## Delivered
- `TerraWeavePlanetSnowTrackLattice.h`: bounded sparse cell-centred fixed-point sampler using a supplied six-face orthonormal cube basis; production adapter consumes actual `game::kSphereFaces`, no dense expanded CubeSphere and no independently authored face table. Half-grid nodes average incident bins including zero for missing bins; 2 at edge midpoints, 4 at ordinary corners, 3 at cube vertices. Interpolation shares exactly equal values for exact chart aliases, including reversal/rotation. Q16 coarse chart coordinates include the closed upper boundary. Fine sides up to 2^23 with 2..1024 contact subdivisions; representable bin centres reproduce values exactly. Not an inverse-direction locator, analytic spherical area or continuous exact volume solver.
- `PlanetTrackChart::plan`: conservative complete support (four corners of each nonzero fine/mean sample, all incident parent cells); mean samples can require broader coarse halo. Reciprocal masks in local W/E/S/N order determined by physical neighboring cells, not guessed opposite index. Explicit 4096 marked-cell cap and reject-on-invalid; no camera/observer/streaming dependency.
- `TerraWeavePlanetSnowTrackField.h`: `freezePlanetSnowTrackField(world, substrate, maxMarked=4096)` requires same completed planet climate/contact tick and tick rate, valid sparse column/track records and exact live entity generation. Independent body IDs and immutable source substrate. Capture raw Q16 depth, approximate area-weighted mean by the existing PHYSIS integer bin areas, then build all-body plan under one shared bound. Rate-carry-only tracks do not create geometry; empty field/melt has no marks. `residualRaw`, `snowDepth`, `sameGeometry`, per-body `fineEdges` adapt to Terra's existing nested topology bits. Clamp correction to available coarse depth to avoid inventing snow and preserve dry-boundary continuity. No changes to canonical Surface, planet volume, snow persistence, existing tapered PHYSIS API or planar paths. Same source chart coordinate required for equal samples. No live consumer installed yet.

## Verification actually executed
Exact repository blobs: lattice `e822a76b22e81384769a3e485cc48f76a90e1b03`, standalone test `f0838c152bd5623c1735e9de2fe32f42d74159e1`. Both verified against locally compiled blob hashes after publication. Commands in isolated Linux directory:
```bash
clang++ -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all tests/terraweave_planet_snow_tracks_test.cpp -o /tmp/planet-track-clang && /tmp/planet-track-clang
g++ -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all tests/terraweave_planet_snow_tracks_test.cpp -o /tmp/planet-track-gcc && /tmp/planet-track-gcc
```
Both PASS with identical output: 144961 seam alias comparisons, 41760 boundary nodes, 4814 exact representable bin centres, 20 plans. Total 289922 aliases, 83520 boundary nodes, 9628 centres, 40 plans across both. The standalone fixture uses a literal copy of the canonical basis, not linked engine Sphere.cpp. Reciprocal flags, three-face corner averaging, mean halo, invalid basis/keys/bounds, empty plan and cap refusal covered. Git compare confirms no PHYSIS authority, Surface or existing planar source modifications. New CMake target `aiverse_terraweave_planet_snow_tracks_test`, CTest name `terraweave_planet_snow_tracks`.
Authored native `physis_snow_contacts` regression for actual committed ECS capture, same-tick rejection, exact recorded centre, body isolation, dry surface and malformed column refusal. **NOT RUN**. New field header `e36b6901d400c802aa94a3a662b41b3e06cc138c` was reviewed against fetched API source, not compiled as part of the full engine. No full checkout/build, merged-tree Mac quick gate, catalog generate/check/list, native CTest/Box3D, GPU, Studio, visual or performance acceptance executed. Existing roadmap item stays in progress; no verification status promoted.

## Next
20I5B2b: use the frozen field/marks to construct actual nested planet tiles with canonical rational seam coordinates, exact shared 3D sample positions, consistent radial outward winding, coarse/fine shared edges and explicit per-body material/collision budgets. Integrate with existing PlanetSnowTerrainPublication / PlanetTerrainCollision and GameView, use same triangle list for render/Box3D/GI and MACRO coating, reject unsupported detail/cave compositions. Prove tracks survive across body seams with native ECS+collision and GPU captures; no implicit new world authority. Then canopy snow, optimization and acknowledged NEREID meltwater delivery.

## Changed paths
- CMakeLists.txt
- engine/world/TerraWeavePlanetSnowTrackLattice.h
- engine/world/TerraWeavePlanetSnowTrackField.h
- tests/terraweave_planet_snow_tracks_test.cpp
- tests/physis_snow_contacts_test.cpp
- docs/macro.md
- docs/physis.md
- docs/terrain/TERRAWEAVE.md
- docs/features/macro-microgeometry.json
- skills/visuals/aiverse-macro/SKILL.md
- skills/world/aiverse-physis/SKILL.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/handoffs/macro-stage20i5b2a-plan-2026-12-02.md
- docs/agent-handoffs/physis-snowpack-stage20i5b2a-2026-12-02.md
- docs/handoffs/macro-stage20i5b2a-planet-snow-2026-12-02.md
