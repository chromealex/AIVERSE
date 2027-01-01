# Saves, checksums and the match itself in Fledge

Branch `claude/project-thread-1rl4ex`, into `claude/project-thread-85kgdi`.

In `engine/fledge/game/`, not connected yet: the setup of a match moves first, then C++ stops asking for these.

- `save.fdg`, `through.fdg`, `*_archive.fdg`, `*_persistence.fdg`: a save of a match and its checksum;
- `match_run.fdg`: the match: commands and their record, the order of the systems, steps, edits while it runs, checksums, saves, moments;
- `persistent_ecs.fdg`, `saved_parts.fdg`: parts of a game that a save keeps by name;
- `live_command.fdg`, `replay.fdg`, `timeline.fdg`, `execution_trace.fdg`, `held_events.fdg`, `shared_values.fdg`, `system_access.fdg`, `collider_shape.fdg`.

How they were compared (Linux container, x64, GCC), by a program that has the C++ and the Fledge and is not in the repository:

- 375 tests that step a match, every 50 steps: the bytes of the state, its checksum, and what loading gives are the same;
- the same tests with whole steps by `match_run.fdg`: the checksum after each step is that of the C++ of before the move. Of
  the first 40 names 36 are the same, one makes no steps, one is too slow for the comparison (its first 10990 steps of 19200 are the same), one had
  an error that is mended and has not run again, one reads a map that the old tree has and this one has not. The other 336 have not run yet.

Mended in what a match does already: sleeping cars asked for a square of the speed instead of the speed, bosses of a cast were taken out of the wrong
list of the living when a save was loaded, triggers without a memory of their own, a draw as the result of a match.
Functions of `engine/fledge/game/` that were the same but for their names are one now: 3900 lines less.

Later the whole file of a save was compared on 376 tests and whole steps on 336 more: the same but for what `fledge-world-rule-scripts.md` names.

NOT RUN: bytes of replays and timelines against C++, float mode, exported games, Metal, WebAssembly, MSVC, macOS, iOS, Android, GPU, Studio tests.

Next: the setup of a match by the game clients thread calls `match_run`; then `MatchCrossing.cpp`, `MatchSession.cpp`, `Save.cpp` and
`Simulation.cpp` go.
