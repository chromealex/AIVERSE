# Race bot temporary buffers

Base `3e9d8475e2`, implementation `113b981c33`. The integrator's progress
measurement was 31.4% switched and 58.5% written.

## What changed

The workload in `tests/tools/fledge_race_bot.py` already reuses prepared
settings and track data. Each decision still created three temporary
arrays for a segment, a placement and the controls. The extra progress
query allocated another segment array. A generic value struct for the
result was rejected by the pinned compiler (FDG0022).

`engine/fledge/race_driver.fdg` now writes the selected segment into the
existing native int hint or the standalone long hint. The driver uses its
own segment slot after validation. The first five slots of the seven-value
output hold the point and normal until target coordinates replace them.
The kernel reads the last needed vehicle fields before it writes output.

`engine/fledge/game/race_bot.fdg` uses that property to receive the result
in its private vehicle row. No arrays are shared across decisions, drivers
or ticks. Existing public signatures and the separate C++ input and output
rows remain supported.

## Checks and integration

The pinned 7e23e18aa9 interpreter reported 15/15 in deterministic and
15/15 in float for race_bot_fast, race_bot, race_session and race_restore
in temporary staging. The new `tests/fledge/modules/race_bot_fast_test.fdg`
covers both hint widths, aliased versus separate output rows, retained
results, invalid inputs and the native probe's 1,024-step digests
76641b8ba40c6db3 and 0c926092d67310e6.

These are functional checks. The integration branch owns regeneration
and the Release rerun of `tests/tools/fledge_race_bot.py` against its
rebuilt native library. Compare the racing match checksum and timing
as well. The reduction in temporary arrays alone does not establish
a speedup versus C++.

Both test commands reported success before temporary staging cleanup
stalled. At handoff the outer staging process had not returned, so
its exit status was unavailable. No duplicate test was started.
