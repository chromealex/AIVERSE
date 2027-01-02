# NativeLua array iteration

Implementation 222a28e835.

Base `b1aa379a83`. The last full branch measurement was 31.3% switched and 57.4% written. This stage leaves the Ready list unchanged.

`engine/fledge/game/twin_syntax.fdg` and `engine/fledge/game/twin_tick.fdg` now import index-only and index/value loops over `ipairs`. The prior single-tick parser still accepts only its original player-loop form. Both entries share the same bounded execution path.

Compared the source of `luaB_ipairs` and `ipairsaux` in `third_party/lua/lbaselib.c`, the base library installed by `engine/game/Script.cpp`. Evaluation captures the original table once. The iterator reads the next element at each step, starting at one. Editing an alias can extend or shorten a loop. Replacing a state row leaves an ongoing loop on its snapshot, consistent with `arraysIndex` in `engine/game/NativeLua.cpp`. The player list uses roster order as in `ScriptApi.cpp`'s `gPlayers`. Loop variables shadow only inside the body. An early return ends the whole hook.

The importer still limits tables to dense integer arrays and does not provide generic iterators or `pairs`. An active instruction budget also applies to an empty loop body. Keep the native files for further integration.

`tests/fledge/modules/twin_ipairs_test.fdg` imports the original `examples/native/income/income.twin.lua` and compares its match checksum with the compiled Fledge income owner in `resource_goal` at ticks 0, 1, 19 and 20. Both matches start with 17 gold per player. With a grant of 2.5 the live player ends at 22 and the defeated player remains at 17. This compares the two Fledge paths. The original C++ binary was not run.

The pinned interpreter passed 6/6 in each numeric mode. Fixed-mode regressions passed 12 syntax, 5 tick, 5 state-key, 4 array-copy and 3 command tests. A follow-up native comparison should use the same project and player states on each side.
