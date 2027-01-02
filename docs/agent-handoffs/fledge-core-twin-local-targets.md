# Mixed local and global NativeLua targets

Base 3e354a3022. Registration bfb2db625a. Code and regression 5f92dbf181.
Shared progress 31.4% switched, 59.1% written. No Ready credit added.

NativeLua.cpp LuaTwin::load runs the chunk before reading the retired
and current names from the global environment. The previous loader chose
the destination scope from the first target and rejected a mixed list.
The module parser in engine/fledge/game/twin_syntax.fdg resolves each
target independently and preserves the lexical slot across writes. A
new local declaration creates a separate slot. File-level const and
close locals cannot be reassigned. engine/fledge/game/twin_tick.fdg
collects the original values before updating captured cells so swaps
and repeated targets follow Lua write order. Scalar initializers read
the binding active at their source location. Compaction remaps both
ends of each assignment.

## Verification

Run the 23 source strings from tests/fledge/modules/twin_local_targets_test.fdg
individually as native/income.twin.lua with MAP and RULES from
tests/fledge/modules/twin_loop_fixture.fdg and the original C++ Income
runner using --project . --lua-twin-parity --require-twins --quiet
--seed 37 --twin-ticks 2.

- Twelve probes deliberately wrote an extra x. The C++ report showed
  divergence on tick 1 with Lua value 7 in eleven probes and 1 when
  the later local shadowed the original captured by tick.
- Six invalid sources matched the exact refusal at tick 0, including
  validation of the unshadowed global and initialization errors.
- Five fallback and payout sources matched for both ticks with no errors.

Pinned fledge test --interpret filtered on "twin " passed 38/38 fixed
and 38/38 with --feature float, importing twin_local_targets, twin_mixed,
twin_loading, twin_local_functions, twin_redefine, twin_file, twin_multiple,
twin_admission and twin_state_proxy test modules. The first scripted float
invocation passed both option words as one argument and printed help.
Repeating with separate arguments succeeded. No Release build or full
module sweep was performed in this worktree.

Next cover arbitrary file-level control flow and reading a global hook
function as a first-class value in another initializer. This stage uses
the existing restricted expression parser and local function aliases.
