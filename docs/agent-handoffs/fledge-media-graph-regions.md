# Graph hierarchy and persistent regions

Base 3e354a3022, implementation 6a70b8b3e8. Last coordinated
progress.py reading before integration was 31.4% switched and 59.1%
written. Both engine/nav/GraphHierarchy.h and GraphRegionCache.h are
listed in docs/fledge/media.md as ready for their callers to switch.

The shared owner engine/fledge/graph_ways.fdg already provided the searches
used in cave_ways. Storing a source row by reference let a failed edit
change an existing graph. Build and refresh now copy each open adjacency
row before the next read, validate all inputs before publishing, and keep
region and flow statistics intact on rejection. Callers must still include
incoming edge sources among changed cells. The checked APIs distinguish
bad parameters and edges from missing routes. Existing optional entry
points remain available. A budget-limited flow returns empty cells and
the known full cost, with a complete field for a later request. Hierarchy
statistics distinguish bypassing clustering from retrying a failed search.

## Checks

Compiled tests/fledge/compare/old_sums/graph_regions.cpp as C++20 with
-O1 -I. and assertions enabled, then ran it successfully. In the native
seven-node graph two disconnected nodes share a region. The cheapest
abstract corridor omits node 4. Fallback finds 0,3,4,5,6 at cost 7 across
six regions and six directed portals. A rejected edit leaves cost 7.
A valid edit changes the cost to 9 and rebuilds two regions.

Ran graph_regions_test, graph_ways_test and cave_walkers_test from
tests/fledge/modules together with Fledge 7e23e18aa9 in isolated staging.
Six tests passed in fixed and six in float. Filtered out other imported
tests. Cases include high-bit keys, cluster and capacity limits, cache
eviction and invalidation, zero-step arrivals, source and neighbour
mutations, the existing graph checksum and cave simulation checksums.
No generated code or broad build was needed.

Next migrate remaining C++ Caverns callers in engine/world and the native
navigation checks before retiring either header or its reference probe.
