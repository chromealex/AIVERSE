# PHYSIS / TerraWeave / MACRO Stage 20I5B2b2a — exact planetary snow leaf rendering

Base: `6e1a8aae9254c0fde022e73acc78a7fe30e62294`. Code and documentation checkpoint: `a598d7147c101cbfb41e26f89221f0d53fdd25c4`. Staging: `feature/macro-stage20i5b2b2a-planet-snow-render-20261202`; target: `feature/macro-microgeometry-20261130`. No main merge.

## Delivered
- `PlanetSnowRegionMesh.h`: bounded reusable chart-region assembler, 1..16 cells per side. Fine cell triangle indices replace, never overlay, the original coarse diagonal. Exact Q16 body-local points, snow depth and absolute face coordinates; weld by chart coordinate, reject disagreement, malformed/inverted triangles and over 65536 vertices/131072 triangles per region. Validate complete six-face leaf cover (no holes, overlaps or silently omitted odd-size quadtree strips).
- `PlanetSnowFineMeshSet.h::buildPlanetSnowSurfaceRegion` reads the existing fine set and immutable substrate. The coarse source uses the exact existing Box3D fixed CubeSphere corners and triangle diagonal; validates original/coarse corner aliases, radial bounds and depth. No independent terrain generator or authority.
- `PlanetRenderer::bindFineSnowMesh(fine,substrate,exclusive)` builds a complete replacement set for each affected body. Actual edge segment positions/depth compared across adjacent leaf boundaries and rotated CubeSphere aliases using integer cube-lattice keys. Candidate budgets: 4096 leaves, 4M total physical triangles (coarse+fine), 256 MiB staged vertex/index buffers, 262144 unmatched boundary segments per body; reject excess rather than degrade. The candidate budget does not include ordinary legacy terrain buffers or previous fine set, which may coexist until commit. Body-local Q16 -> float conversion matches Box3D; use existing vertex layout and pipeline, interpolated authored terrain color/splat/fog atlas, area-weighted normals from actual triangles. No extra physical mesh or material ABI. Stage allocations, verify reader exclusion and idle, discard staged buffers on failure, replace prior fine buffers only after successful candidate. Exact immutable identity and substrate reuse avoids uploads; changed complete identity rebuilds all affected leaves. GPU memory accounting includes replacement buffers. Shutdown and world reset require idle before retirement.
- Affected bodies render only the physical leaves; no skirts, parent/far-sphere fallback, CDLOD morph or approximate horizon culling. Conservative exact leaf frustum bounds, ocean projection uses the same buffers and transform. Other bodies retain legacy rendering. Height/flag/source changes mark installed fine buffers stale, direct stale draw refused. Cave selection/enumeration/capture/cut and authored/synthesized detail composition refused while affected fine geometry is active.
- `GameView::bindPlanetSnowSurface` now accepts fine snapshots at the existing serialized publication barrier, checks immutable geometry/substrate identity and detail/cave conflicts, invalidates pending frame leases before replacement, quarantines failed/stale attempts, and restores normal rendering when fine is cleared. Native host still must explicitly pass `acceptsFineMesh=true` to the existing PlanetSnowTerrainPublication and hold readers excluded until ready. No new ECS state or automatic application wiring.

## Verification actually executed
Exact standalone code and fixture plus both prior dependencies compiled and run on Linux, using Clang and GCC:
```bash
for CXX in clang++ g++; do
  "$CXX" -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic \
    -fsanitize=undefined -fno-sanitize-recover=all tests/terraweave_planet_snow_region_test.cpp \
    -o /tmp/planet-snow-region && /tmp/planet-snow-region || exit
done
```
Both PASS with identical output: 600 mixed regions, 1692484 exact source triangle comparisons, 851642 welded vertices. Across both: 1200 regions, 3384968 triangle comparisons, 1703284 welded vertices. Also exercised manifold edge counts, source order/coordinates, coverage holes/overlaps, shared depth mismatch, invalid index and over-cap refusal. Tested synthetic chart, not linked native Sphere/GameView. Verified exact local Git blob hashes against published files:
- `engine/world/PlanetSnowRegionMesh.h`: `4f4fcd2afb5663c78ccfc4bd0001447773c0b1b5`
- `tests/terraweave_planet_snow_region_test.cpp`: `5e7ebe2123ad436208948ba0ae852e0c1c67df80`
- prior mesh dependency `3abcfe7e11761f32df4fb7fc37ff122a47cebc3a`
- prior nested topology dependency `ce6f3321dcacd09f32aa68c4584233a027fcffa7`
11 source anchors checked for exact draw dispatch, shared projection, bounds, stale guard, retirement and cave conflict; source checks are not compilation.
New CTest `terraweave_planet_snow_region` (target `aiverse_terraweave_planet_snow_region_test`). Authored `planet_snow_leaf_publication` (target `aiverse_planet_snow_leaf_publication`) against actual PlanetRenderer and fault-injecting recording RHI: compare uploaded position/index bytes to physical regions for all six faces, identity reuse, failed allocation rollback, stale substrate and idle refusal, clearing and shutdown. **Native fixture NOT RUN or compiled in full engine.** Full CMake/engine/CTest, real GameView/Box3D draw parity, actual Metal/Vulkan, Studio, skill catalog generate/check/list, merged-tree Mac quick gate, visuals and performance NOT RUN.

## Limits and next
Conservative whole-body leaf replacement, not a production streaming or scalable camera-LOD optimization; large/odd topologies or expensive contact factors can be rejected. Normals are area-weighted within each leaf, not smoothed across leaves. Existing terrain material appearance is unchanged; snow coverage/depth is available in the shared region but not yet bound to the MACRO shading path. PlanetSurface-based picking, camera grounding, flora and existing GI remain coarse; do not claim these match fine collision. Explicit native host must keep readers paused during failed multi-owner publication and retry. 
20I5B2b2b: use shared region stream and actual view/body frame for LumaWeave geometry replacement, existing MACRO material/coating bucket integration, precise fine presentation surface queries, then native GPU/Box3D capture and acceptance. Optimize unchanged leaf reuse, dirty updates and safe far simplification after feature completeness; canopy snow and NEREID meltwater delivery remain.

## Changed paths
- CMakeLists.txt
- engine/world/PlanetSnowRegionMesh.h
- engine/world/PlanetSnowFineMeshSet.h
- engine/view/game/GamePlanetRender.h
- engine/view/game/GamePlanetRender.cpp
- engine/view/game/GamePlanetView.cpp
- tests/terraweave_planet_snow_region_test.cpp
- tests/render/planet_snow_leaf_publication.cpp
- docs/macro.md
- docs/physis.md
- docs/terrain/TERRAWEAVE.md
- docs/features/macro-microgeometry.json
- skills/visuals/aiverse-macro/SKILL.md
- skills/world/aiverse-physis/SKILL.md
- skills/world/aiverse-terraweave/SKILL.md
- docs/handoffs/macro-stage20i5b2b2a-plan-2026-12-02.md
- docs/agent-handoffs/physis-snowpack-stage20i5b2b2a-2026-12-02.md
- docs/handoffs/macro-stage20i5b2b2a-planet-snow-render-2026-12-02.md
