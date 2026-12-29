# fledge-actors — stage 35: a match that lasts

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. What it is: docs/fledge/actors.md, "A match that lasts".

- New: `kept_file.fdg`, `region_ledger.fdg`, `world_wal.fdg`, `world_files.fdg`, `world_restart.fdg`, `world_state.fdg`, `world_session.fdg`, `game/actor_durable.fdg`,
  `game/actor_keeper.fdg`, `game/actor_run.fdg`. No C++ calls them; the 40 or so headers of `engine/world` they replace stand under "Ready, waits for its callers".
- Tests: `test` blocks in these files, `tests/fledge/modules/actor_keeper_test.fdg` with the record `actor_keepers.txt` of the C++.
- Programs that compare whole matches with the C++ are in the repository now: `tests/fledge/compare/actors/README.md`.

Checked on Linux x86-64: 202 random matches with every tick on the disk, with new generations and returns after a crash (all kinds but those beside a grid, with
bots, ways of moving, waiting for the disk or not): checksums of the ticks and the bytes of all folders equal the C++. After a return in a match with typed cars only the folders
are compared, because the checksum has handles in it. In three of them the C++ stopped as somebody drove a typed car; Fledge went on. A race, which the C++ could not begin,
gives the same folder with a break and without. 680 worlds of a ledger alone and 4,080 damaged copies of them: the same bytes and answers. `actor_match_test` and `actor_keeper_test` pass.

NOT RUN: damaged parts of a match with right checksums, float mode, a full build, speed of a tick with the disk, Windows, Emscripten (only `fledge check --target-os windows`, `ios`, `wasm` passed), macOS, iOS, Android,
`check_feature.py`.

Next: `fledge-actors-to-codex.md`.
