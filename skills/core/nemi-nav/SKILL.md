---
name: nemi-nav
description: Use the Nemi NAV library (engine/nav) for path search, grid/graph/navmesh pathfinding, off-mesh links (jumps, ladders, doors, teleports) in every search, navmesh generation from triangles with tiled rebuild for dynamic obstacles, shortest paths among circular obstacles (circles algorithm, tangent graph), a composite planner with a different algorithm per map region, formations, flocking, multi-agent paths (cooperative A*, CBS), a path request scheduler with priorities, budget and cache, flow fields, JPS, Theta*, LPA*/D* Lite and ORCA avoidance, with GPU twins.
---
# NAV — pathfinding and navigation

NAV is the engine's one pathfinding and navigation library: `engine/nav`, namespace `nemi::nav`. It builds on
SPATIUM (`engine/spatial`, spatial structures and queries only) and is deterministic integer / Q47.16 fixed-point code.
Read `docs/nav.md` (algorithms, navigation mesh, the game map grid and caves); the `nemi-pathfinding` skill covers
game rules (`movement.pathfinding`).

## Rules
- Never write a private priority-queue search loop, flow field, funnel or avoidance solver. Keep your cost model,
  heuristic and labels and call NAV. If an operation is missing, add it here with a GPU twin.
- Every algorithm has a CPU reference and a GPU twin (Vulkan, GLES and Metal from one shader body via
  `engine/spatial/GpuComputeKernel.h`), compared in Fledge by `tests/fledge/kernels`; what a GPU must give is recorded there and
  replayed by `nemi_compute_gpu_vulkan` / `_gles` / `_metal`.
- Moving code into NAV keeps results bit-identical: prove it with a legacy comparison or golden hash.
- Pop order is part of the contract: `SearchFrontier` keeps std::priority_queue order; GPU heaps use a strict total
  order (key, then cell) so the order does not depend on the heap implementation.
- Do not draw two RNG values inside one call's arguments in tests or goldens (argument order differs between
  GCC and Clang).

## API
- Search core: `BestFirstSearch.h` (`SearchFrontier`, `runBestFirstSearch`, `runBestFirstSearchWhile` with
  Skip/Expand/Stop visits, `integerDijkstra`). Used by MapGrid A*/HPA* (flat and planet), flow fields, AI terrain
  routes, road graphs, map generator repairs, Lua `game.grid_path`, `core/Graphs.h`, traffic, tactics, volume and voxel
  navigation.
- Graphs: `GraphSearch.h`, `GraphHierarchy.h`, `GraphRegionCache.h`; in Fledge the package `graphs`; GPU `graph_field.fdg`
  (distance + next, equal to `buildGraphFlow`).
- Navigation mesh: `NavMesh.h` (`nav::Mesh`, funnel via `funnelCorners(gates, corners)`); GPU `nav_funnel.fdg`.
- Grids: the Fledge package `navigation` (`path` cheapest, JPS, Theta*, over regions, `distances`, `pull`, searches kept while the
  grid changes, `together` for agents that never meet). New searches on grids go to that package. GPU `grid_field.fdg` (fields, flow
  directions, fields inside clusters), `grid_paths.fdg`, `grid_planner.fdg` over the rows of `engine/fledge/grid_rows.fdg`.
- Line of sight with own step rules: `GridLineOfSight.h` (`gridLineWalk`, `stringPullIndices`, used by MapGrid string pulling).
- Local avoidance: `fledge::keepClear` in `engine/fledge/Crowd.h` (ORCA, rules in `crowd_rules.fdg`, used by `engine/game/Avoidance.cpp`);
  GPU `GpuOrca.h`.
- Off-mesh links (`GridLinks.h`): `GridLinks` (directed edges, on/off), `LinkHeuristic` (admissible bound with
  teleports), `withLinks(graph, links)` for graph searches. Grids, volumes and spheres of the package take
  `navigation.link`; `link_rows.fdg` writes them for a kernel. Mesh: `Mesh::setLinks`, `Mesh::findRoute` (walk and link
  legs), `Query::areaMask`. Point-to-point planner and tick traversal: `OffMeshLinks.h` (moved from nav-links).
- Mesh from triangles: `nav::buildGroundMesh` (`NavGround.h`) over the Fledge package `navigation/ground`; `GroundSettings`, `GroundBox`.
  Code in Fledge uses the package itself, which also changes a mesh in place.
- Following and steering: Fledge packages `navigation/corridor` and `navigation/crowd`; the engine has no copy.
- Circles: Fledge package `navigation/circles`; the engine has no copy.
- Composite planner (`CompositePlanner.h`, ready regions in `tests/libraries/nav_composite_regions.h`): regions with their own algorithm (grid, navmesh,
  any callback), `compositeGridTransitions`, links, `markDirty(region)`, `findPath`; GPU via
  `prepare()` + `graph_field.fdg`.
- Groups: `engine/fledge/Crowd.h` (`formation` line / box / wedge / loose, `formationSlots`, `formationSlot3D`, `flock`); ways of agents
  that never meet: package `navigation/together`. GPU twin `groups.fdg` (flock, slots, meetings of pairs).
- Volume (free 3D space): `VolumeNavigation.h` (`VolumeGrid`, `buildVolumeGrid`, `volumeLineClear`,
  `findVolumePath(grid, start, goal, maxExpanded, smooth, links)`; moved from the bots library, links over cell
  indices). GPU twin `volume_paths.fdg`.
- Sparse 3D source: `navigation/volume` of Fledge (8x8x8 bricks free / solid / mixed, background for absent bricks), made by
  `engine/fledge/brick_rows.fdg` from values in bricks (`of_bricks`) or a tree of voxels (`of_voxels`); `words` for the GPU.
- Searches in 3D: `engine/fledge/SpaceWays.h` (package `navigation` of Fledge): `spaceWays` (`Cheapest`, `Free`, `Lazy`, `Regions`,
  `RegionsExact`), `spaceField` (costs and next cells for a group, `SpaceArea` bounds it), `spaceSight`, `spacePull`. Ask for many ways
  in one call: each call prepares the space. Kernels `brick_paths`, `brick_field`, `sparse_paths`,
  tested in Fledge by `tests/fledge/kernels/spaces.fdg`.
- Planets without a map grid: Fledge packages `navigation/sphere` (`path`, `far_path` for far goals, `distances`, `walk`, `pull`) and
  `navigation/sphere_route` (round turns, places, headings, `follow`) over the cells of `spatial::GeodesicSphere`. GPU `cell_search.fdg` over the
  tables of `engine/fledge/sphere_tables.fdg`, `sphere_levels.fdg`, `sphere_lines.fdg`, `sphere_route.fdg`.
- Scheduling. Asynchronous requests of any caller: `PathRequestQueue.h` (`tick` for whole searches,
  `tickJobs` for resumable ones, `status` / `cancel` / `setPriority`, versioned cache); resumable ways over
  cells `fledge::MapSearch`. The map grid's `requestPath` / `servePathRequests` split `findPath` (`beginPath` / `stepPath`)
  over ticks; GPU batch: `cell_search.fdg` over `map_tables.fdg`.
- Game unit paths on the scheduler: rules `movement.pathRequests: "async"` (`pathBudget` searches per tick, `pathAging`).
- ORCA on the GPU in the web game: rules `movement.avoidanceTiming: "pipelined"` (velocities one tick later, solved between ticks by the async GPU twin; CPU when it is late; docs/webgpu.md W6d).
  Waiting requests live on the unit (`Mobile::pathWait`), `GameCore::servePathWaits` runs them through a fresh
  `PathRequestQueue` each tick, so saves / replays stay exact; default `"sync"` is unchanged. Test `async_unit_paths`.
- Ways over the cells of a map, flat or on bodies in space: `engine/fledge/MapWays.h` (`map_steps.fdg`, `map_ways.fdg`,
  `map_flow.fdg`). The caller's rules become one byte of possible steps per cell (`mapSteps`, `mapRoundSteps`), then
  `mapWay` / `MapSearch`, `MapDoors` + `mapRoute` over tiles, `mapCosts` / `MapField` / `mapDown` for fields. GPU twin
  `cell_search.fdg` over the tables of `map_tables.fdg` (`cells`, `tile`, `back`, `doors`, `route`), one thread per query.

## Verify
- `nemi_nav_composite_tests` (composite planner: grid and mesh regions, links, dirty regions).
- `nemi_nav_generation_tests` (navmesh generation, tiled rebuild == fresh build).
- `nemi_nav_links_tests` (links of the navigation mesh; moved nav-links planner vs legacy copy).
- `nemi_nav_search_tests` (ORCA, line test and string pulling vs the former code), `nemi_nav_path_migration_tests` (header searches
  equal the pre-migration code), `nemi_tests nav_path_search_migration_golden` (game searches, golden hashes).
- Kernels: `python3 tools/fledge/kernel_tests.py grids cells crowds graph_ways spaces sphere_walks` against the packages; a GPU: `nemi_compute_gpu_*`.
- ORCA on a GPU: `nemi_nav_gpu_vulkan`, `nemi_nav_gpu_gles` (`EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1` on
  software Mesa), `nemi_nav_gpu_metal` on Mac.
- `python3 tools/layers/check_layers.py`: engine never includes libraries.
