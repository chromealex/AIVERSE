# Frozen hosted battle outcomes

Base `f90c9f23ca`, code `e253483a12`. Last shared progress was 31.3%
switched and 58.4% written.

Both `engine/game/GameCore.cpp` and `engine/fledge/game/game_core.fdg` now
count live owned units and structures by byte-sized owner slot in one pass.
At the first nonzero current result they send rows in roster order to
`engine/fledge/game/outcome.fdg`. The output is the native O/version-1
layout with a signed result byte, little-endian tick, roster size, per-seat
slot/team/alive, two saturated counts and all eight signed Q16 score bytes.
Subsequent ticks leave the frozen result and report alone. The serializer
validates the buffer size before touching it.

The integration owner adds this game-library export and regenerates the
common header and library.

```fdg
use game/outcome as match_report
@export(nemi_game_fdg_outcome_write) fn outcome_write(result:int,tick:long,rows:[match_report.OutcomeRow],out:[u8]) -> bool = match_report.write(result,tick,rows,out)
```

## Verification

- `tests/fledge/modules/outcome_test.fdg` (filter `match outcome`) passed
  2/2 in both deterministic and float. The initial fixture's boolean
  structure field made the hall a unit. Using the actual structure object
  exercised the intended distinction. The tests cover a draw, a negative
  score, saturation, truncated output, waves, dead units, missing team score
  and a changed result after the freeze.
- `tests/fledge/modules/shared_result_test.fdg` (filter `shared result`)
  passed 3/3 in both modes. The first combined shell invocation passed float
  flags as one argument. Both float checks passed on separate invocations.
- Standalone Release export and C++ -O3 microbenchmark on macOS ARM64.
  Extracted both freezeOutcome bodies from the base and working tree and
  ran them against identical flat fixtures for the world iterator, roster,
  Q16 values and tick. Result, tick and report matched in 10,000 seed-7
  randomized cases and one 150,000-entity saturation case. Median
  nanoseconds per freeze across nine batches follow. These timings isolate
  counting and encoding and exclude real ECS storage and match setup.

| Players | Entities | C++ base | Shared encoder |
| ---: | ---: | ---: | ---: |
| 2 | 0 | 166.7 | 72.1 |
| 2 | 64 | 209.8 | 133.6 |
| 8 | 1024 | 6207.5 | 1081.8 |
| 32 | 4096 | 69309.9 | 5142.0 |

The native liveResult and standalone live_result agree on pending raids,
explicit winners, survival, dead seats, wave seats and draws. A trial ABI
packed the roster for every query, losing the early exit on a second team.
For one million calls with 2, 8 and 64 seats the old flat loop took 4.85,
5.92 and 6.07 ns versus 10.93, 13.40 and 18.85 ns through the ABI. Retain
the native query until the roster itself belongs to Fledge. No live export
is needed. No shared generated files changed. Run the integrated native
hosted battle and shared-match tests after regeneration.
