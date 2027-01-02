# File-level IEEE operations in imported hooks

Implementation ebc0a5412d.

Follows source locations `0b27f3cdff` and handoff `7df89577e8`.
Progress before integration was
31.3% switched and 57.7% written.

## Reference and implementation

Script.cpp opens ScriptIeee in the simulation sandbox. NativeLua.cpp
hides the world API and math.random when executing a file. The pure
f32 and f64 functions stay available. ScriptIeee.cpp returns the sine
and cosine bit patterns separately. Lua adjusts a non-final call or a
parenthesized result to one value. A final unparenthesized call supplies
all results to a declaration or enclosing call.

The importer now uses the same twin_ieee.call as a running hook, with
no game instance or world operations. Arithmetic stays in script_ieee.
Inline point, owner and grid tables used as arguments live only through
the declaration. The hook holds scalar results and clears scratch records
before any invocation. Invalid discarded calls still fail installation.
Short-circuited calls do not execute. The parser reserves both API names
to avoid treating a shadowed name as the built-in operation.

## Checks

Used MAP, RULES and SOURCE in twin_ieee_constants_test with the existing
C++ headless executable, --lua-twin-parity --require-twins --seed 37
--twin-ticks 2. C++ returned ok=true and firstDivergence=-1. The test
compares its single stderr line including all 18 tab-separated results.
The sine and cosine of one were 1062693540 and 1057640768. Passing both
directly to f32.add returned 1068555762. Assignment of a parenthesized
call left the next binding nil. Grid segment traversal returned true.

Pinned Fledge check passed for twin_hook. The interpreter passed
twin_ieee_constants 2/2 fixed and 2/2 float. Both modes matched the
C++ output. Fixed regressions passed twin_constants 6/6 and twin_ieee 3/3.

## Remaining

Top-level mutable tables, user-defined initializer functions and
shadowing of built-in API tables remain outside the imported subset.
The original NativeLua files stay pending. No new native binary was built.
