# ScriptIeee table adapter and binary32 admission

Implementation b9360e888b.

Compared `engine/game/ScriptIeee.h`, `ScriptIeee.cpp`, the `script_ieee_bit_patterns` test in `tests/tests_world.cpp` and the earlier [bit-pattern handoff](fledge-apps-script-ieee.md) at `acf0a4eae5` on `codex/nemi-dec29-port`. Last reported progress 31.3% moved and 57.4% written.

The 18 binary32 and 10 binary64 operations already have typed equivalents in `engine/fledge/script_ieee.fdg`. The C++ host itself calls `script_float` for the rounded product sum, steering and ray traversal. The remaining grid behavior lived in the Lua table reads around this shared traversal.

- `engine/fledge/game/script_ieee_grid.fdg` checks the floating-point environment at segment entry, reads integer bit-pattern fields from `game/tables` and supplies the original walkability, burning and owner predicate. Only boolean true permits walking. Integer zero in a burning table still blocks movement. An absent second owner grants no extra access. Integer, string, boolean and absent owners compare by tag and value.
- `engine/fledge/script_ieee.fdg` reports the invalid field or argument index. Finite dot now validates all four bit patterns before checking finiteness, as in C++. In particular a malformed fourth argument takes precedence over an infinite first operand.
- `tests/fledge/modules/script_ieee_grid_test.fdg` exercises all seven native routes, corner neighbors, raw scalar equality, Lua truth, steering, overflow and signed-zero vectors. It checks integer conversion just above the binary32 midpoint at 2^62. Three ticks, a state snapshot and five more ticks reproduce the expected binary32 recurrence and the restored table bytes. The recurrence constants were checked independently with separately rounded binary32 products and sums.

The first parser check rejected nested match expressions. Returning each inner match fixed it. On `$BUILD_VOLUME`, `fledge test --interpret --filter "rule ieee"` passed the original five tests and all six new tests in both fixed and float modes. No native build, full simulation rollback or 20,000-vector differential run in this stage.

Keep both C++ files outside Ready. Fledge has no direct equality operator for script tables or payload-bearing enums. Reference-identity owners such as Lua tables and fixed userdata require a host predicate through `script_ieee.segment`. Compiled scalar operations still require the caller's per-thread environment guard. Next integrate the typed adapter when migrating a consuming grid script and verify the whole simulation against the original Lua entry.
