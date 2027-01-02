# CPU avoidance rows and projected velocity

Implementation 8b5b397de9 on b20237c3d3. Shared migration counters were
31.3% switched and 58.4% written. This optimizes an existing Fledge owner.

## Contract

The native reference is engine/game/Avoidance.cpp at 257968fad3. The mover
collects neighbours by distance and entity index, handles allied idle units
without consuming a slot and gives standing obstacles the full correction.
Selection, yield order, share, GPU packing and integration remain unchanged.
The CPU lane keeps its active line prefix, rewrites every constraint and
grows or shrinks that prefix only when the neighbour count changes.

In engine/fledge/crowd_rules.fdg the solver takes desired coordinates by
value and writes one lane-owned vector throughout the linear program.
The infeasible projected case restores both coordinates. Division still
precedes multiplication in the speed clamp. The public nearest_into still
accepts a wish aliased to the original output and preserves retained answers.

## Checks

- tests/fledge/modules/avoidance_rows_test.fdg poisons previously used
  constraints, checks output reuse and exercises the aliased wish and a
  projected conflict. With movement_sparse, movement_planar, movement_hot,
  avoidance_scratch and separation_scratch, 307 checks passed in fixed and
  307 in float on Fledge 7e23e18aa9.
- A temporary differential driver compiled the b20237c3d3 and current
  crowd_rules together. For each of real.Fix and real.Float it compared
  both velocity coordinates by bits across 4096 deterministic rows of
  0 through 23 obstacles. All matched. The compiler disallows generic
  value structs with a field of type T, so the active scratch uses an
  ordinary mutable object.
- ARM64 Release Skirmish with --seed 7 --workers 0 --max-seconds 120
  --quiet --profile. Each round warmed each executable once then rotated
  order for 21 measured runs. All matched the C++ result at 2400 ticks,
  82 commands (48 and 34), player and event totals, e3ecb1b0cd5666b8.
  Medians in milliseconds follow.

| Run | Movement | Systems | Sim | Wall |
| --- | ---: | ---: | ---: | ---: |
| 1 C++ | 93 | 204 | 249 | 267.56 |
| 1 previous Fledge | 113 | 231 | 266 | 273.56 |
| 1 new Fledge | 111 | 230 | 264 | 272.41 |
| 2 C++ | 92 | 205 | 250 | 268.20 |
| 2 previous Fledge | 113 | 231 | 266 | 274.16 |
| 2 new Fledge | 111 | 229 | 264 | 272.07 |

## Remaining work

A separate instrumented pre-change executable measured about 6 ms for
neighbour collection, 20 ms for steering and 46–47 ms inside 301 calls
to unit_path and move_to during movement. The gap to C++ remains. Measure
the native cost of those calls before attributing the difference to paths.
No orders or searches changed. Refresh generated C through the normal
integration gate for crowd_rules. No land or publish was run here.
