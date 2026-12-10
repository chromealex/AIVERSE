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

## Verify

- `aiverse_nav_links_tests`: every grid search with links against a brute-force Dijkstra over cells + links, sliced A*
  against whole A*, LPA* / D* Lite with cell changes and link switches, mesh routes (one-way / two-way / teleport /
  toggles / area filter), and the moved nav-links planner against a verbatim copy of the old code.
- `aiverse_nav_gpu_vulkan`, `aiverse_nav_gpu_gles`, `aiverse_nav_gpu_metal`: the link fixtures
  (`tests/render/nav_gpu_links_fixture.h`).
- Without links: `aiverse_nav_search_tests`, `aiverse_nav_path_migration_tests`, `aiverse_tests
  nav_path_search_migration_golden`.
