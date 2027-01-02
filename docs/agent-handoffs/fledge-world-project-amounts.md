# File-local Lua amounts and fractional project timers

Base 6d8ca86741 synchronized as edcad48d51. Implementation a9fd2f0a45.
Last shared progress.py result was 31.4% switched and 59.3% written.

## Scope

The integer, ratio, decimal and arithmetic examples under Numbers in
docs/scripting.md worked inside a handler but failed the project catalog
when used to define shared amounts. Compared Script.cpp fxNew, fxCall
and ScriptEngine.cpp lEvery against project_hooks and twin_tick.
The project reader now checks every expression branch, replaces earlier
scalar references with their last visible values and folds single-name
declarations using the existing VM initializer. The folded value keeps
the exact Real bits. Callbacks see the original fx type. Registrations
can read a named fx value for every and on_field_threshold.

Simultaneous declarations retain their previous literal restriction.
The new path excludes world access, RNG, calls to user helpers, table
construction and concatenation. Mutable captures remain disallowed.

## Checks

Use tests/fledge/modules/project_amounts_test.fdg MAP, RULES and SOURCE as
a.json, rules.json and scripts/custom.lua, with game.json listing a.json.
Ran the existing perf-arm-OFF and perf-arm-float-old C++ Release runners
with --project . --seed 7 --max-seconds 3. The period of 0.75 seconds
gave 12, 17 and 22 gold at ticks 15, 30 and 45. The script rebinds a
local after setting its period. Both Fledge CLI runs matched every log
and the checksum at 60 ticks.

| Mode | fx.rawof(third*3) | Checksum |
| --- | --- | --- |
| Deterministic | 65535 | 121c54a6f8feb552 |
| Float | 65536 | 0e4fee07240c224b |

The pinned aggregate of project_amounts_test, project_config_test,
project_callbacks_test, project_attrition_test and project_hooks_test
passed 400/400 in each mode. The real tools.fledge.headless_data --bound
--catalog rejected this project before the change, accepted both modes
afterward and rejected game.random inside the float initializer.
No CMake, generated code or Ready change. Next check a compiled binary.
