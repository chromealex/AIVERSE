# Checked local NativeLua callback factories

Base 427493c334. Registration 582da62b0f. Implementation db48aaab8f.
Shared progress 31.4% switched, 59.2% written. No Ready credit added.

LuaTwin::load in engine/game/NativeLua.cpp runs top-level assignments
with the world hidden before validating the published callbacks.
In engine/fledge/game/twin_syntax.fdg, module_chunk records a factory
declaration for each checked call. Parsing performs no evaluation. A
declaration-only checker can reject the factory marker before preparation.
The inert parsing test uses an error that must fire only during preparation.

In engine/fledge/game/twin_tick.fdg, the existing scalar initializer
evaluates arguments, including surplus expressions, pads missing
parameters with nil and binds scalar locals. The returned function has
a distinct identity per call and retains the factory's lexical scope
even if its name was rebound. Unselected calls are discarded during
compaction. Per-tick invocation uses the stored captures. No factory
body is re-executed when ticking.

## Verification

Write each of the 18 source strings in the first three tests of
tests/fledge/modules/twin_hook_factory_test.fdg to native/income.twin.lua.
Use MAP and RULES from tests/fledge/modules/twin_loop_fixture.fdg and the
original C++ Income executable with --project . --lua-twin-parity
--require-twins --quiet --seed 37 --twin-ticks 2.

- Twelve probes deliberately wrote an extra x. The original C++ reports
  showed Lua value 7 on the first tick in every case.
- Three refusals matched division by zero in a surplus argument, access
  to the hidden game global, and an explicit error.
- Three Income matches completed both ticks without divergence.

Pinned interpreter tests with the twin filter passed 48/48 fixed and
48/48 float across hook factory, hook choice, global values, local
targets, mixed, loading, local functions, redefine, file, multiple,
admission and state proxy. The fourth factory test checks static
rejection of mutable upvalues and loop bodies. No general build ran.

The implemented subset uses fixed parameters, scalar bindings and
one directly returned anonymous function. Arbitrary code, mutable
factory state and varargs are outside this subset. Next compare
conditionally returned callbacks. The AUTO catalog was unchanged.
