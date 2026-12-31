# Racing input phase on the default oval

Base `1acf50761a`, registration `27ded71857`, implementation `f1e7c5d35b`.
Last shared progress was 31.4% switched and 58.5% written.

## Scope

The two phases of RaceSession.h take ordered vehicle samples, choose
pedals and then update course progress. On the oval the first phase
cost more than three times the second. Its C++ loop builds an ordered
list excluding the current driver. The Fledge session also used to
repack every other car separately for each bot.

`game/race_session.fdg` and `game/race_bot.fdg` now pack opponent rows
once per sequential batch. As the omitted driver advances, only the rows
between the previous and current omissions change. This keeps human
and finished opponents visible and preserves sorted order. The session
uses independent pedal records and still commits all bot state together
only on success. No cache crosses the call boundary.

In `engine/fledge/race_driver.fdg`, the nearest-segment walk rejects
a projection when the squared gap on either ground axis cannot improve
the existing squared distance. It uses the actual rounded endpoint
a + delta, retains the first winner on a tie, and leaves the original
projection and root comparison intact for candidates. The bound only
runs inside the measured coordinate limits. Two squared spans of
200000 fit in signed Q16. The original loop handles larger inputs.

## JIT measurements

`tests/fledge/modules/race_ticks_test.fdg` uses the 86-point oval, grid
and settings from tools/templates/racegen.py, three bots and one human.
A synthetic trajectory with per-car offsets exercises 258 active ticks.
Position generation and digest work are outside the timed regions.
The measurements exclude physics, history, rendering and process startup.

Fledge 7e23e18aa9 ran the same trace against the base sources and the
optimized sources in temporary staging. For timing, the staged test
repeated the trace seven times after its first warm-up run. The committed
test repeats twice. Medians in milliseconds for 258 ticks follow. The
combined column is the median of paired sums.

| Mode | Revision | Input | Course | Combined |
|---|---|---:|---:|---:|
| Fixed | Base | 1.709 | 0.493 | 2.202 |
| Fixed | Optimized | 1.550 | 0.531 | 2.086 |
| Float | Base | 1.727 | 0.497 | 2.225 |
| Float | Optimized | 1.379 | 0.473 | 1.853 |

The unchanged course phase varied, including a slower fixed sample.
Opponent packing alone was inconclusive. The measured improvement is
for the combined changes and workload. Full race timing remains open.

The combined controls, standings and session archive digests stayed
15382198720919105666 fixed and 15460208211433898141 float. Both modes
passed 19/19 tests across race_ticks, race_packing, race_session,
race_restore, race_bot and race_bot_fast. Each included 600 comparisons
with the prior projection algorithm across signed coordinate boundaries,
rounding, ties, hint wrap and search windows. The previous native steering
digests still matched. No common libraries were generated or compiled.
The integrator should rerun the native race_driver.cpp checks and the
full racing timing after rebuilding the simulation library.
