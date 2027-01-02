# Territory checkpoints and restore performance

Target `6.0.0`, base `18ca278849`, plan `2c3fc2b3ce`, implementation and independent test `5fe8afbc32`.

## Change

Compared with GameCore::hashDungeon in engine/game/Dungeon.cpp and engine/core/Hash.h. Keep the checksum accumulator local across grid rows. Fold the low four bytes for the packed cell, signed room and optional wall. Dig health still contributes all eight bytes. The diagnostic branch emits the same signed and unsigned words as before. No sampling frequency, game settings, saved data or benchmark changes. Rebuilt nemi_game_fdg with the pinned compiler. Internal C symbols were renumbered.

## Verification

- tests/fledge/modules/restore_digest_test.fdg passed in fixed and float. Independent byte folding and diagnostic traces cover signed rooms, high flag bits, wall index 256, dig health and a portal after the grid.
- tools/fledge/module_tests.py passed hash_incremental, hash_sections, restore_digest, headless_restore, headless_restore_log and restore_checks.
- Release arm64 nemi_tests passed planet_territory_claims_and_dig_cross_seams (8 checks), mech_dungeon_ (56) and mech_territory_ (10).
- 32/32 openings matched. 30 templates passed all three restore paths from tick zero. tests/checksums/check.sh still reports 93 historical baseline differences. Compared all 96 final checksums directly with the original C++ results from fledge-world-vision-dispatch.md including its original Lua Lab project, 96/96 equal. No baseline edits.

## Release arm64 timings

Original C++ `257968fad3`, previous Fledge `18ca278849`, then this change. Planets with --verify-restore-at 0 --verify-restore-ticks 1200, six alternating triples after warmup. Median simulation times 461 / 554 / 429.5 ms, elapsed 482.351 / 562.926 / 437.932 ms. Each run matched all three restore paths, 40 commands, checkpoint log and final d775fab8a9e066ae. Simulation time fell 22.5% from the previous runner and 6.8% from C++.

tools/fledge/headless_speed.py passed both before and after, 12 alternating pairs per project, one worker, seed 1, 1200 ticks. C++ and new Fledge respectively on Planets 17.952 and 16.809 us per step, p95 104 and 102 us, loop 36 and 34 ms. Previous Fledge 16.607 us and 35.5 ms in a separate run. Skirmish 63.673 and 18.576 us, p95 193 and 31 us, loop 98 and 35 ms, 3903ba358c23ab26. Previous Fledge 18.876 us and 35.5 ms.

No cross-platform, GPU or full suite run. The older mixed dispatch cost remains. Next work on standalone project modules that still require the native host.

`python3 tools/fledge/progress.py` reports 673575 of 981936 native lines remaining, 31.4% switched and 59.8% written.
