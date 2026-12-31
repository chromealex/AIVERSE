# Lua literal formats for headless

Base deaf61e3df integrated as 61ed5aadc5. Implementation ae593875d8.
Shared progress.py measurement was 31.4% switched and 59.3% written.
The --left report had no outstanding engine/bots, engine/net/server or
apps/server files. Script.cpp still accounts for 890 source lines in
engine/game. Keep Script.cpp and NativeLua.cpp open.

## Admission and execution

Compared Script.cpp kPrelude and third_party/lua/lstrlib.c str_format,
checkformat and addquoted. The shared twin parser recognizes direct
string.format calls. The binder respects a shadowing string local,
validates a literal format before AUTO, and compiles an operand list once
per binding. The renderer handles c, d, i, u, x, X, o, q, s and literal
percent signs, with Lua flag restrictions, two-digit width and precision,
64-bit signed and unsigned boundaries, bytes and quoted control characters.
The prelude address guard also catches the second percent in %%p. All
arguments, including unused extras, go through the ordinary safe_tostring
policy when required. String and instruction budgets still apply.

Unsupported conversions including floating point, dynamic formats,
aliases of the global formatter and string method syntax stay outside
this admission path. The syntax plan caps a single format at 4096 parts
before adding the last conversion and trailing literal. The numeric
string conversion uses the engine integer scanner and integral f64
fallback. No claim of full Lua coercion or all malformed input messages.

## Checks

Ran the Income twin from tests/fledge/modules/twin_format_test.fdg via
the native income runner and the twin_loop_fixture project at seed 37.
Five output lines agreed, including an unused metatable conversion,
a local string override and two trailing values. firstDivergence was -1.
The older Income runner uses a longer prelude and reports line 53 for
format errors. Compared the project test against the current C++ prelude
in perf-arm-OFF, which reports line 31. The first Fledge test fixture
ended before tick 1 when no survival condition was specified. Using
the same survival rules as the native fixture exercised all errors.
All three focused tests passed in both numeric modes.

For a real map use tests/tools/fledge_project_hooks.py project() and its
scripts/tick.lua, replacing "dispatch=" .. tick with
string.format("dispatch=%d",tick). On the staged triggerlab project the
tests/tools/fledge_headless_targets CMake fixture selected ON under AUTO
with the pinned compiler. Editing the format to %.4f selected OFF.
A temporary Fledge entry called headless_cli.run with the same project
and --seed 1 --workers 0 --max-seconds 3 as the original ARM64 C++
executables. The three dispatch lines and tick 60 checksum matched
in both modes, deterministic 5f720032855d3bc0 against perf-arm-OFF and
float 371045ae48a92656 against perf-arm-float-old. No new C++ build.

Final pinned fledge test twin_format_test.fdg and the --feature float
variant passed 375/375 each in a temporary stage containing the engine
sources, manifests, twin_* modules and project_hooks_test.fdg. Next run
the compiled standalone executable on the same triggerlab case and track
the new parser dependency in the CMake catalog reconfiguration list.
