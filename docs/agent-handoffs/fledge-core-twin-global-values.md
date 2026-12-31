# NativeLua callback values at file scope

Base 2632137682. Registration 6437809f02. Implementation 6c9bfe0d2b.
Shared progress 31.4% switched and 59.1% written. No Ready credit added.

In engine/game/NativeLua.cpp LuaTwin::load evaluates the Lua file before
reading globals. A reference such as local old=tick keeps the function
even after another assignment to tick. Calling old from the new tick
must see its own parameters and the lexical scope at the old definition.

engine/fledge/game/twin_syntax.fdg reserves a slot at that definition
when more of the module follows. A direct read of the value parses the
original function as a normal lambda once. Further reads share its identity.
The existing loader removes unused reservations before the first tick.
The specialized callback path still dispatches unwrapped hooks. Local
names take precedence, simultaneous assignments read the prior bindings,
and references to displaced scalars retain their original initializer.

## Checks

Write each of the 22 source strings from
tests/fledge/modules/twin_global_values_test.fdg to native/income.twin.lua
using MAP and RULES from tests/fledge/modules/twin_loop_fixture.fdg. Run
the original C++ Income executable with --project . --lua-twin-parity
--require-twins --quiet --seed 37 --twin-ticks 2.

- Fifteen probes intentionally added x to the Lua state. Every native
  report showed the extra value 7 on tick one.
- Four rejected files produced the expected module diagnostics for tick,
  damage, command and a failing surplus initializer.
- Three Income runs, including a wrapper around the original payout,
  completed two ticks each without divergence or errors.

After fixing a quoting mistake in the new test, the pinned interpreter
passed 41/41 fixed and 41/41 float with the twin filter on global values,
local targets, mixed, loading, local functions, redefine, file, multiple,
admission and state proxy. No full build or complete suite ran here.

Next cover initializer expressions that compute a callback dynamically.
This step supports direct references and their parenthesized spelling.
It does not evaluate arbitrary Lua file-level statements.
