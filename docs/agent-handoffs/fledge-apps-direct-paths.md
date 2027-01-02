# Direct synchronous path search for headless matches
Apps, claude/project-thread-85kgdi.
Implementation 5b1175c23b.


Compared the synchronous MapGrid.cpp job and the staged search in
game/outside.fdg. Direct calls now share row preparation and invoke the
same engine_ways search to completion. Only suspended requests need
a pause record. Both paths preserve the best partial path on failure.

direct_paths_test.fdg passed 154/154 including imports in fixed and float.
Compared each cell, output prefix, completion and search number over 288
requests with changing board width, detours, blocked destinations and
budgets 0, 1, 7 and 500. The focused module_tests.py run passed 10/10
including path_reuse, map_requests, headless_rules, mod_tick, movement_planar,
orders_hot, match_idle, actor_stream_world and rigid_trial.

Release AUTO ARM64 7e23e18aa9, deterministic skirmish against 257968fad3,
seed 1, one worker, twelve alternating pairs after warmup. At 1200 ticks
checksum 3903ba358c23ab26, loop 102 to 88 ms, step 66.54 to 60.38 us,
p95 202.5 us both. At 2400 ticks checksum 6b8c4058502650e5, loop 255 to
225 ms, step 86.64 to 80.59 us, p95 235.5 to 230.5 us. Both gates passed.
Earlier runs during compilation had slower ticks. Build contention varied,
so these are end-to-end comparisons, not an isolated gain from path coding.
Progress 31.3% switched, 58.3% written. Next finish full compiler validation.
