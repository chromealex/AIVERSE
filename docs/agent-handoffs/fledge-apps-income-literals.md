# Standalone Income literal locals and integration checks

Base 572bd3fa9e. Implementation e49b62a1a0. The selector checks all
expressions of a simultaneous declaration before calling prepare_module.
A discarded expression can still execute in Lua. Only scalar literals and
negated integers pass this new path. Calls, arithmetic, close variables and
global initializers remain outside AUTO. See NativeLua.cpp, Script.cpp,
third_party/lua/lcode.c and the runtime twin_tick._prepare.

Compared a 254-value list with 255 values on the original Income runner.
The first passed 42 ticks and the second failed at load with too many
registers. Both fixed and float income_catalog runs matched the decisions.
The combined fledge_headless_copies.py --compare-income passed against
the C++ reference from fledge-apps-income-copy.md and the rebuilt generic
runner. This includes paired declarations, unused expressions, 16 other
copies and both newly enabled built-in installer copies (053d28bd1d).

## Combined checks

Fledge 7e23e18aa9, macOS arm64 deterministic Release. Desktop AUTO
nemi_headless rebuilt, all 108 rows from headless-checksums.sh matched
257968fad3. 32/32 selected CTests passed including shared_match,
parallel_tick and ecs_derived. Offline Income producer, verify, configure,
build and 21/21 CTests passed. The new Strategy and Libraries selector
was also exercised on both real project copies with a fresh generic kit,
without a compiler, through CMake factory, data and kit verification.
Their runtime comparisons use the standalone generic executable.
See fledge-core-strategy-copy.md and fledge-apps-library-copies.md.

All 71 twin test modules together passed 657/657 in each numeric mode.
module_tests.py passed json_compose, game_document, gameplay_project,
library_startup, twin_fx_api, camera_scene, headless_replay, battle_project
and server_data. See the JSON and configuration handoffs for native checks.

## Timing

Eight alternating measured pairs after warmup. Income literals with the
saved tick wrapper, seed 37, 11000 ticks, --lua-twin-parity --require-twins
matched JSON, exit and stderr. Median process times in ms were 70.774
native to 46.176 standalone and 70.558 to 47.281 offline. A change to
amount diverged on tick 1 in both runners. The normal headless_speed.py
simulation loop with seed 1 and one worker went from 17 to 8 ms.

An older Strategy binary lacked CMakeCache.txt and a diagnostic run
timed out. Stopped the two longer probes and excluded that binary from
timings. Rebuilt the original C++ example units and registration with
-O3 -DNDEBUG against 257968fad3 Release objects. For these standalone
links used headless_speed.measure and compare directly, seed 3, 0 workers,
240 seconds of simulated play on each copy. All 4800 ticks matched
the checkpoint log and result, including the traced runs.

| Project | Native loop ms | Standalone loop ms | Checksum |
| --- | ---: | ---: | --- |
| Strategy | 630 | 223 | 535ffee823d2f279 |
| Libraries | 629.5 | 221 | d8e8e7d580c15a35 |

Progress 31.4% switched, 59.3% written. Ready grew by 796 lines.
The native host remains for OFF, unsupported projects and protected
loads. Next check other copied installers against their real registration
and data dependencies before expanding selection.
