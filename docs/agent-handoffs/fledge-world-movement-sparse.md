# Sparse movement and spatial hash refill

Base 10ba777d43, implementation 97dbef0c41 on codex/nemi-planet-headless-physics.
Fledge 7e23e18aa9. Last shared tools/fledge/progress.py result 31.3%
switched and 58.4% written. This stage leaves the legacy source in place.

## Scope and source comparison

Checked engine/game/Units.cpp, Avoidance.cpp and MechCrowd.cpp at
257968fad3. The native movement pass resets the hash and walks unit
rows, taking prevPos for every transform including off-map entities.
It inserts only visible-on-map members before serving pending paths.
The optimized planar pass rewrites every member in the same order.
First encounter determines used-bucket order. Counts trim shortened or
empty buckets and reset before the next tick. The movement work area
holds integers only for this refill, so a save restore or a replacement
hash cannot retain references to the previous buckets. Changed dimensions
and spherical maps still use the standard reset. The sphere keeps its
original insert operation.

Avoidance sorts the occupied IDs of small one-cell grids before workers
start. It skips unoccupied positions in wide windows and keeps the
row, column and within-cell member order, including repeated positions.
Larger rosters and narrow windows still use DenseCellLists.visit.
The owner-index table clears the previous roster and trims to current
coverage. Separation retains capacity but restores the native mass and
anchor defaults for holes. Component reads use pools.at to preserve lazy
loading. Orders, map sources and pathfinding are unchanged.

## Measurements

A temporary instrumented build after the sparse window change alone
measured the hash and previous-position pass at 8.45–8.51 ms across
1200 ticks, avoidance and integration around 19 ms and separation around
2.4 ms. This isolated the cost of clearing and repopulating the hash.
The timing probes were confined to temporary sources on the build volume.

Release macOS arm64, Skirmish --seed 7 --workers 0 --max-seconds 60
--profile. Built via tools/fledge/build_battle.py --app headless --release.
Rotated executables, one warmup and 21 measured runs per executable.
The final comparison used the original C++ host, the merged standalone
baseline, this implementation, and an experiment grouping consecutive
members of one bucket. Median milliseconds follow.

| Metric | Original C++ | Prior Fledge | This stage | Grouped trial |
| --- | ---: | ---: | ---: | ---: |
| Movement | 26 | 32 | 28 | 30 |
| All systems | 72 | 81 | 78 | 79 |
| sim | 95 | 98 | 95 | 97 |
| Wall | 112.12 | 105.50 | 102.50 | 103.75 |

All runs returned zero and matched 1200 ticks, 46 commands split 24 and
22, player and event totals and checksum 640ddf7bef24bc00. An earlier
three-way comparison during disk contention measured 26/33/29 ms for
movement and 97/101/97 ms for sim. Wall times then depended on launch
latency. The grouped trial was slower and discarded. The final code
matches the tested cursor build. Movement alone remains about 2 ms
behind native while median sim matches.

## Regression checks

The staged movement_sparse, movement_planar, movement_hot,
avoidance_scratch and separation_scratch modules under tests/fledge/modules
passed with their imports, 305/305 fixed and 305/305 float. The new
suite compares the exact contents and used order of every bucket with
the original reset-and-insert pass. It covers negative and clipped
coordinates, 24 by 16 to 16 by 24 with equal total capacity, growth,
shrinkage, empty and repopulated cells, repeated calls, a restored
moment, replacement of the hash and archive reload. It also checks
sparse and dense visits and missing mobile rows.

Next profile the remaining movement gap separately from path requests
during integration. Regenerate and run combined checks in the landing tree.
