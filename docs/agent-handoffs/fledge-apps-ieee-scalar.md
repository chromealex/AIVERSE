# Shared scalar script arithmetic

6.0.0 plan d556cb1ce9, switch and generated sources 9c8f845289. The count from tools/fledge/progress.py remains 31.4% switched and 59.8% written. The old 20 one-line C++ operations are gone. Checked argument access and typed registrations in the remaining C++ adapter increase its line count by 16.

engine/fledge/script_ieee.fdg owns arithmetic, comparisons and conversions for the Fledge simulation and engine/fledge/exports/world.fdg. The Lua host in engine/game/ScriptIeee.cpp still checks the floating environment, converts words and canonicalizes NaN. Positive argument reads depend on the bundled Lua 5.4 stack layout as long as that host exists. No Lua library changes. Rebuilt nemi_fdg and nemi_game_fdg with 7e23e18aa9.

Mac arm64 Release, deterministic

- tests/fledge/script_float.cpp passed on the old and new implementations. 169415 value and type comparisons, 58 argument errors including exact messages. Digests for products, angles and lines stayed ec90d752933e6e66, 15bb59c9e181fd23 and e59b621766409999. C11 and C++20 compile probes passed with Clang and MinGW x64. No Windows execution.
- module_tests.py passed script_ieee, script_ieee_grid, twin_ieee and twin_ieee_constants. Built nemi_headless, nemi_tests and nemi_fledge_script_float_tests. The latter passed, as did script_ieee_bit_patterns (9 checks) and script_grid_ (13). No full client or full test suite run.
- Warm the 20-operation sequence for 10000 iterations, time 300000 iterations, alternate 11 times. Word exports with sigsetjmp regressed from 18.620 to 26.222 ns/call. Direct float and double exports with two public argument lookups regressed from 18.662 to 19.770. Final checked single lookup measured 16.920 vs original 18.491 ns/call, same result 71362c12fecde. This is a microbenchmark.
- A 1 s Planets smoke run with seed 5 and no workers matched 8592546b16a3a409 but the mixed host took 75 ms vs historical C++ 9 ms. Mixed mode remains expensive. Comparing an earlier OFF build to the new OFF build on 200 ticks with seed 1 and one worker, 8 alternating repetitions, gave 1143.5 vs 695 ms and 4bdd60327a9dec66. Different revisions include unrelated changes. Seven repeats were rejected before running because headless_speed.py requires even counts.
- Rebuilt standalone AUTO. headless_speed.py Planets against 257968fad3 for 1200 ticks, 12 alternating repetitions, seed 1 and one worker passed. Checksum d775fab8a9e066ae. Loop 36 to 35 ms, average step 18.278 to 17.038 us, p95 105 to 104 us.

Next eliminate the remaining host script bindings as projects migrate to the Fledge interpreter. The mixed host cost remains a blocker for switching back to this route.
