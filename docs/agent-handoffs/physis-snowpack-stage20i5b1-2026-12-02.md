# PHYSIS / TerraWeave / MACRO Stage 20I5B1 — physically triggered nested snow tiles

Base: `9a08c3a18975d29b5a78508371fd647fa6bb8d74`. Implementation checkpoint: `cba3af2c5da3fb1d091a60d54b4a84a4909a32f2`. Staging: `feature/macro-stage20i5b1-snow-refinement-20261202`; target: `feature/macro-microgeometry-20261130`. No main merge.

## Delivered
Opt-in planar physical snow refinement based on existing committed sparse contact depressions. Shared coarse/fine boundary topology, existing render/SpatialWorld/Box3D/LumaWeave triangle consumers, compatible MACRO optical buckets, dirty updates and reserved collider IDs. No additional PHYSIS snow state or mass authority, no camera-dependent physical mesh resolution.

## API and ownership
- `TerraWeaveSnowRefinement.h`: topology-neutral integer nested chart generator. Base vertices per side 2..129, factor 2..8, fine=(base-1)*factor+1 <=129. Four edge bits W/E/S/N describe canonical fine segments. Every unrefined boundary collapses surplus fine indices to coarse indices; omit zero projected-area triangles. Exact count = 2*(fine-1)^2 - numberOfCoarseEdges*(fine-base). Tested +Y winding, projected area, manifold edge multiplicities and exact boundary segments. Not a new terrain authority or a GPU-only LOD.
- `SnowRefinementPlan`: immutable derived complete sparse tile map; support rectangles from all committed centimetre track depression samples, including interpolation halo and negative coordinates. Mark both tiles when support intersects their common edge, irrespective of active pins/observers. Validate reciprocal edge masks; absent tiles use base grid. Max marked 4096, explicit collision world extent. Reject oversized/invalid plan before publication; no camera-adaptive fallback.
- `SnowTerrainBinding(SnowRefinementConfig)`: default factor=1 preserves previous uniform path. Set factor 2..8, reservedIdsPerTile >= 2*(fine-1)^2 and <=65534, maxMarkedTiles <=4096. Example base 33, 16m tile, factor 4 gives fine129, 12.5cm spacing, reserve >=32768 IDs per tile. Config/ID reservation immutable during coordinator lifetime. Existing native frame driver accepts this binding without a new runtime or per-tick schema. Host explicitly allocates disjoint stable collider ranges, keeps physical pins independent of camera culling and original collision authority disabled. Hold reader exclusion across incomplete publication.
- `TerrainMutationCoordinator::setHeightOverlay` accepts optional plan, queues changed resolution/edge masks along with ordinary dirty halos. `publishVisible` preflights all needed and retained leases, max reserved ID block overlap, foreign colliders in unused space, and conservative old/new high-water triangle budget <=4M before any model/collider publication in that call. Reuse preflighted starting ID for actual patch publish. Existing per-tile transactional collision swap and RHI idle wait remain; multi-tile publication still exclusive-reader/retry, not global rollback.
- `TerrainPatch` adds transient snowBaseResolution/snowFineEdges; `composeTerrainHeightOverlay` uses the exact nested index stream and existing sampled heights/depth, one triangle list for model, SpatialWorld, existing Box3D publisher and LumaWeave. MACRO material bucket classification follows the same stitched indices (no missing/extra triangles). Resident metadata prevents stale topology. Uniform/non-snow/cave paths unchanged. GI recognizes the exact nested count and uses original world-space collision triangles. NavMesh remains continuous-offset sampled, not triangle-exact. Zero marks returns base grid; rollback force rebuilds. Existing PHYSIS SWE, depth and contact codecs unchanged.
- Limitations: whole marked tiles rather than arbitrarily local sub-tile tessellation. Configured maximum may miss narrow traces, and geometry remains a sampled approximation. No native profiling; correctness-first staged SpatialWorld copies and resource-idle waits remain. New reservation/budget rejection is deliberate. No implicit cave/detail composition, actual planet fine mesh seam integration, canopy snow, or NEREID meltwater delivery.

## Verification actually executed
Exact repository blobs `engine/world/TerraWeaveSnowRefinement.h` 8a02d80cd1e2f6741fa695cd24a20a2dfce7fc5f and `tests/terraweave_snow_refinement_test.cpp` 3c5c159e477b2325c53b89205f781f5baa1a650f compiled and ran on Linux:
```bash
clang++ -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all tests/terraweave_snow_refinement_test.cpp -o /tmp/snow-refinement-clang && /tmp/snow-refinement-clang
g++ -I. -std=c++20 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all tests/terraweave_snow_refinement_test.cpp -o /tmp/snow-refinement-gcc && /tmp/snow-refinement-gcc
```
Both printed identical: Snow refinement PASS: 736 stitched meshes, 3709504 triangles, 2000 randomized plans, exact shared boundary and area. Total 1472 meshes, 7419008 triangle visits, 4000 random plans across two compilers. All 16 masks for admitted tested base/factor combinations, edge segment multiplicity, area and orientation, symmetric negative-coordinate and corner plan, invalid mask/coverage/reservation tests. Git blob hashes verified after publication. This is a standalone projected integer topology oracle, not full native 3D terrain acceptance.
17 source/identity checks PASS (exact hashes, untouched snow authority, patch geometry, MACRO and GI index/count, immutable contact-derived policy, topology invalidation, ID reservations/high-water, native fixture and CMake anchors).
Authored native `terraweave_review_fixes` regression for actual PHYSIS pressure-contact derived plan, exact 3D fine/fine and fine/coarse boundaries, overlapping/foreign collider ID refusal before publication, unmodified far tile, same triangle count for model and GI, rollback to base. **NOT RUN**. Full CMake/engine build, Box3D, Metal/Vulkan, Studio, catalog, actual native visuals/performance NOT RUN.
CTest targets `aiverse_terraweave_snow_refinement_test`, `aiverse_terraweave_review_fixes_test`. Run existing snow and native Box3D regressions in the configured external Mac build when feature work is complete.

## Next
20I5B2: canonical CubeSphere fine contact tracks across seams, fine planetary mesh/collision and material mapping. Then canopy snow, optimize physical tile updates/LOD and deliver acknowledged meltwater to NEREID. No claim that entire 20I5B is complete.

## Changed paths
- `CMakeLists.txt`
- `docs/macro.md`
- `docs/physis.md`
- `docs/terrain/TERRAWEAVE.md`
- `engine/render/TerraWeaveTerrainPatchRender.h`
- `engine/world/GiWorldGeometryBridge.h`
- `engine/world/TerraWeaveSnowRefinement.h`
- `engine/world/TerraWeaveSnowTerrainBinding.h`
- `engine/world/TerraWeaveTerrainPatch.h`
- `engine/world/TerraWeaveTerrainRuntime.h`
- `skills/visuals/aiverse-macro/SKILL.md`
- `skills/world/aiverse-physis/SKILL.md`
- `skills/world/aiverse-terraweave/SKILL.md`
- `tests/terraweave_review_fixes_test.cpp`
- `tests/terraweave_snow_refinement_test.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/agent-handoffs/physis-snowpack-stage20i5b1-2026-12-02.md`
- `docs/handoffs/macro-stage20i5b1-snow-refinement-2026-12-02.md`
