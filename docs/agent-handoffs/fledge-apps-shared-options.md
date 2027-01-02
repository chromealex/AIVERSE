# One parser for compatibility and standalone headless

Implementation 63bc0e7e31, generated game library 862497f86f. Base e4c58bf278.
The pinned compiler is 7e23e18aa9. The compatibility main now uses
headless_options.parse through nemi_game_fdg_options. Only the host modifies
the process environment for --planet-hpa. Values and bit patterns cross in
HeadlessFlags, the 18 texts are copied before any subsequent game call.
Standalone and compatibility diagnostics share the same stream selection.
Missing arguments still exit silently with code 2. Invalid numeric arguments
now produce the standalone diagnostic and code 2 instead of an uncaught
std conversion exception. Only decimal seconds are supported.

## Checks

Built the macOS AUTO nemi_headless target. For compatibility, compiled the
generated game C and tests/fledge/compare/headless_options.cpp with Clang
on macOS x86_64 and linked the engine runtime. Both fixed and
NEMI_NUMERIC_FLOAT passed, including unsigned limits, decimal ratio bits,
all text slots, repeat options, defaults and stream selection.

Compiled main.cpp from the base and the switch with matching x86_64 Debug
flags, current generated game object and the same existing native libraries.
Compared --help, unknown option, missing map value, incomplete desync pair,
restore with replay or zero seconds, absent report runs, absent desync inputs,
missing replay, Skirmish setup, negative seed and dump, and COW restore.
The first run missed the trailing newline on help and unknown option.
Fixed with puts for nonempty stdout. All 12 then matched on exit, stdout
and stderr excluding timing and the realtime multiplier.

Twelve alternating pairs, Skirmish --workers 0 --quiet --max-seconds 3
--seed 31, gave median process times of 1617.26 ms before and 1608.05 ms
after. This measures the whole Debug invocation, not isolated parser speed.

tools/fledge/progress.py reports 31.3% switched, 58.4% written. Legacy
lines fell by 68 to 674184. Keep the compatibility entry point for native
factories, protected projects and unconverted scripts. Next move remaining
dispatch decisions to headless_options.mode and check native project runners.
