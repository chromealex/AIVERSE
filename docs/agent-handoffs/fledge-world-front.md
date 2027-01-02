# Flat path search frontier

Implementation be417af3f4.

Base 10ba777d43 and compiler 7e23e18aa9. Shared progress was 31.3% switched
and 58.4% written. This stage optimizes already ported code.

The native MapGrid at 257968fad3 invokes MapWays.cpp mapWay, which runs
the resumable solver to completion. The standalone bounded flat search
can park one arrival outside the heap and take the lesser of it and
the root. The full packed key orders cost, heuristic and cell. Both flat
entry points now share this queue. Sliced, oversized and sphere searches
retain the original wide queue. There is no new persisted state.

The two direct_paths tests passed in fixed and float. The new comparison
checks every predecessor, cost, generation, nearest cell and remaining
budget against the wide queue for 56 searches with a wall, occupancy,
equal choices, a blocked goal and clearance penalties. The first adapter
build rejected a multiline conditional, fixed before running the tests.

Release arm64 Skirmish, seed 7, workers 0, clearance 1, ratio 0.1.
Median process ms from 21 rotating runs per executable after warmup.

| Workload | 257968fad3 | 10ba777d43 | New |
| --- | ---: | ---: | ---: |
| 4096 paths | 294.96 | 287.60 | 276.29 |
| 1024 nav | 79.06 | 69.85 | 68.94 |
| 60 seconds with dump | 116.66 | 113.67 | 110.12 |

Paths agreed after removing timing. The initial nav comparison included
timings in parentheses. Reran comparing found counts, waypoints, lengths,
mesh answers, fallbacks and tile counts. All agreed. Median grid time
was 15, 15 and 14 microseconds. Navmesh remained at 7 versus 6 for C++.
Simulation alone was 94, 99 and 99 ms with identical reports and checksums.
Check movement and order costs together before claiming tick parity.

## Combined verification at 58a3e4d6e4

Combined the frontier with 940fa4d505 worker orders, 97dbef0c41 movement,
8abd182af6 offline distribution kits and c9a82a64fa generated map selection.
Regenerated both native libraries and checked the changed C files with
clang. direct_paths, nav_topology, nav_scratch, path_reuse, headless_bench,
headless_cli, orders_workers, movement_sparse, movement_planar and
headless_generate passed in module_tests.py. The eight scenarios in
fledge-apps-roster.md matched 10ba777d43 native and standalone after
masking time and speed, including restore and the final dump.

Skirmish arm64 Release with dump, seed 7 and zero workers. Median wall
and simulation ms after warmup, rotating C++ 257968fad3, standalone
10ba777d43 and the combined standalone build.

| Duration and samples | C++ | Before | Combined | Checksum |
| --- | ---: | ---: | ---: | --- |
| 60 s, 51 each | 114.05 / 96 | 108.39 / 100 | 105.79 / 98 | 640ddf7bef24bc00 |
| 120 s, 21 each | 263.96 / 245 | 277.05 / 268 | 270.24 / 261 | e3ecb1b0cd5666b8 |

The longer case remains slower than C++. Profile its second minute
before generalizing from the 60-second run. The whole engine was not rebuilt.
