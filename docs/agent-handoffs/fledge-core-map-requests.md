# MapGrid request queue and telemetry
Core, claude/project-thread-85kgdi.

Implementation 32d5c87373. Compared engine/nav/{MapGrid,PathRequestQueue}.h at 257968fad3 against engine/fledge/game/{map_grid,path_request_queue,map_ways}.fdg. Covers Q16 keys, preemption, ageing, soft limits, cancellation, stale jobs and cached fanout. Snapshot only the search state needed by crossing. The transient frontier avoids per-tick packing.

tests/fledge/modules/map_requests_test.fdg passed 7/7 fixed and float. Native 12x12 wall probe matched completion order 2,1,3 and cache counters (1 stale, 10 misses, 4 hits). Including imports both modes passed map_requests 160, grid_host 291, path_reuse 286, movement_hot 289, path_workers 154.

ARM64 release, 64x48 wall x31 y2..40, 128 batches of eight paths from (2,3+k) to (61,28+k), priority k%3, config 150/4/64/2. Four alternating pairs of eight samples after warmup. Work plus path length plus completion tick matched (852608 cold, 2048 warm). Initial string keys took 112 ms cold and 168 us warm. Median with serve_path_requests_into and reused output was 94514 vs native 97903.5 us cold and 42.5 vs 51 us warm. Fresh output wrapper took 94636 vs 98434 us cold but regressed warm at 57 vs 50.5 us. Use reusable storage before switching hot callers.

Rebuilt deterministic nemi_headless. Skirmish seed 1, 1200 ticks, eight pairs vs 257968fad3, checksum 3903ba358c23ab26. Fledge loop 86 vs native 101.5 ms, step 59.29 vs 65.40 us and p95 199.5 vs 200 us. Income suite passed. Native replay desync reports at 0,121,400 details 1 and 2 (with state at 2) differed in build identity, all six desync-diff exits zero.

31.3% switched, 58.0% written. Next verify native caller migration and cross-platform performance. Keep mixed bridge and headers until consumers switch.
