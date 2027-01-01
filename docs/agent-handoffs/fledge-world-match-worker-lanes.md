# Path requests in mixed matches

Implementation d04de954c4 on 3e9d8475e2. Compiler 7e23e18aa9.
Progress 31.4% switched, 58.5% written. After this integration
673727 legacy lines remain, 30 fewer than the base. With the new
replica implementations 407199 lines remain to write, down 465.

## Ownership

The original Units.cpp queued synchronous requests in request order and
counted the non-cancelled jobs submitted to solvePaths. The Fledge owner
units.flush_paths already performs this work. The native adapter had
always passed zero helpers to RunSystem, even when the host owned a
worker pool. It inspected a separate C++ queue which no longer received
requests. This caused the original shared_match failure at line 560.

RunSystem now uses its unused count parameter for the current number
of host helpers. It takes no buffer. Both standalone and borrowed
matches use game_core.set_path_workers to include the caller in the
width. Fledge schedules the jobs on its own runtime. The return value
is the increment to the submitted search count for that system only.
The diagnostic counts submissions, not simultaneous CPU execution.
The original queue, cancellation index and scratch lanes were removed
from GameCore. No counter enters archives or hashes. The native module
layout changed, so rebuild consumers together with the generated game
library. No changes were made to the historical translator.

## Checks

The initial test used an unsupported block lambda. Importing the export
library into the test also triggered FDG0019 on shared tables. The final
test wraps the real order and movement systems using the shared width
and counter logic. It checks every tick against serial answers and
changes helpers between 0, 1, 3 and 7. The native test below exercises
the actual ABI. Both match_worker_lanes and path_workers passed under
module_tests.py with actor_match, vehicle_idle, vehicle_frame,
race_bot_fast, race_restore and replica_authority.

After regeneration and rebuilding nemi_shared_match_test on macOS,
the unchanged shared_match CTest passed with FLEDGE_THREADS=4 in
162.12 s. Before the fix it failed at batchedPaths > 100. The original
test still requires serial parity for 1, 3 and 7 workers and changing
pools, restores during a 240-tick mixed crowd, and exercises authority
and commander traffic. No speed comparison is possible against an
early abort. The separate native parallel_tick matrix and a full client
rebuild remain open. Next verify race timings and generated consumers.

## Integrated standalone verification

After d04de954c4 both standalone Release targets built. The first
generation of each exhausted temporary storage and each retry on the
same volume succeeded. CTest passed 23/23 fixed and 13/13 float.
The full standalone parallel_tick suite passed both tests per mode
including the template workloads. This result is for Fledge. The
native shared_match result above exercised the mixed runner.

With 3fedcf4b6c and 502507657d, nine rotated trials after warmup,
seed 1, workers 0, maximum 120 seconds. Median simulation ms for
original deterministic C++ 257968fad3, standalone fixed and float.

| Scenario | C++ | Fixed | Float | Fixed checksum | Float checksum |
| --- | ---: | ---: | ---: | --- | --- |
| racing | 56 | 68 | 64 | 8736642723110005139 | 6128327186385716218 |
| road_race | 24 | 26 | 24 | 06bbb4b8f58a824c | 94615f8195c899b9 |

The previous fixed medians were 75 and 27 ms. The two-runner check
before building float gave 56 vs 69 and 25 vs 27. Both fixed loops
still trail the original. End-to-end fixed times were 75.9 vs 71.6 ms
and 33.0 vs 41.1 ms respectively. The 600-tick restore scenarios at
second 30 also matched the previous native results in both modes.

The integrated replica_authority test passed with the schema and host
of 8cc986add6, mapped by 1ee0847c19. See the separate replica handoff
for the digest. The new server does not yet replace native consumers.
