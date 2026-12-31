# Live twin call scope

Base 1e3d3999dd. Registration db30969fec. Implementation 59b1f48045.
See game/twin_tick.fdg and game/twin_hook.fdg under engine/fledge.

NativeLua.cpp Scope clears the meter per hook and ScriptInternal.h
sets the one million instruction default. The Script.cpp count hook
reports exhaustion without a source line. A 25,000 iteration sum passed
on the C++ Income runner and failed on the previous Fledge 100,000 cap.
Live hooks now have their own meter and exhaustion flag. Project and
standalone expression limits stay separate. A single integer local sum
can charge the original interpreter cost directly and accumulate modulo
2^64. Profiling and partial exhaustion retain the interpreter. Empty
literal true loops skip directly to exhaustion when profiling is off.

## Verification on Mac arm64

Run python3 tests/tools/fledge_twin_scope.py "$NATIVE_INCOME" "$FDG" --repeat 7
with a C++ host linked to makeLuaTwin and the standalone Release runner.
Exit status, decoded report, stderr and recovery matched. Median whole
process milliseconds after warmup, alternating order, C++ Lua then Fledge

- 1,200 normal ticks 199.76 to 9.38
- two ticks with the long sum 19.83 to 5.36
- two endless loops then a successful tick 27.65 to 5.41

These are local executable timings. The original Income binary's build
flags were not independently verified. The separate Release reference
257968fad3 in fledge_project_orders.py --repeat 11 measured orders
19.69 to 8.41 ms and budget 19.31 to 7.88 ms with matching hashes.

- tests/tools/fledge_headless_income.py passed including 20,000 operands.
- tools/fledge/module_tests.py passed twin_live twin_loading twin_command_tables
  twin_state_proxy project_limits project_wide_limits project_budget headless_cli.
- Initial combined suite failed multiple-key validation and trigger location
  expectations. Native checks and test fixes a162c74964 and 99456ed5b7
  restored 644/644 fixed and 644/644 float across 67 imported modules.
  The new progression test initially expected 7 instead of 1 after
  offsetting sums. Corrected and rerun in both modes.
- Release CTest passed 32/32 headless, automatic project and wizard,
  playtest, parallel tick, shared match and derived ECS checks.
  headless-checksums.sh matched all 108 rows from 257968fad3.

Progress 31.4% switched and 59.1% written. No Ready credit added.
VM operations and Lua bytecode counts can diverge near the ceiling.
Next compare boundary cases and unsupported module initializers before
retiring the native fallback. See the accompanying loading, state proxy,
command table, multiple assignment and trigger diagnostics handoffs.
