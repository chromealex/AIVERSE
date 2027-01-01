# Script command deadlines

Implementation 18e045e8da.

Base 85a2b518d3. Migration before landing stood at 31.3% switched and 56.0% written.

## Native comparison

engine/game/ScriptEngine.cpp, ScriptEngine::payScriptCommand, multiplies the command cooldown in seconds by the tick rate, quantizes the product through engine/core/Fixed.h q16 and rounds up to whole ticks with a minimum of one for a positive cooldown. A rejected order consumes nothing. Deadlines are 32-bit unsigned tick numbers.

game/rule_scripts.fdg now applies num.steps after multiplication for both script and native orders. Computing the ceiling from the first positive Q16 step avoids overflow when adding 65,535 would exceed a signed long. Masking the sum with 0xffffffff preserves the native ready row at wraparound. Zero cooldown still creates no rows.

## Verification

The new tests/fledge/modules/script_cooldowns_test.fdg cases all failed before the change with --feature float. At tick 100, a 0.0500001-second cooldown at 20 Hz gave 102 instead of 101. At 50 Hz, 0.14 seconds gave 8 ticks instead of 7. A quarter Q16 step over a whole tick added an unwanted tick. In fixed mode the first example correctly requires two ticks because seconds are rounded before multiplication.

After the change the pinned interpreter passed 3/3 tests selected by "script cooldown" in each mode. Cases also check rejecting an early repeat, accepting at expiry, independent seat deadlines, native command dispatch, exact archive bytes, unsigned wraparound, zero duration, sub-step duration and the half-step threshold. A separate integer check agreed with the native ceiling formula on 53 boundary values. No native build or full application run was performed. Next run these cases with the complete module suite.
