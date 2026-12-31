# Ordered game JSON edits and numeric mode

Base 572bd3fa9e. Registration 398e447b24. Implementation a2483c07c6.
Shared port measurement 31.4% switched, 59.2% written.

## Scope

Compared engine/data/Json.cpp and Json.h with engine/fledge/game_data.fdg,
game_rows.fdg, data_fields.fdg, real.fdg and game/headless_json.fdg.
The native syntax scanner and indented writer already use Fledge. Standalone
parse, write, indented and parse_text_file remain the owners of those paths.

game_document.fdg adds ordered edits on owned game_data.Node values, array
indexing, exact integer and literal construction, decimal formatting, typed
tool reads and an explicit per-reader access log. Existing readers incur
no logging work. Use data.twin when a retained tree must be independent.
game_data.equal takes over the exact ordered comparison from mechanic_plan.
The collaboration editor keeps its own semantic comparison. Camera scene
serialization uses the shared writer and BW AI uses data_fields for both
configured real values and exact integers.

Native checks exposed two differences. Json::integer on 1.999999 is 2 in
fixed and 1 in float, which previously took the fixed path as well.
Fixed::parse accepts 140737488355327.5, refusing only fractions rounded
past the positive raw limit. The shared real reader now handles that unit,
leading zeroes and the original digit accumulation of long floating inputs.
The duplicate boundary handling in game/twin_tick.fdg was removed.

## Validation

Built tests/fledge/compare/old_sums/game_document.cpp with the actual
engine/data/Json.cpp and engine/core/Fixed.cpp twice, setting
NEMI_NUMERIC_FLOAT to 0 and 1 on all three translation units. Used the
existing x86_64 Fledge archive for the native scanner and writer.
An initial link with the full engine archives mixed numeric modes and
duplicated Json symbols. Removing unrelated host objects and retaining
only libnemi_fledge with dead stripping resolved it. Both references ran
successfully and produced the values in game_document_test.fdg, including
duplicate keys, default tags, round trips, boundaries, precision and errors.

After fixing a decrement syntax error, the pinned interpreter passed in
both fixed and float:

- 27/27 importing game_document_test, bw_ai_json_test and mechanic_plan
- 5/5 twin fx api, including the last Q16 unit and overflow
- 5/5 camera scene, with existing f32 constant warnings

No broad build or generated C refresh was run. Json.cpp and Json.h stay
outside Ready. C++ lint, schema and prune tools still depend on implicit
thread-local observation across existing readers. The explicit log covers
opted-in callers only. The tool conversion of arbitrary malformed
numberText literals does not implement every strtod prefix case.
Next migrate those tools and test invalid literals before retiring the
native value and row adapters.
