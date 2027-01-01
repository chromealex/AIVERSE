# Mixed function and scalar bindings in NativeLua

Implementation 4ae38bb23b. Started at 0f3971b0c0 with shared progress
31.3% switched and 58.1% written.

## Scope and order

third_party/lua/lparser.c evaluates the RHS before publishing the local
names or storing assignment destinations from right to left. The VM fills
missing results with nil and evaluates surplus expressions. NativeLua.cpp
examines the final globals only after the whole chunk succeeds.

game/twin_syntax.fdg now parses scalar and function positions together.
Temporary slots keep result positions aligned until the existing
initializer and compaction passes finish. The helper visible in a
function literal comes from the earlier scope. A single local literal
does not require another alias in its invocation frame. Neither the
tick evaluator nor the snapshot format changed.

## Comparison

Two temporary C++ probes on the build volume ran makeLuaTwin for Meter
in both modes. They called tick, command, filter and script command buy
with param 3 and args [1]. The successful inputs from twin_mixed_test.fdg
produced these values in fixed and float. Columns are tick, direct,
filters, card, allow, accept and error count.

```
11 3 0 0 0 1 0
0 4 0 0 0 0 0
3 10 1 2 1 1 0
10 45 0 1 1 1 0
18 3 1 2 1 1 0
26 3 1 2 1 1 0
10 0 1 2 1 1 0
33 11 1 0 1 1 0
0 3 1 2 1 1 0
1 3 1 2 1 1 0
32 3 1 2 1 1 0
```

The seven admission refusals agreed on the diagnostic and left the live
match checksum unchanged in Fledge. The remaining probe checked rejection
of a trailing comma. The original twin_assignment check rejected a valid
surplus 0. Both C++ variants ran it and refused the trailing comma instead.
The initial new fixture omitted Meter's compiled card callback, which
surfaced on nil fallback. Registering the original handler fixed the test.

The pinned interpreter passed twin_mixed 3/3 fixed and 3/3 float. Fixed
regressions passed assignment (3), local functions (3), syntax (12), file
helpers (5), constants (6), groups (5), functions (7), redefinition (4)
and admission (3). JSON and staged whitespace checks passed.

## Cost and remaining work

A pinned fledge run probe used local n=7 and a local f adding n to s.v.x.
It compared separate tick=f command=nil assignments with tick,command=f,nil.
After 100 warmup ticks each, eight alternating pairs of 2000 ticks timed
with time.monotonic had medians 1.908 and 1.895 ms. Both reached 112700
with no errors. This checks equivalent execution paths after import.
It does not measure application startup or the full Release suite.

Keep NativeLua.cpp and Script.cpp open. General function factories,
mutable file data and arbitrary Lua expression lists remain outside the
importer. Compare immutable local table initializers before extending
that boundary.
