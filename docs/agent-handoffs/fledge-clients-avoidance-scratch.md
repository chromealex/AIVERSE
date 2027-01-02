# Per-game movement workspace

Implementation d369111e67.

Base `ee9f86caab` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 56.0% written.

Compared the earlier `engine/game/Avoidance.cpp` at `d5df4972c4^`,
especially lines 234–240 and 250–255, and `engine/spatial/DenseCellLists.h`
with `engine/fledge/game/avoidance.fdg`. The native grid reused storage
on the stepping thread. The Fledge port recreated it and allocated a
65,536-byte alliance table in a system callback every movement step.
The compiler's `spec/memory.md` describes how stores and indirect calls
can extend temporary lifetimes beyond a loop iteration.

`engine/fledge/game/game_core.fdg` now keeps these arrays on each game's
existing `CoreScratch`. The table is allocated on first use. Every pass
clears the previous owner's pairs, gathers the current owners and recomputes
their alliances on the stepping thread. The dense grid already knows how
to reset occupied heads and resize. Neither scratch nor its contents
enter snapshots or saves. The generated Game and crossing files are unchanged.

`tests/fledge/modules/avoidance_scratch_test.fdg` passed pinned `fledge check`
and `fledge test --interpret --filter "avoidance scratch"` in fixed and
float modes, 3/3 each. Baselines for the first three ticks were recorded
before editing the movement code. Other tests cover independent games,
alliance changes, moment rollback, serialized restore, grid reshaping,
resizing and disappearance of an agent.

The integration agent sampled RSS with `ps` during short `fledge run`
matches of `tests/checksums/games/lua_lab` with bots and seed 2.

| Version | Tick 0 KiB | Tick 500 KiB | Increase KiB |
| --- | ---: | ---: | ---: |
| Before | 1,065,376 | 1,120,688 | 55,312 |
| After | 1,049,056 | 1,071,648 | 22,592 |

Growth over that interval decreased by 59.2%. All eight sampled checksums
through tick 600 agreed, ending at `fa5a0e1ca716612e`. No long soak or
native build in this stage. Memory still grows. Next compare a bounded
recording against replay at the same ticks to isolate bot allocations,
then inspect the per-agent arrays in avoidance and the vision row lists.
