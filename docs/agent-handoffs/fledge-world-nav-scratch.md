# Navmesh frontier ownership

Base 57c21db0d6, implementation 1325d9c3ca on codex/nemi-planet-headless-physics.
Fledge 7e23e18aa9. The shared tools/fledge/progress.py result is 31.3%
switched and 58.4% written.

## Native reference and changes

engine/nav/NavMesh.h delegates corridor search to engine/fledge/NavPath.cpp.
The native wrapper already calls nav_path.find from Fledge with a reusable
label book, generation counters and output rows. The standalone host keeps
the same book in game/nav_mesh.SearchData. The previous kernel grew a
temporary priority queue from inside both inner loops, including when a
room offered no hops.

The prepared mesh now owns the queue's storage and each query resets its
active count. Capacity grows before expansion according to the number of
outgoing doors and possible links. Best-corridor mode reserves at most
three samples per door plus the step to the destination. Both modes use
the same cost and node tie order. No active queue survives a query boundary.
Mesh refresh and host transfer drop all prepared data. The old exported
entry still takes the same arguments and gives each invocation a fresh
frontier. No change to archive, wire or generated files in this commit.

Compared the compiler's isolated Release output. The room expansion
routine contains one side-arena entry, down from three. The two inner
loops only read or replace existing slots.

## Checks

Ran tests/fledge/modules/{nav_scratch,nav_topology,headless_bench,direct_paths,path_reuse}_test.fdg
including imports, 339 fixed and 339 float passed. The new tests alternate
room and door searches after a zero-visit failure, compare cold and warm
corridors and points, block areas, and cross an isolated wall via a
bidirectional link. Disabling the link fails without mutating a previously
returned route.


## Release comparison

Ran the original native host, the previous standalone runner and this
stage in rotation on macOS arm64, one warmup and 21 measured launches
per executable. Used Skirmish --seed 7 --workers 0 --quiet --bench-clear 1
--bench-ratio 0.1 --bench-nav 1024. Rebuilt via tools/fledge/build_battle.py
--app headless --release. Compilation stalled on disk I/O for several
minutes before finishing. Measurements were noisy, especially wall time.

| Median | Native | Previous | Frontier |
| --- | ---: | ---: | ---: |
| Wall ms | 97.26 | 87.70 | 86.01 |
| Grid µs | 15 | 17 | 18 |
| Mesh µs | 6 | 8 | 8 |
| Mesh unreachable µs | 108 | 116 | 114 |
| Hybrid µs | 23 | 21 | 21 |
| Hybrid unreachable µs | 214 | 238 | 235 |

Every run found 993 routes. Grid, mesh and hybrid had 2586, 3640 and
2719 waypoints and lengths 30692, 32111 and 31404. Both mesh modes
answered 756 queries and passed 31 back to grid. Tile counts and
histogram sample counts agreed. The grid-only search bypasses this code.

The overall mesh average is still 8 µs. A separate trial borrowing the
grid source directly also measured 8 µs and was left out. Do not infer a
speedup from small differences in these runs. Next measure reusable
corridor and funnel buffers separately, and regenerate exported code as
part of landing.
