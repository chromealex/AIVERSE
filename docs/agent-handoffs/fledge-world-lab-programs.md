# Lua Lab unit programs through the project VM

Base a3af0762bd. Implementation ef2955d501.
Shared progress.py measurement was 31.4% switched and 59.3% written.

## Scope

Compared tests/checksums/games/lua_lab/scripts/programs.lua and
scripts/lib/grid.lua with the ScriptEngine project host and the separate
compiled Lab registration. game/project_hooks.fdg admits a file-local
record of named, nonempty lists of literal rows. A local may select a
list by key, test it in an if and enumerate it with builtin ipairs.
Only scalar fields of rows may escape. The checker conservatively tracks
selected names throughout a callback, so reuse of a name in another scope
can still be rejected. Nested data exports from required modules, arbitrary
mutable captures and computed initializers remain unsupported.

game/twin_tick.fdg also freezes the actual list and row records. The
existing module closure binding now serves inline conditions and actions
after rejecting constructor self-capture. game/lab_rules.fdg restores
the ordered action counts in the 60-second log.

## Checks

Use MAP and RULES from tests/fledge/modules/project_programs_test.fdg
as a.json and rules.json, and a game.json listing a.json. Copy both
unmodified Lua sources above under scripts with their relative paths.
The existing perf-arm-OFF and perf-arm-float-old C++ Release executables
ran --project . --seed 7 --max-seconds 61. At tick 1200 each reported
programs with focus_weakest=120 and retreat=60. At tick 1220 the hashes
were c59e6f62b4f1240c and 5c869ae4363d443b respectively. The Fledge
project CLI test matched both outputs. The compiled Lab handlers also
matched the reports.

The first negative run caught a shadowed ipairs via a local lambda.
After the guard, pinned Fledge passed 398/398 in each mode combining
project_programs_test, project_callbacks_test, project_hooks_test and
headless_lab_test. The real tools.fledge.headless_data --bound --catalog
check admitted both modes and rejected a float fixture attempting
prog[1].value=3. No new binary, generated code, CMake or Ready changes.
Next compare the compiled executable and review other Lab scripts.

## Integrated executable

Ran the original programs.lua and lib/grid.lua with the MAP and RULES from
project_programs_test.fdg through the compiled arm64 Release runners.
The script log and checkpoint bytes matched the original C++ host in
both numeric modes. With seed 7, one worker and 1220 ticks, eight paired
repeats of headless_speed.py gave median loop times of 5 to 4 ms in
both modes. The millisecond resolution limits these short comparisons.
