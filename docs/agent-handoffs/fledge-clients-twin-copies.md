# NativeLua local arrays

Implementation b6feafd3ad.

Base `554913fad9`. The current headless twin importer already supports whole-array assignment. This stage adds local editing through the multi-hook parser in `engine/fledge/game/twin_syntax.fdg` and evaluator in `engine/fledge/game/twin_tick.fdg`.

Compared the state proxy contract in `engine/game/NativeLua.h` with `arraysIndex`, `arraysNewIndex` and `pushCommand` in `engine/game/NativeLua.cpp`. Each read of `s.a.key` gets its own table identity. Assigning a local to another local preserves identity. An edit detaches shared contents on first write. Whole-array assignment snapshots the current row, so later local changes do not affect a previous store. The argument and unit lists of a command each have one table per invocation. Their contents can change via a local alias without changing the engine command.

The supported subset covers one-based reads, length, integer replacement, append and removal of the final element. Sparse tables, interior deletion, non-integer writes and growth past 1,048,576 values are refused. This restriction catches invalid edits earlier than the Lua proxy would. The original single-tick parser still rejects the extended syntax.

The pinned interpreter on the build volume passed `tests/fledge/modules/twin_copies_test.fdg` 4/4 in fixed and float modes. Fixed-mode regressions matching `twin` passed 3/3 in `twin_commands_test.fdg`, 12/12 in `twin_syntax_test.fdg` and 5/5 in `twin_tick_test.fdg`. The comparison here used C++ source. A compiled side-by-side run with a project that edits local arrays remains for integration. Keep the native files in place.
