# Scripted construction and sale queries

Implementation c3fa09e8a0.

Base `72fc58258a`. Last shared progress measurement 31.3% switched and
57.2% written.

## Scope

Compared `engine/game/ScriptStd.cpp` from `rRatio` to `rUnitType`, including
`pushCost` and `readCost`, and the payment and refund logic in `GameCore.cpp`.
`engine/fledge/game/script_build.fdg` exposes the eleven calls for compiled
rules. It uses the current match, side components and unit generations.
Training, spot search, payment, refund and placement delegate to
`game/game_core`. The typed API passes a vector for the three coordinates
and uses zero-based arrays. A missing cost is distinct from an empty type
cost. Snapshots copy every amount before a script can edit it.

The indexed queries retain wide integer bounds. Player and type arguments
narrow to the original widths only at calls which use those casts in C++.
For invalid narrowed resource or type ids that would index past a native
array, the adapter refuses the operation before mutation.

## Checks and next step

`tests/fledge/modules/script_build_test.fdg` passed 3/3 fixed and 3/3 float
with the interpreter filter `script build`. The first run exposed a fixture
using a boolean structure flag. Using a structure object with its footprint
exercises the actual anchor search, construction and completion paths.
The checks cover the zero denominator, copied rules and costs, counters,
payment failure events, partial refunds, sale eligibility and stale handles.

No native run or full suite. ScriptStd remains open. Exercise the typed
calls in a compiled project command handler before switching its consumer.
The existing standard rules and trigger dispatch are unchanged.
