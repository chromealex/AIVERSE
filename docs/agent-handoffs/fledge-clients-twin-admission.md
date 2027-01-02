# NativeLua admission for nil, absent and invalid hook globals

Implementation 46856dea26.

Follows `0007612c4b`. Branch progress before landing was 31.3% switched
and 57.7% written.

## Reference and scope

NativeLua.cpp loads a chunk, runs its top level with world functions
hidden, then checks kRetiredFns before kFns. Undefined or nil globals
keep their compiled callbacks. A non-function, non-nil hook is refused.
Only an actual filter function needs the command declaration.

twin_syntax.chunk returns bodies and the file declaration list separately.
twin_tick.prepare_module validates and evaluates the declarations even
for a file containing no hooks. It checks retired globals in native order,
then tick, command, script_command and filter_command. twin_hook reports
the module id before the reason. The direct syntax.hooks helper retains
its executable-body requirement. Live editing still checks payload size,
the current state's adopter and compiled fallback compatibility.

## Comparison

Ran the existing C++ genres-native headless executable with MAP and RULES
from twin_admission_test and each source in native/income.twin.lua,
--lua-twin-parity --require-twins --seed 37 --twin-ticks 2.
All 13 runs had firstDivergence -1. Four returned success, covering
tick=nil, a comment, two nil assignments and a local damage helper.
Nine refusals covered false tick, numeric command, missing filter
declaration, reversed retired names, multiple wrong hook types and
four initializer failures. unit_speed outranked damage. A failing
tonumber initializer outranked a retired function. No executable was
rebuilt for this comparison.

The first fallback test compared full checksums, which include live
source marks. The gameplay comparison now uses state_checksum, the same
entry as headless_twins, while checking the active source separately.

Pinned Fledge check passed for twin_hook. The interpreter passed
twin_admission 3/3 fixed and 3/3 float, including continued gameplay
after save and reload and retention of the previous source on failure.
Fixed regressions passed twin_commands 3/3, twin_file 5/5 and
twin_syntax 12/12.

## Remaining

Only the imported dialect is accepted. Duplicate assignments, arbitrary
Lua statements and mutable globals are outside this stage. Empty edit
payloads remain distinct from a nonempty comment. The original C++
files remain pending.
