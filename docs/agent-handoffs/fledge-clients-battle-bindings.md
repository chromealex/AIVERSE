# Battle host and compiled rules

Implementation 815b6fe575.

Base `59bdc53484`. Before landing, 31.3% switched and 57.1% written.

## Source comparison

- `HeroDuel.h` maps to the [duel host](fledge-sim-battle-duel.md). Checked home positions, loadouts, commands, hash order, outcome and event bytes, bullet creation and deferred destruction. Setup now reads team and rule integers through the active Real format and preserves wide literal bits. An empty offline map produces no heroes. The host still requires representable player slots.
- `BattleLoad.h` maps to `battle_options.Config`, `battle_load.Host`, per-client hands, `Seat` and `Result`. Optional settings represent the custom-settings flag. Verified defaults against the header separately from the CLI defaults. Map ticks, maximum duration and ticket lifetime use the original 32-bit arithmetic before widening. The [load runner](fledge-clients-battle-load.md) rejects unsupported dimensions, invalid clocks and float lockstep.
- `UnitBattle.h` maps to [project loading and bot options](fledge-clients-battle-project.md). Inline maps override filenames and the empty selector uses the first manifest map. The original filter still allows the two direct-control commands. The [CLI](fledge-clients-battle-cli.md) now selects a compiled binding for rules followed by map scripts, checks imported sources before allocation and creates separate script state for every client and reconnect.
- Reviewed all branches of `main.cpp` against `apps/battle/fledge/main.fdg`, `battle_commands`, `battle_options` and `game/battle_cli`. The [command comparison](fledge-media-battle-commands.md) covers ticket fields, control and ping. The previous [entry point check](fledge-apps-battle-main.md) exercised script-free projects. Keep `main.cpp` outside Ready until the updated executable passes the scripted project check. The Fledge host validates project paths and uses registered Fledge rules. It cannot execute arbitrary Lua at runtime.

## Verification

The standalone entry passed `fledge check` with temporary transport links. The filter `battle binding` in `tests/fledge/modules/battle_bindings_test.fdg` passed 4/4 fixed and 4/4 float. Peer creation runs only in fixed. The tests cover script order, transitive source changes, rejection of a modified standard raid source, distinct state after reconnect, fractional settings, oversized team literals, unsigned match length and an empty offline duel. The existing CLI profile and map error test passed in fixed. `python3 -B tests/tools/fledge_headless_map_rules.py` passed 6/6 without building.

No native build, live transport or full suite during this stage. Next build with `tools/fledge/build_battle.py --app battle --rules MODULE --rules-project PROJECT --rules-map MAP OUTPUT`. Compare a scripted hosted match with the original, then rerun the offline and loopback tests. Entry point callers now pass a binding selector to `battle_cli.run` and `load` so clients never share script state.
