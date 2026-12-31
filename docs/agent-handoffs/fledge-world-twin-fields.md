# Lua grid field calls in headless

Base a3b96dceb2. Implementation 90cd8880c7.
Shared progress.py measurement was 31.4% switched and 59.3% written.

## Scope

tests/checksums/games/lua_lab/scripts/fire.lua already had an optimized
port as one of six pinned scripts. Its unchanged source in an independent
project failed with "headless: the project needs compiled rule scripts".
The test pairs it with an independent probe so the fixed Lab binding
cannot mask parser, state or event errors.

Compared GridFieldsApi.cpp and Script.cpp with the shared rule_fields
and grid_fields owners. Both ScriptEngine.cpp and NativeLua.cpp open
the field API through ScriptApi.cpp. All sixteen simulation calls now
bind in project hooks and native twins, including aliases, layer checks,
world and cell coordinates, fixed-point values, row-major search,
a callback predicate, shape writes and rectangle queries. The field
owners retain mutation and threshold dispatch. Rectangles now clip
before narrowing coordinates and keep integer totals wide. Local tables
named field retain their own members.

The compiled Lab now queries cell centers using the field resolution
and logs the burning count alongside the tree count as the original
source does every sixty seconds. No new Ready entries. This stage
does not extend the view VM or promise general Lua support. The shared
search can finish scanning a bounded region after a predicate error.
The adapter suppresses any subsequent callbacks and returns the first
error with its source location.

## Checks

Use the MAP and RULES literals of tests/fledge/modules/twin_fields_test.fdg
as a.json and rules.json, and a game.json with a single maps entry
for a.json. Copy fire.lua unchanged into scripts, then use PROBE or
SEARCH as scripts/probe.lua. Ran the existing ARM64 C++ headless
executables in deterministic and float Release modes with --seed 7
--max-seconds 61. PROBE reported fuel total 812 over 100 cells,
maximum 20 at (4.5, 4.5), 16 burning cells and one tree killed by the
falling threshold. The project VM matched those reports and the tick
1220 checksum 462973a2cefc4ca2 or 5a58cc9fde40b1e2 respectively.
SEARCH matched ordered rows, metadata, an out-of-bounds query and
three specific diagnostics in the first second, including nested
predicate error locations. A third test exercises the compiled Lab
handlers and a native twin in one match.

The pinned Fledge test stage containing twin_* and project_hooks_test
passed 375/375 in each mode. The same project with PROBE passed
tools.fledge.headless_data --bound --catalog with the pinned compiler
both with and without --wizard-float. No CMake builds or new executable.
The existing headless_lab_test passed 3/3 in both modes, including
the original six-script project, restore and replay. Next repeat the
two-script comparison with the integrated standalone Fledge executable.

## Integrated runner

4c7b41ac15 tracks twin_fields and rule_fields in both script validators.
On deterministic Release arm64 the integrated binary and 257968fad3
produced identical checkpoint logs and script messages on both projects.
PROBE finished at 462973a2cefc4ca2 and SEARCH at 5812712aab78becd.
For PROBE, headless_speed.py with seed 7, one worker and eight pairs
measured 3 to 2 ms median loop time over 1220 ticks. These small absolute
times are specific to this fixture. The combined 73 twin suites passed
664 tests in each mode.
