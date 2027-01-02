# Project Lua overrides of standard match rules

Base 2533c2d11d, synchronized as 5f5259dacb. Registration 1c60a838ce.
Implementation 2f4f92eb14. Base progress was 31.4% switched and 59.7% written.

## Scope

ScriptEngine.cpp registers on, every, on_area and on_field_threshold during
loading. It also exposes game.after, named event callbacks, the simulation
event catalog, before_damage, before_command and can_build/train/cast.
The project VM already had these entry points and one standard rule override.
The other four slots of ScriptEngine::load and callStd were unreachable.

game/project_hooks.fdg now processes explicitly listed standard files in
commands, triggers, victory, waves order before user files. The existing
rule_scripts.instead and outside.script_engine_call_std dispatchers still own
scheduling and the built-in fallback. Project handlers receive tick first,
then the player and parameter or packed entity for commands. Absent formals
bind nil. Each period defaults to one. Signed integer literals and prior
immutable integer locals are clamped at zero then narrowed to uint32.
The last definition wins. A partial commands override reports its missing
slot and disables it instead of invoking the original action. Standard
callbacks by themselves create no user state. Normal game scripts still
cannot import the standard directory through require.

## Checks

tests/fledge/modules/project_standard_test.fdg drives headless_cli.run with
an ordinary project, 20 ticks, seed 7. Both native Release runners logged
waves, victory, start, build 0 1 41 and sell 0 1 2 at tick zero. Additional
waves at 7 and 14 and victories at 8 and 16 prove independent periods.
Both the native and VM runs produced 37bc5b9245893cf5 in deterministic mode
and 51a8850a01096e49 in float. With only auto_build and a negative period,
native emitted the missing std.sell diagnostic once and neither command
logged. The second test checks this disabled state and rejects cross-module
functions, foreign periods and executable period initializers.

Stage project_arity_test, project_hooks_test, project_standard_test and
project_wide_limits_test in that order in cases.fdg using build_battle.stage_sources
and the locked package. Pinned 7e23e18aa9 JIT passed 391/391 in each mode.
The interpreter also passed 391/391 in both modes with a literal period.
After changing the fixture to exercise a file constant and excluding imported
handlers from period assignment, the final interpreter run with --filter
standard passed 4/4 per mode. The first check rejected an empty lambda
parsed as a map. The disabled slot now uses a named no-op.

## Remaining

Only explicitly listed, supported standard chunks are selected by headless.
Arbitrary Lua setup code, mutations of other modules, direct calls between
custom standard functions and empty standard files remain outside this
reader. No change to CMake, generated code, native twin admission or Ready.
Verify standalone selection, save and replay on the integration build.
