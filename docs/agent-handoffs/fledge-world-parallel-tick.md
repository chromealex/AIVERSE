# Parallel path batches through match_run

Implementation 2f3036cab2.

Base `e3e389c280`. Shared progress 31.3% switched and 57.6% written.

## Native comparison

`tests/fledge/modules/parallel_tick_test.fdg` follows
`tests/game/parallel_tick.cpp` directly. The previous headless workers
fixture had only move orders at the start. The new scene uses three seats,
five types, random obstacles and a wall with gaps. It submits a separate
move, patrol or attack per unit and issues replacement commands at ticks
10, 35 and every 25 ticks thereafter. Every tick with 1, 3 or 7 workers
must equal the serial reference. The second half runs twice on both an
eager and shared snapshot. The second continuation disables workers
every third tick. The batch counter belongs to the actual path queue.
No C++ counter or artificial thread count participates.

The grid test alternates blocked goal handling, varies clearance, soft
costs and node budgets and compares every point with individual searches.
Before the fix the lane list was empty instead of seven after a parallel
batch. The first attempted change to lend old scratch to each parallel
iteration was rejected by FDG0011. In `engine/fledge/game/map_grid.fdg`
each lane now returns its own PathSearch alongside its answers. The test
checks both endpoints against that lane's last strided job. Returning the
last request does not retain per-cell scratch or step masks across
parallel batches. The 128 MiB scratch estimate and short local path remain
in force.

## Checks

A temporary C++20 probe used the existing parallel_tick target flags and
linked libraries. It compiled the unmodified rulesOf, mapOf, start and
orders from the native test with a 32 by 32 scene of 24 units for 14
ticks. All 14 fixed checksums matched the standalone Fledge serial run,
from 51289895dabf976b through e8d361a08001193e. The test contains the full
sequence. Both default checks passed on the pinned interpreter in fixed
and float, including 64 jobs on each of two rounds on a 32 by 32 grid.
The existing path workers filter also passed 3/3 fixed, including the
planet surface.

## Full workloads

For the native dimensions set `NEMI_PARALLEL_TICK=full` and supply
`NEMI_TEMPLATES_DIR` with the installed skirmish and planets packages
before running `python3 tools/fledge/module_tests.py parallel_tick`.
That selection uses four 200-job rounds on 60 and 300 cell grids, all
eight scene profiles with the original search thresholds, plus the
1,200 and 600 tick bot comparisons on valley and two_worlds. The full
selection was not run here. The old CTest still reads the separate
GameCore C++ counter. This stage does not change it, CMake, or any bridge.
