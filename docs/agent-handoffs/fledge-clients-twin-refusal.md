# NativeLua load refusals and mod tick diagnostics

Branch `codex/nemi-dec29-port`, implementation `9365ae6592`. Shared progress reading before integration was 31.3% switched and 58.3% written.

## What failed

On Fledge `7e23e18aa9`, the headless parity test expected a generic parser prefix after the module ID. The loader already included its own target label but described a bare top-level name as a missing equals sign at token 2. The mod tick test still expected a message without the Lua source location. Both failures were reproducible with the current source, with no evidence of an arithmetic or compiler regression.

## Reference and scope

`engine/livepatch/LuaTwinParity.h` prepends the module ID to the refusal supplied by `engine/game/NativeLua.cpp`. That loader adds the Lua target. `engine/game/Script.cpp` uses the chunk filename and restores the full name if Lua shortened it. In `third_party/lua/lparser.c`, exprstat treats a lone name as a failed call statement and restassign requires an equals sign once a comma starts a target list.

The extended scanner in `engine/fledge/game/lua_tokens.fdg` now recognizes semicolons. `twin_syntax.fdg` preserves Lua separators, distinguishes those two parse errors at EOF, a separator or the next name, and shares the filename formatter with `twin_tick.fdg`. The strict single-tick parser is unchanged. Other unsupported syntax retains the bounded parser's diagnostics. No per-tick search for source positions was added. The plan and paths are in `docs/fledge/clients.md` and `docs/features/fledge-clients.json`.

## Verification

A temporary C++ driver called makeLuaTwin for ten top-level inputs in fixed and float. With the parity formatter's ID prefix, the exact report for the first sorted source was `income: lua:income: income.twin.lua:1: syntax error near <eof>`. In both modes calling the failing tick twice gave two errors and one logged `[lua:income] tick: income.twin.lua:1: bad`. The fixed probe accepted separated statements and refused code following a return.

The default sandbox initially blocked temporary test directories. The scoped test was repeated on the designated build volume. The current headless link line uses Fledge. Existing native headless executables lacked the income registration, and initial probes constructing a simulation against other fixed builds crashed. The successful fixed runtime probe used the current native livepatch test libraries. Float used the existing float engine build. No package or generated source changes were needed.

Pinned `fledge test --interpret` with the matching test-name filters passed in both fixed and float. All files are under `tests/fledge/modules/`.

- `headless_rules_test.fdg` 5/5 filtered headless rules, including exact refusal, sorted discovery, missing twins and no executed ticks.
- `mod_tick_test.fdg` 3/3, including unchanged stock after two ticks, two failures and one exact log message.
- `twin_admission_test.fdg` 4/4, including continuation after refused reloads, EOF line counting and valid separators.
- `twin_syntax_test.fdg` 12/12 and `lua_tokens_test.fdg` 9/9.

The complete module matrix remains with the integration owner. Next check the two formerly failing modules in that run.
