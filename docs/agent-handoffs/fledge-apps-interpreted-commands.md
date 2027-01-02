# Live command handlers in interpreted Fledge

Registration 4dc96bba06, source 1023cd392a and generated library
a2fb82698b. Compared engine/game/NativeLua.cpp pushCommand and its four
dispatch paths. See docs/fledge/apps.md for the public hook mask and
command layout. The interpreter and native code are still separate
runtimes. Interpreter builds select one callback owner per installed
module for both ordinary matches and comparisons.

The script receives a detached command in game/script_order.fdg order.
Counts and signed 64-bit entity bits are preserved. The host scopes
order access to a callback, writes results on success only and restores
the base callbacks on replacement. Missing hooks use compiled handlers.
A trapped filter allows the order and a trapped script_command declines
it. The interpreter build stops the match before advancing its tick on
a trap. The old Lua host could continue after logging a hook error.
A hook signature mismatch is diagnosed on the first attempted invocation.
The optional hooks() probe uses the pinned compiler's missing function
diagnostic. Verify that distinction on the next compiler upgrade.

Checks on arm64 macOS, compiler 7e23e18aa9:

- script_order_test.fdg passed 3/3 in JIT and interpretation in fixed
  and float. The 20-module group passed 485/485 in all four variants.
- fledge_interpreted_commands.py passed 3/3 fixed and 3/3 float with
  libnemi_script. Income has no stock filter; the fixture explicitly
  declares one and tests rejection without that declaration. GameCore
  filters built-in orders, so rejection uses CMD_SCRIPT. Direct native
  commands use the registered native handler. Verified costs, grants,
  command-only fallback tick, static reset and fresh restore.
- All four selected Release CTests passed, including C++ bindings,
  script decisions, out-of-range order access, invalid masks, Pulse
  live and parity checks. Generated C passed both syntax checks.
  The fledge-apps manifest passed structural validation.
- For 4000 increments by 32 on a detached Pulse state, 21 paired
  Release medians were 2.601 ms in the original NativeLua handler and
  0.532 ms in the new interpreter C API with a prepacked order.
  Both ended at 128000. A separate JIT measurement including command
  packing and dispatch took 1.50 to 1.61 ms for 4000 orders.
- Eleven paired end-to-end medians for 18000 ticks and a save at
  second 900 were 51.05 vs 31.02 ms for Pulse v1 and 50.38 vs
  30.52 ms for v2, native C++ first. Income parity over 300 ticks
  took 19.04 vs 11.06 ms, C++/Lua first.

The default host still needs legacy scripts for unconverted projects.
Next migrate generated project scripts and their activation and test
the remaining script state and host APIs before removing NativeLua.
Progress 31.4% moved, 59.9% written.
