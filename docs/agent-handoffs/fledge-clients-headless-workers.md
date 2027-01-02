# Headless path workers · 2026-12-30

Implementation 17a5aebb8d.

Started at `43bfdc4150`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.4% written.

Compared the batch in `engine/game/MapGrid.cpp`, the limits in
`engine/core/WorkerPool.h` and the cases in `tests/game/parallel_tick.cpp`
and `tests/shared_match_test.cpp`. The old Fledge simulation had no
worker pool. It skipped collecting synchronous searches and its lane
loop advanced a single shared index.

`game/match_run.set_path_workers` configures the path batch after setup
for headless matches, replay restores and both playtest passes. Zero
disables parallel searches. Automatic mode permits 16 lanes including
the caller and explicit counts allow up to 64 lanes. Fledge schedules
available threads. As in C++, fewer than four jobs stay local and the
128 MiB scratch estimate limits the lane count. `game/units` passes the
width for both flushes and async requests. `game/map_grid` partitions
work by index stride, with a scratch search per lane. The caller warms
surface and tile caches and merges answers and path statistics in
request order. An initial compiler check caught writes to shared caches
in land and HPA lookup. Both now read prepared data during search.

Direct filtered `tests/fledge/modules/headless_workers_test.fdg` passed
3/3 in fixed and 3/3 in float. For 24 move orders, serial and 1, 3 and
7 extra workers matched checksums at all eight ticks, including a second
run after rollback with workers disabled. Compared all points on 64
long flat routes and eight planet routes. A temporary copy with atomic
lane entry and exit instrumentation saw 1, 3 and 7 starts while another
lane was active for 2, 4 and 8 lanes respectively on both the 24 and 64
job batches. The probe is absent from production code.

The observed headless playtest tests passed 2/2 in fixed and 2/2 in float.

Native shared-match worker telemetry, other simulation pools and the
C++ parallel tick suite remain separate checks. No full build or
benchmark was run for this stage.
