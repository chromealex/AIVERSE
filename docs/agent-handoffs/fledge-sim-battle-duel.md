# Fledge sim — HeroDuel entities and hosted rollback

2026-12-29. Work started on `c75e5bfb62` and tested over `f3bd40ffdd` with the concurrent BattleLoad host
and Fledge `daf7494932`. Target `claude/project-thread-85kgdi`. The branch baseline from
`python3 tools/fledge/progress.py` was 31.2% moved and 55.4% written.

## What moved

- `engine/fledge/game/battle_duel.fdg` implements the entities, command reception, component rows, events,
  checksums, rollback and result bytes from `apps/battle/HeroDuel.h`. The existing `hero_duel.fdg` owns
  placement, movement, shooting, input, bot decisions and the verdict. One shared entity allocator,
  deferred destruction after creating shots, and dense swap removal preserve the order of the old Simulation.
- `game/match_run.fdg` accepts an optional match module for the same part of the checksum as a native
  game module, its result and extra component rows in a rollback moment. The existing command table,
  step order, allocator snapshot and pending commands remain shared. Unclaimed commands stay out of the
  grid game for this module. The duel supports rewind, with no disk save handler, as in the C++.
  `game/match_peer.fdg` and `game/match_judge.fdg` take the active module's result through the run.
- `game/battle_duel_host.fdg` supplies `host()` for `battle_load.run`, including map and loadout creation,
  position sampling and the deliberate damage to a result used to test desyncs. A client keeps its
  controls across a new attachment. A second client has its own stream even with the same seed.

## Checks on macOS

The C++ reference was `nemi_fledge_hero_duel_tests` (`tests/fledge/hero_duel.cpp`). It passed, printing
`1cfcca5d63929f59` for bots, `6560262259c3d13f` for arbitrary commands and `25992703941c8852` for text.
The Fledge comparison checked the first two streams. Each used 80 matches of 1–8 players and 1,200 ticks,
seed 77. The aggregate includes command parameters, the checksum, winner, events and visible positions
at every tick and each final report. Both sums matched. Report text remains with `battle_report.fdg`.

Ran `fledge test NAME_test.fdg` from `engine/fledge` with temporary links to the files in
`tests/fledge/modules`, removed afterwards.

- `battle_duel` passed 173/173, also 173/173 with `--feature float`. The C++ digest fixture is fixed only.
  Both modes tested a rewind across a live bullet and pending dash, a corrupt state, then identical
  checksums for 50 replayed steps, the same result and report.
- `battle_duel_host` passed 243/243. Two hosted matches over the bad link agreed after 529 rollbacks
  and 2,546 resimulated ticks. No desyncs or broken sessions. The second fixture checks control reuse
  across two attachments. With `--feature float` the network fixture returns early because lockstep
  requires fixed point. 241/243 passed. Only `game/match_setup.fdg` lines 361 and 381 failed, with
  the two pre-existing fixed-point expectations. No reference value was changed.
- `match_client` passed 241/241, including the usual grid matches and the judge. The ordinary and hosted
  checks reported 43 and 48 rollbacks. Fledge formatting passed.

## Next

Land the shared BattleLoad host before this stage. Connect the battle program's default load mode to
`battle_duel_host.host()`. Keep the old native files while their callers remain. No real-network or
cross-platform run, no float C++ digest and no throughput benchmark in this stage.
