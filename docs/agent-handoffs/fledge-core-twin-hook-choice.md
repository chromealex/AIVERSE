# Short-circuit callback selection in NativeLua

Base ad5e3064e2. Registration e9bc5f6c55. Implementation c940ac84e5.
Shared progress 31.4% switched, 59.2% written. No Ready credit added.

LuaTwin::load in engine/game/NativeLua.cpp runs the file with the world
hidden and only then checks the final callback values. Lua and/or return
one of their operands. In particular 0 is true and false is a non-nil
value that fails the current callback type check.

The module loader in engine/fledge/game/twin_syntax.fdg resolves named
and anonymous functions to their declaration slots without evaluating
their bodies. In engine/fledge/game/twin_tick.fdg the existing initializer
evaluator chooses the operand. The selected value becomes an immutable
alias before compaction, using the same parameters and file frame as a
direct alias. Selection occurs once during loading. This preserves
simultaneous assignment, local shadowing and the old callable after a
global is replaced. No new runtime dispatch or custom Lua evaluation.

## Checks

Write each of the 23 source strings from tests/fledge/modules/twin_hook_choice_test.fdg
to native/income.twin.lua with MAP and RULES from tests/fledge/modules/twin_loop_fixture.fdg.
Run the original C++ Income executable with --project . --lua-twin-parity
--require-twins --quiet --seed 37 --twin-ticks 2.

- Fifteen probes intentionally added x to Lua state. The original C++
  report showed the extra value 7 on tick one in every case.
- Five rejected files matched the expected diagnostics, including a
  chosen error, a retired function and a false callback.
- Three Income matches completed both ticks without divergence.

The pinned Fledge interpreter passed 44/44 fixed and 44/44 float
with the twin filter on hook choice, global values, local targets,
mixed, loading, local functions, redefine, file, multiple, admission
and state proxy modules. No CMake, kit or complete module build here.

Next compare calls of file-local factories during initialization.
This step covers selecting a function without executing it at load time.
General Lua file-level statements remain outside the checked subset.
