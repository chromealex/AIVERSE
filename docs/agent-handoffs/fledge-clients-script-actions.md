# ScriptStd state actions

Implementation 2c2254ca2e.

Base `ce8cf82851`. Last measurement before integration was 31.3% switched and 57.2% written.

Compared `engine/game/ScriptStd.cpp` from `rVar` through `rHostile` with `ScriptApi.cpp` and the compiled rules. `game/script_actions.fdg` accepts typed values and resolved stat, resource, ability and technology indices. Existing trigger state, economy, unit components and combat remain authoritative. Array indices outside range do not wrap into existing rows. The typed calls ignore invalid technology, resource and ability indices where native code assumes valid authored indices.

- Raw HP and stock writes bypass normal caps. Resource addition and damage use the simulation. Research refreshes modifiers. Message interning emits no event.
- Score and tickets use team indices. ScriptApi score starts from a player. Defeat stays separate in `script_players` and `rule_api` because only the former honors the guard and emits the given reason.
- `game/triggers.fdg` shares casts, cooldown resets, tagged production replacement and all matching region updates with the typed API. The nearest hostile structure query includes destroyed structures still present in the world, excludes hostile neutrals and keeps ECS order on ties. Free casts preserve a live target and flatten their location.

`tests/fledge/modules/script_actions_test.fdg` passed 4/4 fixed and 4/4 float with the pinned interpreter and filter `script actions`. The initial test map used a boolean structure marker and had no structures. It now supplies the required footprint object. Both ordinary and free casts, a blocked cast, type flags, team and region operations, invalid indices, modifiers and defeat guards are covered.

This stage covers only these state primitives. Continue with the remaining ScriptStd bindings before marking the whole file ready. No native build or generated changes.
