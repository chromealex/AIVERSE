# Select the verified deterministic Lua benchmark and compare eight workloads
Apps, claude/project-thread-85kgdi.
Implementation 7a8e5f93c7.


Compared bench.lua, ScriptApi.cpp and the original match at 257968fad3.
Read each field cell once including the halo, create fresh unit records,
cache the query centre and narrow planar buckets for small maps. Radius
testing still uses the original distance, including the centre and
structures. The initial CMake test failed on deterministic selection.
The checked-in benchmark now uses the built-in registration only in
deterministic AUTO with the exact script digest. Revalidate unlisted
CLI map inputs too. Float selection still needs a Release comparison.

lab_bench passed 8/8 fixed and float. The AUTO test passed both projects,
including stale inputs and the map outside game.json. An early debug run
with the mixed native runner timed out at 300 seconds on n5000_order.
All 21 original native and standalone Release checkpoint logs matched at
40 ticks, including n5000_order (db1d7039f908fcfd). The eight-case replay
test passed on the initial pair. The timings below use the optimized
candidate including 9f3e9e272e and the pre-switch C++ build. Same host,
ARM64 Release, deterministic, one worker, seed 1, 15 game seconds, eight
alternating measured pairs after warmup. See tools/fledge/headless_speed.py.

| Case | C++ us/step | Fledge us/step | C++ loop ms | Fledge loop ms |
| --- | ---: | ---: | ---: | ---: |
| n100_idle | 22.85 | 17.18 | 14 | 11 |
| n100_read | 83.32 | 18.79 | 32 | 12 |
| n100_unit | 106.57 | 63.84 | 39 | 26 |
| n100_state | 113.07 | 28.23 | 40.5 | 15 |
| n100_order | 149.12 | 140.18 | 52 | 48 |
| n100_field | 878.06 | 81.13 | 271.5 | 33 |
| n100_data | 114.06 | 22.49 | 41 | 13 |
| n1000_near | 426.75 | 274.22 | 141.5 | 92 |

The parent lab also passed (200 ticks, 26.5 versus 19 ms). Other games
need individual checks. Skirmish is slower outside the step at 1200 ticks.
Progress 31.3% switched, 57.8% written.
