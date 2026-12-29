# Hosted unit battles, bot commands

2026-12-29. Base `a69bfb15fc` of `claude/project-thread-85kgdi`, Fledge `daf7494932`.
`python3 tools/fledge/progress.py` reports 31.2% moved and 55.4% written. This is only the bot method. The remaining methods of `UnitBattle.cpp` still have C++ owners.

`engine/fledge/game/battle_bot.fdg` takes the seat, the client's clock, the two periods from `UnitBattleOptions` and the match from `game/match_run`. The client retains its random stream and deadlines across rollbacks. Commands go into the outgoing queue, in steering then ability order. The network client submits them later. The same pilot as `game/computer_player.fdg` decides when the stick has changed. Running the entire computer player would also emit unrelated orders.

## Comparison

The reference was the body of `RtsBattleGame::bot` from `apps/battle/UnitBattle.cpp` in a temporary Clang driver with the engine's `Random.h`, `Hash.h` and `HeroInput.h`. The driver supplied a stationary pilot with no enemies (no new steering command), seat 1 with a hero and seat 2 without one. The Fledge test builds that scene with `match_setup.begin`.

For each ability count 0, 1, 3, 8, 11 and period 0, 1, 2, 31, 2500 ms, start with seed 139 and a 100 ms steering interval. Frame i uses time i squared in milliseconds and seat 2 on multiples of 13, otherwise seat 1. Hash both deadlines and PCG state as u64, command count as u32, then each player and command type as u32 and parameter as i64. The C++ digest over 12,800 calls was `13404294330786579943`. The second test uses two hostile heroes to check steering, ordering and suppression after submission. The old steering algorithm was inspected at `d5df4972c4^`. Its targeting decisions were outside the driver comparison.

## Checks and next step

`fledge check game/battle_bot.fdg` in `engine/fledge` passed. The first module run caught mixed u64 and u32 deadline arithmetic. The corrected run of `python3 tools/fledge/module_tests.py battle_bot` stalled copying inputs on the build volume and was stopped after a direct run succeeded.

On macOS arm64, `fledge test battle_bot_test.fdg` in `engine/fledge` with a temporary link to `tests/fledge/modules/battle_bot_test.fdg` passed 205/205 including the C++ digest and live match case. With `--feature float`, both new tests passed, 203/205 overall. The two failures also reproduce with the unmodified `fledge test --feature float game/match_setup.fdg` alone (199/201). At lines 361 and 381 the observed checksums were `16137395712086727853` and `5047001035964051444` respectively. The temporary link was removed. No recorded checksum was changed.

The whole engine was not built by this stage. No speed measurement or live network test. The C++ target `nemi_battle` still calls the removed `directControlBotCommand`. Next move the project reader, match setup, rollback positions and result blob, then the load host in `BattleLoad.cpp`, before switching that target.
