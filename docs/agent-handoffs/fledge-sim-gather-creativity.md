# Gather Lab alternative routes

Implementation 2041a0ba2b.

Base `0cdb38316d`. `engine/fledge/game/gather_creativity.fdg` carries
the gameplay and persistence of `CommunityCreativity.h` from the native
Gather Lab example. `BehaviorCreativityEcs.h` supplies the component
layout and grant checks. The host already validates definition 4, its two
actions and the authored node pair. The existing `plans.fdg` functions own
the search, plan order, history admission and validation. The adapter uses
the same plan limits, weights, receipt order and saturated visit counts as
`engine/fledge/Plans.cpp`.

Install with the lab and its worker and work-right callbacks. Evaluate after
shared grants. The ordinary planner still needs its Planning grant to issue
an intent. Before dispatch pass a preference of zero during a scored trial.
A changed intent goes through the normal Gather order gate. Only a verified
receipt opens a trip. A later matching deposit records the completed action.
On cancellation the history stays unchanged.

`tests/fledge/modules/gather_creativity_test.fdg` checks the native record
sizes (95 bytes for an empty choice and 33 for a trip), malformed input,
a missing grant, stale preferences, actual order identity, current deposits,
archive restoration and the change in novelty after delivery. The pinned
`fledge check` accepted the module and its test. The build hold precluded
execution and comparison against a compiled C++ host. Next run the test
and compare the complete Gather scenarios with both headless hosts using
`tests/tools/fledge_headless_gather.py`.

Progress at this stage was 31.3% switched and 55.5% written.
