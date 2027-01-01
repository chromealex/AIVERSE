# spatial callbacks and edge order

Plan 5ed755a75c, implementation c77f2a3c8d and c70440accc after a1e1522639.
CMake tracks twin_spatial. The compiled comparison includes the alternate
EMPTY map and PLAIN rules from project_spatial_test.fdg. The six checksums
and all messages in fledge-world-project-spatial.md matched, including
the twelve frontier edges, seven errors and the missing rules case.
Fixed and float loop 5 to 4 ms with p95 step 4 to 2 us.

In the nine-module JIT run, adding the eleventh edge via nested append
changed the tenth record's cell from 133 to 150 while retaining its index.
The interpreter and compiled targets kept the right value. Retaining the
frontier and directly indexing the destination sequence fixed both JIT
runs. The original expectations stay unchanged. Exact compiler cause
remains open. For the reproducer see fledge-apps-project-values.md.
Next cover Surface restrictions with an actual runtime map.

Run tests/tools/fledge_headless_raid.py with the original C++ runner from
257968fad3, the corresponding AUTO standalone binary and the template root,
plus --benchmark. Repeat with the float pair and --float. Timings are Mac
arm64 Release medians over eight alternating pairs after warmup, seed 7,
120 game seconds, 2400 ticks. These measure the complete simulation loop.
