# Headless path and navigation benchmarks on the borrowed match

Base 08b7a2b890. Implementation f2b25bf284, 4b56def03e, e460c4a08b,
2e66868dd1 and 758bf6bc0d. Compiler 7e23e18aa9.
tools/fledge/progress.py reports 31.3% switched and 58.4% written.
Legacy lines fell from 674184 to 674042.

## Switch and checks

Replaced both native benchmark loops with MatchCall::GridBenchmark.
The compatibility host lends the already prepared grid, including native
changes. Both hosts call headless_bench.measure_grid. Path mode takes
precedence over nav. The Fledge guards against an invalid body or a
completely blocked map also apply to compatibility builds.

Compared the pre-switch runner with the new native runner for paths and
nav on the flat 16x16 and 8x8-face planet from headless_bench_test.fdg
and Skirmish. Flags were --workers 0 --quiet --bench-clear 1
--bench-ratio 0.1 and eight queries, seeds 7 and UINT64_MAX. All 12
matched on exit and the reported deterministic measurements including
found paths, waypoint counts, lengths, HPA and mesh counters and tile bins.
Planets return 2 for nav. Both Release and the earlier x86_64 Debug probe
agreed. Timings and the clock-dependent faster-solver labels are excluded.

The first version rebuilt every room and door and allocated a search
workspace per query. Follow NavPath.cpp and use a turn per query.
The workspace is private to the serial mesh owner. Clear it on mesh refresh
and native transfer. A first test assumed growth would keep the previous
turn, but the native implementation restarts on growth. Test the next
same-sized call and the rollover separately. The hybrid planner now
uses fixed-width binary keys with a complete region prefix. Serial
benchmarks reuse one completed job and flat A* passes its cell list
directly to path pulling. Deferred jobs keep independent ownership.

Nine filtered headless_bench tests and the direct_paths test passed
in fixed and float. The direct comparison includes 288 combinations
of widths, walls, endpoints and budgets against sliced search.

## macOS arm64 Release timings

Compiled the compatibility main and generated game C with the Release
flags of the existing native target and linked its other objects and
archives. The linker warned about lowering common-section alignment.
Built standalone with build_battle.py --app headless --release. Rotate
the three programs, discard one warmup, compare the same deterministic
fields every run. Median process milliseconds over 21 measured runs each.

| Workload | Original native | Native with Fledge benchmark | Standalone Fledge |
|---|---:|---:|---:|
| Flat paths 8192 | 63.267 | 50.991 | 39.704 |
| Skirmish paths 1024 | 97.254 | 98.623 | 88.502 |
| Skirmish nav 1024 | 84.923 | 85.254 | 84.220 |
| Planet paths 2048 | 33.680 | 32.862 | 29.197 |

The standalone medians are lower on all four. Compatibility still costs
1.37 ms and 0.33 ms more on Skirmish. Internal query times are not at
parity everywhere either. The sums of rounded per-pass averages for
Skirmish paths were 0.07, 0.07 and 0.08 ms, for nav 0.044, 0.044 and
0.054 ms. Keep tracking query costs separately from process startup.
Next check the remaining group benchmark against project-specific systems.
