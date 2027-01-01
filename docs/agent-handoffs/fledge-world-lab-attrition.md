# Lua Lab attrition via the project VM

Base a02abb8cbf. Implementation e2f088856d.
Shared progress.py measurement was 31.4% switched and 59.3% written.

## Scope

The unmodified tests/checksums/games/lua_lab/scripts/attrition.lua
and scripts/lib/grid.lua used separately from the six-script binding
failed the real compiler-backed headless catalog check. The registration
every(PERIOD, ...) needs the preceding file integer.

Compared engine/game/ScriptEngine.cpp lEvery and Script.cpp argFx with
game/project_hooks.fdg and rule_scripts.begin. Registration resolves the
last visible file integer, including signed threshold arguments and
integer arguments to fx. No untrusted initializer runs to obtain a
number. The existing declaration and callback validation keeps mutable
file variables out of the VM. Callback locals may shadow the file name.
The original registration magnitude limits remain. Arbitrary computed
arguments and wrapping a very long period to uint32 are outside the
scope of this stage.

The compiled Lab registration now reports damage and kills alongside
hits, using the common script_numbers.fx_text conversion.

## Checks

Use the MAP and RULES literals of tests/fledge/modules/project_attrition_test.fdg
as a.json and rules.json with a game.json listing a.json. Copy both Lua
files above with the scripts directory layout intact. The small map
has three players on two teams, allied cover and two exposed units.
Ran the existing perf-arm-OFF and perf-arm-float-old Release executables
with --project . --seed 7 --max-seconds 61. At tick 1200 both reported
32 hits and one kill. Damage was 38.8999 in deterministic and 38.9 in
float. The project VM matched those reports and the tick 1220 checksums
573a731dd972b3e7 and a194961fa52044c8 respectively. The compiled Lab
handlers also matched both reports.

Ran tools.fledge.headless_data --bound --catalog with the pinned compiler
and both numeric modes. Both accepted the complete project including
the imported helper. Repeating the float catalog check with PERIOD
reassigned inside every failed as expected. Tests cover rebinding by
assignment and multiple assignment, shadowing, forward references,
wrong types, zero and nonliteral initializers.

The aggregate of project_attrition_test, project_callbacks_test,
project_hooks_test and headless_lab_test passed 398/398 in each mode
on pinned Fledge. No CMake, generated code, new runner or Ready change.
Next verify the compiled executable and review nested read-only records
and inline functions for scripts/programs.lua.

## Integrated executable

Ran the original attrition.lua and lib/grid.lua with the MAP and RULES from
project_attrition_test.fdg through the compiled arm64 Release runners.
The script log and checkpoint bytes matched the original C++ host in
both numeric modes. With seed 7, one worker and 1220 ticks, eight paired
repeats of headless_speed.py gave median loop times of 5 to 3 ms in
both modes. The millisecond resolution limits these short comparisons.
