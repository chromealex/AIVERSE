# Headless grid search costs

Base a9193ba27a, implementation 96fa40f6aa on codex/nemi-planet-headless-physics.
Fledge 7e23e18aa9. Last shared tools/fledge/progress.py reading 31.3% switched,
58.4% written. This stage leaves the legacy sources in place.

## Comparison

Reviewed benchPaths and benchNav in apps/headless/main.cpp at 08b7a2b890 and
engine/game/MapGrid.cpp hybridPath. Kept the four paths passes, nav modes,
attempt limits, line of sight, fallback behavior, tile sampling and original
clocks. Compared Release binaries on arm64 macOS using the same Skirmish
project, --workers 0 --quiet --seed 7 --bench-clear 1 --bench-ratio 0.1
and either --bench-paths 1024 or --bench-nav 1024. The C++ column uses the
pre-switch host. The last column uses tools/fledge/build_battle.py --app
headless --release. Each mode warmed each executable once. The harness
rotated the three executables for 21 more runs each. Values are medians,
with wall time including startup and teardown.

| Metric | C++ | Previous Fledge | This stage |
| --- | ---: | ---: | ---: |
| paths wall ms | 97.60 | 88.76 | 84.96 |
| HPA graph and queries ms | 23 | 24 | 23 |
| nav wall ms | 86.13 | 84.92 | 73.74 |
| grid avg µs | 15 | 17 | 15 |
| navmesh avg µs | 6 | 9 | 8 |
| hybrid avg µs | 24 | 29 | 21 |
| grid unreachable µs | 103 | 114 | 104 |
| navmesh unreachable µs | 108 | 124 | 115 |
| hybrid unreachable µs | 215 | 257 | 236 |

Paths rounds the four averages to 0.01 ms. Their medians were all 0.02 ms.
Nav gives more precision for grid. Every run matched on the deterministic
fields. Of 1024 requests, 993 reached their target. HPA reported 290
uses and 19 fallbacks. Waypoint counts and lengths were 2571/30887 for HPA,
2586/30692 for both A* passes and grid, 3640/32111 for navmesh and 2719/31404
for hybrid. Both mesh modes answered 756 and fell back 31 times. The 9 mesh
and 3 grid tiles yielded 75, 10, 11 and 22 local queries in the same bins.

## Changes and checks

The mesh revision holds only static crossing geometry, adjacency and region
selectors. A dirty door refresh replaces the crossings. Mesh refresh and
native transfer discard prepared data. Each query attaches its endpoints in
the original order, including duplicates, and keeps independent callbacks
and clearance-specific legs. The funnel computes the same oriented area
without allocating temporary coordinate differences.

Map search uses one relaxation loop. Only fresh serial flat queries within
the proven cost and coordinate bounds use the 32/16/16 queue key. Wide,
sliced and spherical paths keep the full key and saved queue format. With
only the crossings, funnel and cost precheck, grid and mesh still took
16 and 9 µs in an initial 21-run comparison. Narrowing the flat queue also
helps mesh fallback.

Ran tests/fledge/modules/{nav_topology,headless_bench,direct_paths,path_reuse}_test.fdg
together with imported tests. All 334 passed in fixed and all 334 in float.
The new tests compare the old graph builder to the prepared graph, close
and reopen a tile border at different clearances, and compare compact and
wide cell labels and routes across the 65536-cell and 1024-radius bounds.
The compiler rejects generic value structs containing unbounded type
parameters, so only the concrete interval pair uses value storage.

Next profile navmesh room expansion and unreachable hybrid requests. They
remain slower than the original C++ host. Run generation and integration
checks in the combined landing tree.
