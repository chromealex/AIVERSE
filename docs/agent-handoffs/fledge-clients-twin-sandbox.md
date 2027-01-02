# Imported simulation random draws and Lua output

Implementation 0b30082ffb.

Follows `6957aff503`. Branch progress before landing was 31.3% switched
and 57.6% written. This stage leaves the C++ owners in place.

## Comparison

Compared Script.cpp mRandom and sbPrint, ScriptApi.cpp gLog and openGameApi,
NativeLua.cpp loading and the per-module stream callback, and core/Random.h.
Both game.random and math.random draw directly from game/chance using the
match RNG. No separate RNG, seed or save fields are introduced. A zero-arg
call consumes the upper 16 bits as a fixed fraction. One and two bounds
are inclusive. The span check uses unsigned subtraction before the draw,
so signed extremes fail without advancing the stream. File constants
cannot consume the match RNG during import.

game.log joins with spaces, uses type names for booleans and stops string
arguments at a NUL. print joins with tabs, preserves string lengths and
renders boolean values. Both return zero results. twin_tick bounds text
output and supports local shadowing of print. twin_hook attaches an optional
diagnostic writer to existing and future hooks. The headless entry sends
each complete line to the standard stderr writer independently of quiet
and the ordinary script log. Existing in-memory entry points can omit
the writer. The callback and output are outside saves and checksums.

## Checks

* Pinned Fledge check passed for twin_sandbox, twin_hook and headless_cli.
  The interpreter passed 4/4 fixed and 4/4 float in twin_sandbox_test.
* Used MAP, RULES and the first Lua body from that test in a temporary
  Income project with existing C++ headless, seed 37. The first draw
  produced 14423 Q16 steps (0.2201). Next came 1, 2, 2502330789, 6, 0
  and 41966 steps. Both interpreter modes matched the numeric sequence
  and all four C++ stderr lines byte for byte. The parity comparison
  diverged on tick 1 as expected because only the twin consumed draws.
* The final test uses the second Income body with --quiet, --require-twins
  and two ticks. The native comparison returned ok with firstDivergence -1.
  Both implementations emitted the same four lines including tabs,
  repeated messages and the module prefix. The test also checks that
  diagnostics stay out of the report.
* Tests cover invalid intervals, unchanged RNG on errors, zero results,
  embedded NUL, output-only checksum neutrality and local print overrides.
  No CMake build or full integration gate was run in this stage.

## Next

File-level print statements, general math library calls and diagnostic
writers for replay, playtest and desync tools remain separate work.
