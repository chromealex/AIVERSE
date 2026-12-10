# NAV — pathfinding and navigation library (`engine/nav`)

NAV is the engine's one pathfinding and navigation library: `engine/nav`, namespace `aiverse::nav`, built on SPATIUM
(`engine/spatial`, spatial structures and queries only). It is integer / Q47.16 fixed-point code with fixed iteration
orders and tie breaks, so every result is the same on every machine of a match. Every algorithm has a GPU twin
(Vulkan, OpenGL ES and Metal from one shader body) that is checked against the CPU bit for bit.

Game rules (`movement.pathfinding`) are in [pathfinding.md](pathfinding.md); the rectangle navigation mesh is in
[navmesh.md](navmesh.md). This page covers the NAV stage 2 capabilities.

## Off-mesh links in every search

An off-mesh link is an extra directed edge between two places: a jump, a drop, a ladder, a door, a teleport. Links are
one-way or two-way, carry an integer cost and can be switched on and off at runtime. A disabled link, or one whose end
cell is blocked, is never used.

| search | how links enter | header |
|---|---|---|
| grid A* (whole or sliced) | `gridAStar(g, s, t, allowed, &links)`, `GridAStarQuery` | `GridPathfinding.h` |
| flow fields | `gridIntegrationField(g, goals, &links)`, `gridFlowDirectionsLinked` (codes: k, 8 + edge, none) | `GridPathfinding.h` |
| HPA* | `GridHpa::build(g, K, intra, &links)`: link ends become abstract nodes, the link an abstract edge | `GridPathfinding.h` |
| Theta* | `gridThetaStar(g, s, t, max, &links)`: a vertex reached over a link is never shortcut across it | `GridAnyAngle.h` |
| JPS | `gridJumpPointSearch(g, s, t, max, &links)`: link starts are jump points, link targets expand all 8 directions | `GridJumpPoint.h` |
| bidirectional A* | `gridBidirectionalAStar(g, s, t, max, &links)`: forward uses links leaving a cell, backward links entering it | `BidirectionalSearch.h` |
| LPA* / D* Lite | `reset(grid, s, t, &links)`, `setLinkEnabled(link, on)` repairs like a cell change | `IncrementalPath.h` |
| graphs (A*, Dijkstra, flow, hierarchy, region cache) | `withLinks(graph, links)` adds the enabled links to `neighbors()` | `GridLinks.h` |
| navigation mesh | `Mesh::setLinks({MeshLink...})`, `Mesh::findRoute(from, to, query, route)`: walk legs + link legs | `NavMesh.h` |
| point-to-point over any owner mesh, tick-by-tick traversal | `planWithLinks`, `beginLink`, `stepLinkTraversal` (moved from nav-links) | `OffMeshLinks.h` |

Paths report which steps crossed a link: `viaLink[i]` = link index + 1 for the cell entered over a link (grid
searches), `RouteLeg::isLink()` on the mesh.

**Heuristics.** A straight-line bound is no longer admissible once a teleport can shortcut it. `LinkHeuristic`
computes the exact shortest distance in the relaxed graph "free movement + every link" (one O(E²) Dijkstra over the
link edges per query), so `h(v) = min(base(v, t), min_e base(v, from_e) + W_e)` is admissible and consistent for every
on/off state of the links. Searches stay optimal: A*, JPS, bidirectional A*, LPA* and D* Lite return the cost of a
Dijkstra over cells + links. With no links every search keeps its previous results exactly.

**Areas.** `Query::areaMask` filters rectangles (and links) by area id for agent types (areas >= 64 always pass);
`Query::areaCost` scales travel cost per area.

**GPU.** `GridLinks::gpuSection()` is appended to the kernel's cost buffer (`GpuGridPathParams::extra.z/w`,
`GpuNavParams::extra.y/z`). Kernels walk the same sorted link lists and build the same `LinkHeuristic` per thread;
path cells entered over a link carry bit 31 (`kGpuPathViaLink`). Planners keep per-planner link switches
(`kGpuPlannerLinkChange | link`). The graph twin takes links through `packGpuGraph(withLinks(graph, links))`.

## Navigation-mesh generation

`engine/nav/NavMeshGeneration.h` builds a `nav::Mesh` from level triangles, Recast-style, on an exact integer
lattice (CPU and GPU agree bit for bit):

| Stage | What it does |
|---|---|
| snap | Triangles to a lattice of `sub` steps per column and `cellHeight` voxels; triangles steeper than `slopeRise/slopeRun` keep only their solid (area 0). |
| raster | Per column the exact height range of each triangle clipped to the column square (vertices, edge crossings, covered corners), merged into solid spans in triangle order (Recast span merge, area kept within `agentClimb`). |
| filters | Low hanging obstacles, ledges, low height (Recast rules; filtered areas are computed from the raw ones, so re-filtering is idempotent). |
| open | Walkable open spans (floor, headroom) and area boxes `GenBox` (area 0 blocks: dynamic obstacles; other values retag). |
| connect | First neighbour span with `agentHeight` headroom and at most `agentClimb` step. |
| erosion | Agent radius: chamfer distance (2 orthogonal, 3 diagonal) to the nearest unwalkable or disconnected span; spans closer than `2 * agentRadius` drop out. The unique fixpoint, so Gauss-Seidel (CPU) and Jacobi (GPU) agree. |
| regions | Walkable spans of one tile and one area connected both ways; id = 1 + smallest span slot. |
| contours | Boundary edges walked like Recast `walkContour`, each loop led by its smallest edge key, simplified (region changes kept, wall runs Douglas-Peucker with `contourError` quarter columns). |
| mesh | `nav::Mesh` over the walkable spans (`GenSource`, `flat = false`): rectangles, portals, A*, funnel, off-mesh links and areas as before. |

`NavMeshBuilder` owns geometry, static area boxes and obstacles: `build`, `addObstacle` / `moveObstacle` /
`removeObstacle`, `setTriangles(tris, changedColumns)`, then `update()` recomputes only the windows a change can reach
(`genWindows`: raster, filters +1, open, connections +2, erosion + radius + 2, regions and contours in whole tiles) and
refreshes the mesh tiles there. `digest()` of an updated builder equals a fresh build. Agent classes: one builder per
`AgentClass` (`withAgent(config, agent)`). Surface voxelization (as Recast): the hollow inside of a closed box is
walkable but not connected to the outside.

GPU twin `GpuNavGeneration.h`: one kernel per stage over the same word layout (`GenLayout`) and windows;
`gpuNavGenerate` drives region convergence (counter readback) and leader pointer jumping. The buffer stays on the GPU
between rebuilds. The final rectangle merge runs on the CPU `nav::Mesh`.

## Corridor following, steering, smoothing

`engine/nav/PathCorridor.h` follows a `Mesh::findRoute` route the way Detour's dtPathCorridor does, on rectangles:
`plan`, `corners` (funnel of the current walk leg; the last corner is flagged `kCornerEnd` or `kCornerLink`),
`movePosition` (moveAlongSurface with wall slide + "merge start moved": the corridor always starts at the agent's
rectangle; when the agent cuts a corner into a rectangle further along, the corridor enters it directly),
`optimizeVisibility` (raycast shortcut), `linkReady` / `completeLink` with `MeshLinkTravel` for off-mesh links,
`valid` (false after a mesh refresh: plan again). `smoothPath` cuts corners (Chaikin) only where the cut stays on the
mesh. `Mesh` gained `raycast`, `moveAlongSurface`, `surfaceY`, `corridorPoints`, `reversePortal` and `findPath(...,
via)` / `Route::via` (portal used to enter each corridor rectangle; link steps are `kRouteViaLink | link`).

`engine/nav/Steering.h`: Detour crowd steering in fixed point: `steerCornerDirection` (one corner: straight; two:
turn anticipation), `steerDesired` (arrival inside `slowRadius` of the end corner), `steerSeparation`,
`steerIntegrate` (acceleration limit), batch `steerAgents` (Jacobi over CSR neighbour lists from SPATIUM queries).
Turn anticipation swings outward before a corner; on narrow rectangle corridors steer with one corner.

GPU twin `GpuNavCorridor.h`: raycast / move (visited rectangles and portals), smoothing, steering, bit-identical.

## Circles: paths among circular obstacles

`engine/nav/CircleNavigation.h` finds exact shortest paths among circular obstacles at any angle (tangent visibility
graph). `CircleNavigation::build(circles, config, links)` grows every circle by `agentRadius`; `findPath(start, goal)`
returns `CircleRoute` steps: straight tangent runs, arcs around a circle (`circle`, `ccw`) and off-mesh link steps
(`link`). Nodes are the tangent points of the four bitangents of every circle pair and of the two tangents from every
free point (path ends and link ends); edges are tangent segments no circle cuts and arcs between neighbouring tangent
points no other circle crosses or covers. A* over the graph with the link-aware bound of `GridLinks.h`; links can be
one-way, two-way, switched with `setLinkEnabled`; `cost` 0 means the straight distance. Costs are integers in 1/256
units (lengths rounded up, the heuristic rounded down). Limits: 256 circles, 31 links per query.

Everything is computed on fixed tables (`CircleTables`, one slot per candidate), so the GPU twin
`GpuCircleNavigation.h` fills the same tables bit for bit (Q47.16, CORDIC atan2 in turns as `fxAtan2Turns`);
`CircleNavigation::route(tables)` searches tables read back from the GPU, or pack the graph with `withLinks` for the
GPU graph twin (`GpuGraphSearch.h`).

## Verify

- `aiverse_nav_links_tests`: every grid search with links against a brute-force Dijkstra over cells + links, sliced A*
  against whole A*, LPA* / D* Lite with cell changes and link switches, mesh routes (one-way / two-way / teleport /
  toggles / area filter), and the moved nav-links planner against a verbatim copy of the old code.
- `aiverse_nav_gpu_vulkan`, `aiverse_nav_gpu_gles`, `aiverse_nav_gpu_metal`: the link fixtures
  (`tests/render/nav_gpu_links_fixture.h`).
- `aiverse_nav_generation_tests`: exact raster bounds against brute force, scene expectations (floors, stacked
  floors, slopes, low ceilings, erosion), paths through the generated mesh, obstacle and geometry updates against fresh
  builds, contours and agent classes; GPU: `tests/render/nav_gpu_generation_fixture.h`.
- `aiverse_nav_corridor_tests`: corners equal findPath, following with steering to the goal, local correction,
  wall slide, links on the corridor both ways, raycasts against the rectangle union, smoothing, steering rules; GPU:
  `tests/render/nav_gpu_corridor_fixture.h`.
- `aiverse_nav_circles_tests`: no obstacle = straight line, one circle = analytic tangent + arc length, every route
  feasible, A* equals Dijkstra on random scenes, links (teleport through a wall of circles, disabled, one-way); GPU:
  `tests/render/nav_gpu_circles_fixture.h`.
- Without links: `aiverse_nav_search_tests`, `aiverse_nav_path_migration_tests`, `aiverse_tests
  nav_path_search_migration_golden`.
