# Small-grid standings and course rows

Base `6f44f4c845`, implementation `ddb92737b4`. Last shared progress from
`tools/fledge/progress.py` was 31.4% switched and 58.5% written.

## Runtime

`engine/mechanics/RaceCourse.h` packs matching race and route records
in ID order and calls raceOrder, mapping its sorted indices to independent
standings. `engine/fledge/race.fdg` previously applied three stable sorts.
For up to 16 racers it now stores the same rank, floating distance and
last-gate tick keys and inserts each row once. A tied row stays after its
predecessor, preserving the ID tie-break. Larger grids and noncomparable
distances keep the previous ordering path.

`engine/fledge/game/race_course.fdg` still checks both key sets and calls
the same sound_state validator. Validation is order-independent. The
solver and public row API still get ordered IDs, sorting only if necessary.
A ranking-only query no longer packs unused starting slots. Session
standings in `engine/fledge/game/race_session.fdg` remain an independent
copy. The input phase builds the final hold, player or bot pedals directly
instead of allocating a blank input and replacing it.

## Checks

Before the edits both new tests passed on the base in deterministic and
float. `tests/fledge/modules/race_packing_test.fdg` uses the former
three stable sorts as the oracle on 216 combinations including full ties,
start, finish and sizes 15, 16, 17 and 32. It also checks sparse map order,
a same-size mismatched key set, rejection without tick advance and report
ownership. The first implementation attempt using an array of repeated
references was rejected by the compiler (FDG0032). The final map builds
separate records.

After implementation Fledge 7e23e18aa9 ran race_packing, race_session,
race_restore, race_bot and race_bot_fast together, 17/17 in each mode.
This includes the prior archive and native steering digests. No native
program was built or executed here. The integrator should regenerate
the shared simulation code, run `tests/fledge/race_session.cpp` and
compare Release racing checksums and timings. Actual speedup is unmeasured.
