# Headless path and crowd measurements · 2026-12-29

Port `fff5612212`. Started at `3c1d2062f8` on the port branch. The port tracker was at 31.3% switched and 55.4% written.
`engine/fledge/game/headless_bench.fdg` follows the three loops in `apps/headless/main.cpp`.
`game/map_grid.fdg` owns the shared mode and mesh preparation calls used by `game/match_setup.fdg`.
The optional path clock follows PathTimer in `engine/game/MapGrid.cpp`. Wall times are machine dependent.

## Checks

Ran the existing Mac C++ nemi_headless executable on the script-free project embedded in
`tests/fledge/modules/headless_bench_test.fdg`. Used seed 7, 8 queries or scouts, 2 seconds,
ratio 0.1, clearance 1, zero workers and flow off unless specified.

* Flat 16×16. Both HPA passes and both A* passes found 8/8 with 12 waypoints and total length 75.
  Nav mesh answered 3 and produced 14 waypoints of length 76. Hybrid answered 3 with 12 waypoints of length 75.
  One tile in the 0.00–0.05 bin supplied 12 local queries.
* At tick 40 the flat group had 5 arrivals and checksum `4cc426f8445c5564`.
  With flow on, 7 arrived and the checksum was `a7bef940dfee56c1`.
* Planet with 8×8 faces. Each pass produced 9 waypoints of length 157. Nav rejected this map.
  The group had zero arrivals and checksum `2ab52c26aee7c070`.
* Ran the linked test with pinned Fledge and `--filter headless` in default and float modes.
  Both passed 5/5, including an injected path clock, histogram and profiling. Only default mode
  checks final group sums against the native fixed-point executable.
* Direct `fledge test game/match_setup.fdg` before and after the shared refactor passed 201/201.
  Both float runs passed 199/201 with the same two known checksum differences
  (16137395712086727853 vs 433308118526272052 and 5047001035964051444 vs 899507472723171679).

## Remaining

The flat path sampler caps attempts like the planetary sampler so a blocked map cannot hang.
Absent surfaces and empty ground samples return errors. CLI wiring, larger timings and the complete
module run remain with integration.
