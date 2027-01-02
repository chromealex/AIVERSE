# Worker orders in standalone Skirmish

Base `10ba777d43`. Implementation `940fa4d505`. Last integration reading was 31.3% switched and 58.4% written.

## Scope

Compared `engine/game/Units.cpp` in the C++ reference at `257968fad3` with `engine/fledge/game/units.fdg`. The 60 second profile had 83 deposits, no attacks and 46 commands. The changes target the worker orders and the dispatch loop.

- Gather, Return and Build dispatch before looking up combat or computing steering settings. The resource timer uses the already validated stock row. The next order copies its fields directly into the private order. The initial isolation from queued aliases, the publication checks after execution and the boundaries for collecting paths remain in place.
- Searches keep the best entity and distance as scalars. Dense order and strict distance comparisons preserve tie breaking. Foreign depots and depots under construction are still ineligible. A live target with no unit row now follows the invalid depot branch.
- The stationary obstacle pass uses scalar coordinates and the existing grid functions for flat maps and surfaces. Empty queues need no unit lookup. Stun and backswing checks use the current columns at execution time. In advanced mode `effects.is_stunned` already reads buffs. No change to movement, path search or grid code.

## Evidence

Pinned Fledge `7e23e18aa9` ran the selected cases from `orders_workers`, `orders_hot`, `orders_workspace`, `headless_derived`, `snapshot_orders` and `path_reuse` via a staged test entry. Fixed and float each passed 17/17. The new test covers both stun modes, statuses, backswing expiry, independent queued copies, harvest, foreign depot rejection, return and a single-trip order with an invalid resource.

Built standalone via `tools/fledge/build_battle.py --app headless --release`. For Skirmish `--seed 7 --max-seconds 60 --workers 0 --profile --quiet`, all ARM64 binaries produced byte-identical checksum logs with 60 periodic samples and the final row at tick 1200, `640ddf7bef24bc00`. Repeated the comparison with four workers, again identical. Timing excludes checksum log runs.

| Release ARM64, 24 alternating runs each | Median orders ms | Mean of reported ms | Range ms |
| --- | ---: | ---: | ---: |
| Original standalone | 35 | 35.33 | 35–37 |
| Worker changes before stun lookup cleanup | 35 | 34.96 | 34–35 |
| Final standalone | 35 | 35.00 | 34–36 |
| Original C++ | 32 | 31.96 | 31–33 |

An initial 21-run comparison before the stun cleanup gave medians 36, 35 and 32 ms for original standalone, worker changes and C++. The final mean difference is smaller than the one millisecond reporting precision of a single run. Median performance remains unchanged in the final series. Orders still cost about three milliseconds more than C++. Next measure time inside synchronous path requests separately before changing the dispatch loop further.
