# Imported command hooks in a match

Implementation 368a6ac77b.

Branch `codex/nemi-dec29-port`, starting revision `56a15b583b`.
Last engine tracker 31.3% switched and 56.0% written.

Compared `engine/game/NativeLua.cpp`, `Native.cpp` and
`ScriptEngine.cpp` against the imported income module. Command numbers
select the first matching module. A missing hook retains its compiled
implementation. An undeclared filter rejects the whole import at load
time. For declared filters Lua nil and errors allow the command through.

A rules command with a native id selects that module once after argument,
clock and stock checks. The twin receives the definition id. Returning
false, nil or raising an error retains earlier state writes, skips payment
and does not retry through the ordinary rules handler. Acceptance pays
and starts the cooldown. The fixture registers both Fledge dispatch tables
and checks neither old handler runs under an imported script_command.

`tests/fledge/modules/twin_orders_test.fdg` passed 3/3 with the pinned
interpreter in fixed and float modes. An additional rollback probe
failed because the buy cooldown survived restoring a pre-purchase moment.
Track this separately in match_run. No native build or full suite run.
