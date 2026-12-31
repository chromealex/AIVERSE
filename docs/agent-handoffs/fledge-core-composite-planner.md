# Mutable composite routes and the full NAV visit budget

Base 3e354a3022. Plan 36d31bc93d. Implementation and test b815a90469.
Last shared progress measurement before this stage was 31.4% switched
and 59.1% written.

The existing `engine/fledge/game/composite_planner.fdg` already prepared
ordered nodes and cached symmetric legs, searched via graph_search and
grid_links and smoothed across crossings while keeping both link endpoints.
The new setters own their input records, preserve caller-owned caches on
rebuild and invalidate both successful and failed solutions on a selector
change. The planner exposes the selected cache, lookup, insertion, a deep
copy, region lookup and counts. The transition and link lists remain fields.
MapGrid borrows immutable prepared selectors on each immediate hybrid
query and detaches them on edit. No duplicate solver was added. The existing
graph_field kernel still owns GPU graph relaxation. The serial changes are
configuration, cache ownership and the scalar frontier's budget width.

Before the change a two-node crossing with UINT32_MAX visits trapped at
graph_search.fdg with FDG1017. Passing the full limit and counting pops and
settled entries in long fixes the failure. A zero visit limit still sets
abstract_unreachable even at the goal. An outside endpoint leaves it unset.

## Evidence

* Compiled the original tests/libraries/nav_composite.cpp with the two
  Fixed translation units and the matching existing nemi_fledge library,
  once with NEMI_NUMERIC_FLOAT=0 and once with 1. Both reported 152 routes,
  four algorithms by region, no reachability differences, a 4628-cost link
  route shortened from 17 to 7 points and all 30 edited queries matching a
  fresh planner after 894 cached legs.
* A temporary C++20 probe included the original CompositePlanner.h and
  linked Fixed.cpp. It used the transition, link and selector data and edit
  sequence in tests/fledge/modules/composite_planner_test.fdg. For each stage
  it queried x from -1 to 11 by twos against x from 12 to 0 by negative twos,
  with y zero. The test stores the resulting scalar FNV-1a checks after
  each stage, including every Q16 point and unsmoothed step index, cost,
  reachability, cache size and cumulative leg calls. All 392 queries matched
  in each mode, final sum 613631123 with 17 stored legs and 41 searches.
  The original also selected leg, crossing and link in that order at cost 256.
* Fledge 7e23e18aa9 interpreter filters passed for both numeric modes:
  `composite planner` 4/4, `nav crossings` 3/3 in nav_topology_test.fdg
  and `headless nav` 1/1 in headless_bench_test.fdg. Library catalog check
  validated 165 entries.

Ready records the shared planner contract on the same inputs as C++.
Callers must use valid GridLinks and a positive pull window. Retain the
header for engine/game/MapGrid.cpp, engine/nav/MapGrid.h, the derived-cache
boundary in engine/game/fledge/MatchCrossing.cpp and tests/libraries/nav_composite_regions.h.
No generated rebuild, whole-engine test or GPU run was performed here.
