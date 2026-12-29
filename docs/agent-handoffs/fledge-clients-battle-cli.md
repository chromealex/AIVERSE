# The battle load command

2026-12-29. Work on `claude/project-thread-85kgdi` against `7b3e107367`, checked at `7f0aa84c3b` with Fledge `daf7494932`. Before landing, `python3 tools/fledge/progress.py` reports **31.3% moved and 55.4% written**.

## Scope

`engine/fledge/game/battle_cli.fdg` dispatches the commands from `apps/battle/main.cpp`. It delegates the [other commands](fledge-media-battle-commands.md) to `battle_commands.run` and uses the same `BattleReply`. The process host writes each nonempty stream with a final newline and returns the status. The host supplies project reads by project root and content name, a factory for compiled rule scripts and a random byte source.

`load` uses [battle_options](fledge-media-battle-options.md), defaults to [HeroDuel](fledge-sim-battle-duel.md) and selects [UnitBattle](fledge-clients-battle-project.md) with the map and rules patch for a nonempty project. Both run through the [shared load loop](fledge-clients-battle-load.md). The summary and JSON use `battle_report`, `places` and the engine JSON formatter. Allocations rejected by the server contribute individual stderr lines. The exit code compares finished against allocated matches and checks desyncs. A bad profile returns 2, a project error returns 1. GPU-TWIN and SIMD exempt for serial dispatch and one ordered report.

## Comparison

A small temporary C++ driver used the output and return statements from `main.cpp`, the result fields from `BattleLoad.h`, the original `BattleLoadResult::summary` from `BattleLoad.cpp` and existing JSON and duel objects. The first link used the wrong architecture for the cached objects. Linking the probe for x86_64 succeeded. No engine rebuild or socket access.

`tests/fledge/modules/battle_cli_test.fdg` defines the same 256 samples in `_sample`. For each, concatenate the JSON output, newline, decimal exit code, newline, then repeat for plain text. The 303,139 bytes from C++ had FNV-1a 64 digest `14685981102725877805`. Both Fledge number modes gave the same digest, including all 17 JSON members, decimal rounding and counts above 32 bits. Timings are fixture values for this comparison.

Direct `fledge test battle_cli_test.fdg` from `engine/fledge` with a temporary module link passed **245/245** on macOS arm64. Four new tests cover the digest, diagnostics, project selection with map and patch, default duel, dispatch and allocation errors. The two game runs used only simulated links. The first check caught an invalid failure expression in a test callback, fixed before running. The float run passed **243/245** with the same two known fixed-point assertions in `game/match_setup.fdg` at 361 and 381. Hosted traffic is skipped in float mode. Removed the link.

## Remaining work

Both hosts now call the Fledge counterpart of `BattleLoad.cpp`. The runner rejects invalid clocks and unrepresentable player or match counts, and requires fixed numbers. Projects using scripts require compiled instances. The native executable still needs a production I/O host and an executable-level comparison. Keep `main.cpp` out of the ready list until that is covered.
