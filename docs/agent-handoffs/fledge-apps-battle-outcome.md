# The two UnitBattle outcome tests

2026-12-29. Tests `2d94d439c0`, base `4202467356`, compiler `daf7494932`. Before landing, `python3 tools/fledge/progress.py` reports **31.3% moved and 55.4% written**.

`tests/fledge/modules/battle_outcome_test.fdg` ports both tests that use `unitBattleGame` in `tests/net_mobile/battle_tests.cpp`. The [earlier hosted test](fledge-clients-battle-load.md) used a smaller rules fixture. This one includes the four types, projectiles, missile, target priorities and fog settings of the installed Scrapyard Arena template. Only the id and rules name from the manifest are used with an inline map.

## Comparison

Compared the source of both native tests, `SimConfig`, `Random` and `BotThumbs` defaults and the map and patch inputs. A separate data check confirmed that all 463 bytes of `duelMap()` agree, the two JSON patches agree after parsing, and all rules agree with the installed `topdown_arena/rules.json` after stripping comments. The source rules file had SHA-256 `df870000b69f38dad69095695632555e84d1a1cac567071c4104279485c36a3e`. No native binary was run. The old caller still needs the removed `directControlBotCommand`.

- `hosted_rts_topdown_battle_agrees_on_the_outcome` uses the 220 HP patch, fog off and no respawn. Both two-player matches on the bad profile finished and agreed under the 40-second configuration. Every seat joined, matched its frozen bytes and dropped zero commands. There were 14 rollbacks, 70 resimulated ticks, no desyncs or broken sessions. The largest raw and drawn jumps were 3.54 and 0.72. Ticket randomness uses a fixture stream on the simulated network.
- `rts_outcome_freezes_at_the_result_tick` uses 120 HP, the original fog setting, seed 3, 20 Hz and a two-tick delay. The two independent bot states use the original default seed and submit in slot order every 50 ms for up to 1,200 steps. Both numeric modes froze result -1 on tick 80. The clock read 81 after that step and 181 after 100 additional steps. The result, recorded tick and 38-byte blob stayed the same.

Direct `fledge test battle_outcome_test.fdg` from `engine/fledge` via a temporary module link passed 240/240 on macOS arm64. The float run passed 238/240. Only the two known fixed-point assertions in `game/match_setup.fdg` at 361 and 381 failed. Hosted lockstep is fixed-only. Removed the link. No production transport, CMake, or native test files changed.

Next, keep these module tests in the suite when retiring the two native test cases and their `nemi_battle_units` dependency with the executable switch.
