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
