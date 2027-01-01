# Gather Lab strategy trials

Implementation 8cbe3e115c.

Base `7874739ec8`. `engine/fledge/game/gather_evolution.fdg` implements
`examples/native/universal_ai_gather/native/CommunityEvolution.h` with the
trial and population records of `libraries/include/nemilib/BehaviorEvolutionEcs.h`.
The shared `strategies.fdg` implementation continues to validate, score,
rank, mutate and advance populations as in `engine/fledge/Minds.cpp`.

The depot holds the population. A worker holds one assignment and a mask
of completed trials for that generation. The game supplies its existing
membership, work, depot and blackboard checks. Sampling marks the depot
for an Evolution turn and generation changes consume 4096 credits. A
rejected order leaves its receipt consumed and earns no fitness. Successful
trips need a verified deposit at the depot. An empty failed trip checks
the actual order queue and cargo before recording the penalty.

Source comparison covered the initial coefficients and seed, rotation,
every fourth delivery as a free trip, receipt ordering, generation limits,
and the three version-1 component layouts. Their unframed sizes for this
population are 161, 29 and 5 bytes. `tests/fledge/modules/gather_evolution_test.fdg`
covers the bytes, malformed records, allocation checks, cancellation,
score evidence, snapshot restoration and a complete generation.
The pinned compiler accepted the test and its imports with `fledge check`
after correcting two writes to a temporary cargo value in the test. No test
execution or binary comparison yet under the build hold. Next run the
module tests and compare both headless hosts via
`tests/tools/fledge_headless_gather.py` once the Gather hooks are installed.

Progress at this stage was 31.3% switched and 55.5% written.
