# Simulation sandbox conversions, math and table guards

Implementation cad3cf279b.

Follows `a86a709c1075`. Progress before integration was 31.3% switched and 57.7% written.

## Reference

Reviewed engine/game/Script.cpp sbPrint, sbSetMetatable, sbToNumber,
argInt, argFx, openSimMath and the simulation VM installation, plus
third_party/lua/lobject.c integer and float recognition. Reused the
existing match RNG, numeric owner, fx representation, print formatter
and Lua result adjustment. No second random state or numeric solver.

game/twin_base handles signed decimal and hexadecimal strings plus bases
2 through 36. Implicit decimal overflow is a forbidden float, while
explicit-base accumulation wraps at 64 bits. The two paths deliberately
differ on whitespace, plus signs and embedded NUL. Integer and fx
arguments take precedence over a supplied base. Math functions preserve
the winning input type and the first equal value. tonumber and pure math
are also available while evaluating file constants.

The evaluator resolves local aliases before built-ins and preserves the
argument tail. Lua type and math.type distinguish numbers and fx userdata.
Ordinary hook tables accept table-valued __index and __newindex chains,
__metatable protection and explicit removal with nil. Raw accesses used
by native state and IEEE operations stay separate. Module state does not
retain metatables after a hook returns.

## Comparison

Used the existing C++ genres-native headless executable with MAP and
RULES from twin_base_test and GOOD or BAD as native/income.twin.lua.
Both invocations used --lua-twin-parity --require-twins --seed 37
--twin-ticks 15. GOOD exited 0 with eight logged lines, including a NUL
byte, a final four-result helper and the zero-result print call. BAD
exited 1 with 15 intentional failures on lines 5–19. Both reported
firstDivergence -1. The original long chain of 15 branches exceeded the
importer's syntax depth. Split it into two conditions and reran the C++
comparison with the same 15 messages and source positions.

Pinned Fledge check passed for twin_hook. The interpreter passed
twin_base 3/3 fixed and 3/3 float. Both modes matched all eight lines
and 15 source-qualified errors. The alias test checks tail expansion,
ordinary table delegation, metatable removal and local shadowing.

Fixed regressions passed twin_sandbox 4/4, twin_constants 6/6 and
twin_ieee_constants 2/2.

## Limits

This stage does not add arbitrary metatable functions, access to the
built-in string or fx metatables, or general top-level statements.
Unsupported metamethods are rejected. Numeric base strings use the
available integral and decimal parsers. Locale-dependent formats and
nonintegral hexadecimal strings as the base argument are unverified.
The C++ sandbox remains pending. No new native binary was built.
