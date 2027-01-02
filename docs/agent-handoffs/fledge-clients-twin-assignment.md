# Hook assignment in imported NativeLua files

Implementation d7999f331b. Started from 71f550ddb2 with shared progress
31.3% switched and 58.0% written.

## Native comparison

engine/game/NativeLua.cpp loads the entire chunk and reads each final
global with lua_getglobal. Whether a callback was declared directly,
assigned a function literal or assigned a named helper does not affect
that lookup. Nil restores the compiled fallback.

A temporary C++ Meter probe on the build volume ran makeLuaTwin with
the first six test inputs in tests/fledge/modules/twin_assignment_test.fdg.
The command used param 3, args [1] and definition buy. Both fixed and
float gave these tick, direct, filter count, card, allow, accept and
error values. The last row logged command: meter.twin.lua:1: oops.

```
11 3 1 4 0 1 0
9 3 3 1 0 1 0
13 3 0 5 0 1 0
30 3 1 0 1 0 0
42 3 0 0 0 1 0
0 3 0 0 1 0 1
```

## Implementation and tests

game/twin_syntax.fdg accepts a function literal on the right of a single
hook assignment, or a reference to a previously declared local or global
helper. It binds only the selected helper after processing all globals.
This keeps the helper's declaration scope and source locations and uses
the existing argument and vararg machinery without a wrapper call.
The normal tick dispatch and snapshot formats are unchanged.

The pinned Fledge interpreter passed twin_assignment 3/3 in both modes.
The test exercised all six cases via match_run and the native registry,
including reset to nil, disk restore and another tick. Both Pulse test
sources ran through each assignment form for 22 ticks against expected
payouts. Additional cases checked lexical scope and source locations.
Fixed regressions passed for arity (2), shadow (2), syntax (12), file
helpers (5), redefinition (4) and admission (3). JSON, path and staged
whitespace checks passed. No full build or landing here.

NativeLua.cpp remains open. Multiple function assignments, function
factories and anonymous helpers introduced through local initializers
still need separate scope and lifetime checks. Next compare a local
function literal capturing earlier constants with a named local function.
