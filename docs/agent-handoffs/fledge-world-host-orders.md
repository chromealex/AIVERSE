# Scripted orders in mixed matches

Base `3fe61aba1e` on 6.0.0. Plan `0548a2b13f`, source and tests `d2772dd06a`, generated library `03e6f8ee7b`.

## Ownership

`engine/fledge/game/host_rules.fdg` admits scripted from the map or the rules and registers its command handler. It rejects duplicate start handlers from extraction plus scripted. The native match validates the selected units and arguments once and owns payment and cooldowns. C++ project commands keep their normal dispatch. MatchCall 35 transfers validated slots to the compiled order callback. Both hosts use the same argument conversion in `rule_scripts.fdg`. The response distinguishes success, refusal and an unknown handler. Settle the nested match before applying payment, then refresh the outer session.

## Checks

- `tests/fledge/modules/host_rules_test.fdg` passed in compiled and interpreted fixed/float runs, 364 checks per run. Includes a missing order and both valid orders through the row reader.
- `tests/game/script_data.cpp` uses real Lua and compiled handlers through injected commands. Foreign selections, duplicates, truncated points, fractional coordinates, buff duration, movement, costs, cooldowns and new-instance restore passed. Release CTest passed script_data, script_query_access, native_system and livepatch_lua_twin. The client linked and bundled. No interactive client run. Feature gate passed.
- `tests/tools/fledge_direct_rules.py` compares 200 ticks for regular cases, 700 for scripted, with three 40-tick restore checks, load and replay. Restoring scripted at tick 580 crosses the 30-second war chest. All three builds agreed at tick 700, `381883c776315e71`. The autonomous executable also matched all 21 bench maps and their replays.
- Mac arm64 deterministic Release, one worker, medians of 11 alternating pairs in milliseconds. Each row compares the original C++/Lua executable at `257968fad3` with standalone Fledge. Wall includes process startup.

| Project | Ticks | Simulation C++ → Fledge | Wall C++ → Fledge |
|---|---:|---:|---:|
| Lab | 200 | 20.383 → 4.825 | 44.531 → 16.856 |
| Bench n100_order | 200 | 30.743 → 28.730 | 53.837 → 40.532 |
| Boss | 200 | 2.197 → 1.900 | 19.847 → 8.760 |
| Perk | 200 | 5.947 → 4.709 | 24.588 → 12.823 |
| Extraction | 200 | 1.894 → 1.029 | 18.839 → 7.316 |
| Scripted | 700 | 38.097 → 12.914 | 68.383 → 27.967 |

The separate mixed run (`--mixed`, previous host at `3fe61aba1e` with Lua → new host with Fledge registrations) measured scripted 758.010 → 757.259 ms in ticks and 902.059 → 901.821 ms wall. Boss, perk and extraction ticks were 63.608 → 62.715, 93.375 → 93.472 and 65.538 → 66.306. Wall times varied widely, including a boss increase from 177.463 to 280.782 ms. The mixed host remains opt-in for converted projects and still pays for crossing native state.

The standalone checksum suite matched the saved native reference byte for byte (108/108).

## Next

Move per-entity script data onto the same transfer path for bench, verify pending effects between sessions and provide threshold hooks for lab. Client view scripts and Wizard data still require separate work. The timed map does not measure a user command flood. The order tests cover behavior independently.

Progress at `03e6f8ee7b` is 31.4% switched and 59.8% written.
