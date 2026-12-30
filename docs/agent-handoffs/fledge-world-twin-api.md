# Imported twin match operations

Implementation 6e43575a0e.

Base `86f3fb2c41`. Before landing, `python3 tools/fledge/progress.py` reported 31.3% switched and 56.0% written.

Both `engine/game/NativeLua.cpp` and `engine/game/ScriptEngine.cpp` open the same game API. Compared `engine/fledge/game/twin_api.fdg` with `gPlayers`, `gAlivePlayer`, `gGive`, `playerArg` and `resArg` in `engine/game/ScriptApi.cpp`, `playerInfoAt` and `fxRaw` in `engine/game/Script.cpp`, and `twinResourceName` in NativeLua. Slots include dead players in roster order. Unknown slots test false. Grants validate the player before the resource, allow dead recipients and pass signed Q16 amounts to `game_core.add_resource`. The typed name lookup reports an invalid index immediately where NativeLua returned nil. The caller supplies the hook context and typed arguments.

`tests/fledge/modules/twin_api_test.fdg` applies the operations from `examples/native/income/income.twin.lua` to a separate match and compares checksums with `resource_goal.tick` for uncapped gold at ticks 0, 1, 19 and 20. A capped stock demonstrates a real difference. The Lua binding grants 5 at capacity 5 while `Income.cpp` credits 7 directly. The tests also cover one negative Q16 step, dead players, bad names and wide indices without mutations.

Pinned Fledge check passed. Filtered `fledge test --filter "twin API"` passed 3/3 in default mode and 3/3 with `--feature float` using the test linked into the engine package. The first test draft returned Played instead of its run and failed type checking. Corrected before both runs. No native build or Lua VM was run. Next, exercise the importer and hook dispatcher with the actual income source and surface capped divergence in parity reporting.
