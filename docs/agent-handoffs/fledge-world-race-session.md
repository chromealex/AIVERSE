# Race session validation and driver ordering

Base `ab51321c5f`, registration `18c34d09f7` on the integration branch,
implementation `c239e9c4dd`. Last reported shared progress from
`tools/fledge/progress.py` was 31.4% switched and 58.4% written.

## Runtime changes

`engine/fledge/game/race_session.fdg` checks the session metadata before
the post-vehicle phase. A finished race still checks the entire race
state before recording its last tick. For all other phases
`engine/fledge/game/race_course.fdg` packs and validates one private
set of rows for the step. The input phase retains independent state
validation. An active tick now packs two sets of rows instead of three.

The countdown transition clears slow and wrong-way counters in the
validated scratch rows. This preserves the failure semantics of
`engine/mechanics/RaceSession.h::stepRaceSession` without cloning the
whole race at the start. Only a successful step writes back. The
ordinary running path also borrows the unchanged configuration.

The grid and actor vehicle hosts supply ascending racer IDs. The input
phase checks membership, position, velocity and ordering in one pass.
Unsorted inputs use a private sorted copy and reject duplicate IDs.
Bot decisions still commit together only after the final success.

## Checks

Before implementation the three new tests passed on the base in both
modes. The session archive digests across 12 ticks, from countdown to
finished, were 4626471060587600557 fixed and 6739152856527983929 float.
The tests now assert those values. Other cases include nonadjacent
duplicates, a late bot refusal after an earlier decision, a rejected
start, a future finish tick and mismatched racer sets.

After implementation the pinned 7e23e18aa9 interpreter ran
`tests/fledge/modules/{race_session,race_restore,race_bot}_test.fdg`
together in temporary staging. All 12 tests passed per mode with
identical digests. No shared libraries were generated or compiled.

The integrator will measure racing with the same seed, tick count and
worker count as the previous Release comparison and confirm the full
match checksum. The reduction in wrapping work is verified structurally.
A speedup over native C++ has not been measured here.
