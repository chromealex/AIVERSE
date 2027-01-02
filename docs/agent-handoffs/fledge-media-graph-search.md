# Integer search and directed graph parity

Base 2632137682, implementation 4d18cb2567. Last coordinated progress.py
reading before integration was 31.4% switched and 59.1% written.

## Scope

The missing entry in engine/nav/BestFirstSearch.h was integerDijkstra.
No current source outside the header calls it directly. The Fledge
best_first.integer_dijkstra uses the existing frontier and search loop.
The caller supplies initial bounds, seeds, a forward relaxation callback
and an explicit infinity (normally 0xffffffff). The first comparison uses
the widened sum, followed by clamping to infinity minus one. Zero-weight
edges are allowed here. The seeded search skips invalid indices.

The graph_ways owner of engine/nav/GraphSearch.h already served cave_ways.
Its new a_star, dijkstra and build_flow calls expose errors, full uint32
visit limits and the target argument of the heuristic. Pass 65536 for
the native default flow budget. Nodes with no next step use the existing
-1 sentinel. A negative signed heuristic saturates like the C++ conversion
to uint64_t before capping. Both searches now validate edges in traversal
order without scanning each row twice. Existing optional routing calls and
the grid specialization in game/graph_search remain available.

## Verification

Built tests/fledge/compare/old_sums/graph_search.cpp as C++20 with -O1 -I.
and assertions enabled. It exited successfully. The ordered seed visits
were 0,1,2,3,4 with costs 2,2,2,7,7. A stale entry consumed no visit in
Dijkstra. Three visits returned the tentative cost 20 and four returned
9. Two duplicate goals consumed two reverse visits. The probes also check
malformed edges, empty budget and deliberate heuristic saturation.

Fledge 7e23e18aa9 ran graph_search_test, graph_regions_test, graph_ways_test,
cave_walkers_test and imported tests in isolated staging. All 28 passed in
fixed and all 28 in float. No application rebuild or generated changes.

Both headers are marked ready in docs/fledge/media.md. Keep the originals
until their native includes and reference tests switch. Next audit remaining
graph consumers before removing any native dependency.
