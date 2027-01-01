# Compiled event rules in native GameCore

Target `6.0.0`, original host `a1c454e54e`. Plans `59e49bf81e`, `3e1a1afe36`, source `a3893d54f8`, generated library `ed2280fe0d`.

## Contract

- `engine/fledge/game/host_rules.fdg` installs the existing boss_arena, perk_arena and extraction rules for a native match. Both rules and map can register handlers. Duplicate registration, mixed simulation scripts and incompatible definitions fail before script reads. Existing Lua projects keep their old route.
- ScriptTick and ScriptFlush run in the borrowed Fledge match. The ECS ScriptStore retains serialized state, started and disabled flags. Only changed fields request COW writes. A nested native command reloads those fields without reinstalling the handlers. The session returns queued log entries once. The existing Fledge log retains at most 501 entries between transfers.
- The first review found direct C++ calls could skip action and veto handlers when no VM existed. MatchCall 33 and 34 now forward them to the same Fledge handlers. Native pricing and cooldowns still have one owner. This bridge leaves the stock project selection unchanged.
- `tests/game/native_system.cpp` tests command rejection, payment once, cooldowns, serialization and deep/COW rewind. `tests/game/script_data.cpp` checks canonical bytes against Lua, a perk action with JSON arguments and an extraction refusal after load. Both runs of script_data, native_system, script_query_access and livepatch_lua_twin passed, including the final extended cases. `tests/fledge/modules/host_rules_test.fdg` passed in compiled and interpreted fixed/float runs, 363 checks each. Feature manifest check passed.

## Measurements

Release on Mac arm64. Client linked and bundled with warnings, no interactive run. Mixed and standalone headless built. `tests/tools/fledge_direct_rules.py` compared Lua input in the previous mixed executable with migrated documents. Per-tick restores from snapshot, serialized and fresh serialized state, load, replay and checkpoint logs passed. All 21 bench maps also matched logs and replays in standalone. Standalone wall medians in ms for 11 alternating pairs including startup and 200 ticks were boss 108.150 → 36.883, perk 154.543 → 41.449, extraction 116.488 → 33.150, scripted 294.153 → 42.808. The comparison includes removing native crossings and does not isolate interpreter performance.

Mixed `--mixed` versus the same previous executable, 200 steps, one worker. Initial timings overlapped builds and were discarded. A separate 11-pair run gave 64.411 → 64.874, 92.700 → 90.577 and 63.664 → 63.860 ms of ticks respectively. Repeated with the same test and 55 pairs instead of 11.

| Template | Previous ticks ms | Direct ticks ms | Previous wall ms | Direct wall ms |
| --- | ---: | ---: | ---: | ---: |
| boss_arena | 64.832 | 65.799 | 88.959 | 89.321 |
| perk_arena | 93.917 | 92.690 | 124.748 | 123.205 |
| extraction | 66.894 | 67.003 | 86.481 | 86.104 |

Skirmish control, 21 pairs, `tests/tools/fledge_headless_no_vm.py`, 60 and 300 ticks, matched logs, saves, cross-loads and replays. Median simulation remained 77 and 387 ms. Median wall 136.193 → 138.983 and 416.734 → 407.055 ms.

The standalone headless checksum suite matched the saved native reference byte for byte, 108/108.

## Limits

Keep the mixed registration opt-in. The boss and extraction tick medians are still higher. Reduce repeated registration and state transfer before migrating project defaults. Next add scripted order dispatch with the native command validator, then per-entity data and queued effects across loan boundaries. Lab, bench, scripted and Wizard data still require standalone. Custom scripts, client presentation, native Lua exports and Lua itself remain. Stock view omission in headless tests is explicit. No evidence here for arbitrary custom effect queues or client gameplay parity.

Progress at ed2280fe0d is 31.4% switched, 59.8% written. Native bridge code counts against the remaining line totals.
