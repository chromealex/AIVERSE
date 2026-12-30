# NativeLua sequence library

Base `08b7a2b890`. Implementation `17044bc6c9`. Last reading before integration was 31.3% switched and 58.4% written. No files move to Ready.

## Comparison

engine/game/Script.cpp opens luaopen_table for the simulation sandbox used by NativeLua.cpp. Compared tpack, tunpack, tinsert, tremove, tmove and tconcat in third_party/lua/ltablib.c. The new engine/fledge/game/twin_sequence.fdg uses twin_tick storage, table lookup and update, and instruction and string budgets. The parser accepts namespace calls as expressions and statements. Local names still shadow the table namespace.

Tests preserve trailing nils and tuple counts, overlapping moves and negative indices, empty ranges, aliasing and copied NativeState rows. The initial focused check rejected statement calls as assignments. The parser now checks the same method list in both contexts.

## Executable comparison

Used examples/native/income/income.twin.lua with the project from tests/fledge/modules/twin_loop_fixture.fdg and --lua-twin-parity --require-twins --quiet --seed 37 --twin-ticks 420. The edited source replaced ipairs(game.players()) with ipairs({table.unpack(game.players())}). Before the change the Fledge host rejected that edit at token 60. The original C++ Income executable and updated Fledge executable both completed 420 ticks with firstDivergence -1 on both scripts.

Wall times in ms for the entire subprocess, one warmup discarded and three measured launches. All executables were x86_64. The Fledge comparison used the existing Mac Debug binary and a separate build_battle.py headless C export compiled and linked with the same Mac flags and runtime objects outside the repository. The native Income runner had its own build configuration. These small samples include startup and filesystem variation and cannot isolate VM throughput.

| Host | Original median | Edited median |
| --- | ---: | ---: |
| Native C++ Income | 1215.51 | 1213.79 |
| Fledge before | 33.90 | rejected |
| Fledge after | 32.55 | 33.88 |

With five ticks the same C++ and updated Fledge binaries produced the same eight GOOD lines and five BAD line-numbered errors from tests/fledge/modules/twin_sequence_test.fdg. After the binary comparison an additional guard for a maximal sparse border and its test were added. The final pinned Fledge 1.0.0 (7e23e18aa9) regression including twin_sequence and the previous local cleanup subset passed 87/87 fixed and 87/87 float. JSON, privacy and diff checks passed.

No binaries or generated sources entered Git. Regenerate local kits at integration. table.sort and general userdata adapters remain outside this stage. Numeric string coercion, errors on unsupported argument types and exact Lua allocation limits may differ. The importer enforces its own budget for large traversals.
