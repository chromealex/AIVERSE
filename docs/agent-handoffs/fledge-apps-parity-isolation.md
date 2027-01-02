# Isolating headless comparison in interpreter builds

Branch 6.0.0. Plan 63ea218134, implementation e5cc8ed8bd, pinned mixed match output 229561d013. The engine count remains 31.4% switched and 59.8% written. This stage changes Fledge dispatch. No old C++ or Lua files were removed.

The independent runs, bot order, tick-zero checksum, ordered field and array differences, 32-row bound and first mismatch follow engine/livepatch/LuaTwinParity.h. Both CLI variants use engine/fledge/game/headless_parity.fdg. Interpreter builds omit the legacy discovery and overlay handlers at compile time. The Pulse program.c had no headless_twins, _parse_twin_hook, or _apply_twin_hook symbols. Two byte arrays still encode .twin.lua for diagnostics in twin_syntax.fdg. Other project scripts still reach lua_tokens. Builds without the interpreter still provide the historical parity mode.

Checks on Mac arm64 with Fledge 7e23e18aa9

- tools/fledge/module_tests.py passed headless_parity, twin_live, twin_admission, twin_commands, twin_hook_choice, twin_hook_factory, income_twin_cap, headless_twins and twin_parity.
- tests/tools/fledge_parity_isolation.py passed deterministic and float with no headless_twins.fdg or Lua files staged. A matching Income tick, missing script, field divergence at tick 1 and world divergence at tick 21 were checked.
- tests/tools/fledge_project_interpreter.py passed 5 + 1 tests using generated installers. Regenerated nemi_game_fdg and checked its C syntax. The registered fledge_parity_isolation CTest passed.
- First Release compile stopped with no diagnostic. The rebuild completed. The binary still contains a game/headless_twins.fdg source name. fledge_interpreted_live.py and fledge_interpreted_twins.py passed on Pulse.
- Seed 5, workers 0, 2400 ticks, 11 alternating triples. Median parity wall time was 29.99 ms for the original C++ and Lua, 18.19 ms before isolation and 18.12 ms after. Reports matched. Both VM builds rejected the old switch with status 2. In separate paired compiled runs the original and candidate took 18.86 and 9.31 ms, previous and candidate 9.03 and 8.93 ms. Checkpoints, save bytes, cross-load, replay and three restore routes agreed. The small differences between VM builds are within likely noise.

Next address project_hooks and headless_rules script admission before removing the legacy parser. The full engine suite, client and other platforms were not retested here.
