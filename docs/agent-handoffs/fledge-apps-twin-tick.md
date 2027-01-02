# Imported scalar tick execution

Implementation 1cabddaaa9.

Base 74685aa87f. Last tracker 31.3% switched and 56.0% written.
Compared NativeLua.cpp state access, per-hook errors and the Pulse
versions in tests/livepatch/generated. game/twin_tick.fdg evaluates a
validated tree against the game's own fields. Integer operations wrap,
modulo follows the divisor, and only nil and false are falsy. Locals
are lexically scoped and cleared on early returns and faults. Errors
keep earlier writes. Each tick has a 100000-operation limit.

Pinned check passed. tests/fledge/modules/twin_tick_test.fdg passed
3/3 in both interpreter modes with the two original Pulse inputs through
tick 21, lexical shadowing, early returns, modulo and error recovery.
No support yet for array state or command hooks. Next compare imported
and compiled logic in separate simulations driven by the headless CLI.
