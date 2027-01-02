# Parse command hooks alongside tick

Implementation 45a2030718.

Base `56a15b583b`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared the active and retired hook lists, `pushCommand`, and the four
calls in `engine/game/NativeLua.cpp:119–154,254–279` with
`engine/game/NativeLua.h`. The command table has seven integer fields,
three fixed coordinates and two one-based arrays. The definition ID of
script_command is a string passed before the command. The runtime must
check the module's command hook flag before installing filter_command.
A nil result or runtime failure means false for script_command and true
for filter_command.

`engine/fledge/game/twin_syntax.fdg` now exposes `hooks(source)` for a
nonempty set of tick, command, script_command and filter_command in any
order. It returns one block per function. Parameter names are resolved by
position and isolated per function. State accesses reuse the existing
nodes, command fields use `cmd`, lengths and indexed reads use `cmd_size`
and `cmd_item`, and the definition ID becomes `var` with text `id`.
Boolean literals carry their spelling. Return has zero or one argument.
The parser accepts fx.rawof with one argument in this mode. It rejects
duplicate or retired hooks, ambiguous parameters, command writes and
trailing code. The complete input shares one source and token budget.
`parse(source)` still requires a single tick(s) with bare returns.

Pinned `fledge check` passed on `tests/fledge/modules/twin_syntax_test.fdg`.
`fledge test --interpret --filter "twin syntax"` passed 12/12 fixed and
12/12 float. The added cases cover nonstandard parameter names, all
command fields, one-based index expressions, true/false, value and bare
returns, invalid input and the strict single-hook entry. No native build
or hook execution in this stage. Next verify evaluator and dispatch
against native return defaults and command field values.
