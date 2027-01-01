# Headless copy-on-write checkpoints

Implementation 068051347d.

Base `0e620d0423`. The stage uses `engine/fledge/game/match_run.fdg`, `engine/fledge/game/headless_restore.fdg` and `tests/fledge/modules/headless_cow_test.fdg`.

A call to `share_moment` retains the live world at a tick boundary. Each holder keeps its own queued commands and counters. The first call to `before_write` captures the world once into the buffer shared by all holders of that state. Later writes leave it untouched. Reusing an individual Moment for a conventional snapshot gives it a separate buffer. Loading a save while a shared checkpoint exists uses that checkpoint for rollback on failure.

The owner calls the write barrier before running gates, systems, live edits, event callbacks, replacing seats or restoring state. A host writing directly to the game must call it before obtaining writable references, as in the headless loop before updating the bots. A moment belongs to its original match. Code that writes raw fields without the barrier must use the existing eager snapshot API.

The new option isolates an entire match on first write. The C++ World also supports individual page and resource detachment. Fledge does not have that memory saving for game pools. The regular headless loop requests a shared moment only when verification reaches the specified tick.

The native `tests/ecs_cow_snapshot_test.cpp` built with C++20 and passed. The Fledge test checks the same 800 positions, changed rows 10 and 511 and the recycled index 300. It also checks two holders with distinct queues, reuse, loading, nested rollback, bot state and all three restore continuations. The CLI integration is a separate stage.

Direct tests passed 210/210 in fixed mode and 208/210 in float mode. All four new tests passed in both. The existing fixed checksum expectations for the matter and flooding cases of `game/match_setup.fdg` failed in float mode. The feature gate reported zero errors. Before integration `python3 tools/fledge/progress.py` reports 31.3% moved and 55.4% written.

Next verify the compiled CLI with the bot write barrier. Keep the distinction between whole-world and page-level copying in future performance comparisons.
