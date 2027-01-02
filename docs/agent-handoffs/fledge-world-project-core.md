# ScriptStd core calls in project Lua

Base e3cb7407f8, synchronized as 9ffba1f1cc. Registration 11777e3c24.
Implementation 792ea577ac. Progress on the integrated branch was 31.4%
switched and 59.7% written.

## Scope

Compared openStdApi in engine/game/ScriptStd.cpp with project query
admission and VM dispatch. Of 88 native functions only trig_started was
already exposed to project scripts. Added 49 functions, covering the whole
script_players, script_actions and script_build groups, and all 27 numeric
constants in script_std. No new gameplay implementations. The project-only
parser recognizes direct core calls and constants. File-scope scalar
initializers can use constants. A native twin gains no project-only calls.

game/twin_core.fdg converts Lua values at the call boundary. intArg ignores
non-integers, fxArg also accepts fixed values and optional writes distinguish
an absent argument from explicit nil. Player and resource indices narrow
only where C++ narrows them. Costs are ordered pairs with detached nested
tables. Integer handles, three-value coordinates and zero-result versus
one-nil returns follow the API. Invalid indices use the bounds checks of
the typed owners. Invalid stats fail rather than indexing outside a stat
array. Script combat and economy run on the existing match components.

## Checks

Used the existing Release C++ headless binaries perf-arm-reference and
perf-arm-float-old on the project constants in
tests/fledge/modules/project_core_test.fdg. Place MAP in a.json, RULES in
rules.json, VICTORY in scripts/std/victory.lua and USER or BAD in
scripts/game.lua, decoding doubled quotes. Use game.json containing
`{"maps":[{"file":"a.json"}]}` and run each binary with
`--project . --seed 7 --max-seconds 1`.

| Script | Deterministic | Float |
| --- | --- | --- |
| USER | 8891d9c3d06e6ba6 | dbe1b4843f3324c7 |
| BAD | f1ae8cae720288f0 | 8de404c15a6640a3 |

The ordinary fixture compares 11 script messages including a victory
override at tick 3, team lookup, unit presence, build costs, raw stock,
research, damage and ownership. BAD checks the ratio diagnostic, return
arity, nil writes and ignored numeric strings. All four checksums matched
the Fledge CLI in both JIT and interpreter. Pinned 7e23e18aa9 ran the
combined imports project_core_test, project_standard_test, script_actions_test,
script_build_test and script_players_test. JIT passed 392/392 per mode,
interpreted --filter "core project" passed 3/3 per mode. These focused
scenarios do not exercise every optional action. No application rebuild,
generated output, CMake or Ready edits.

## Next

38 ScriptStd registrations remain in the project VM. Bind the typed
script_waves primitives and script_triggers projections in follow-up stages.
Keep checking the actual Lua result counts and compare event/route
ordering on a real match before marking the original file ready.
