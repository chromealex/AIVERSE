# Campaign senses and guard memory

Base cbcbb0f370. Registration b4dcc643f1. Implementation 4040227725.
Shared reading 31.4% switched, 59.4% written.

## Scope

Compared engine/mechanics/Senses.h with senses.fdg and game/senses.fdg.
The shared policy already handles detection, suspicion, alerts, hiding,
disguises and search. The match owner already sends raw input, invokes
geometry callbacks and reads the complete report and state. Its row view
now serves both step variants and the typed queries. game/dungeon.fdg uses
the common defaults for campaign encounters.

The typed API now checks configuration, definitions and complete state.
It checks each saved component using the native maximum last tick. Queries
cover eye position, awareness thresholds, pre-LOS samples, noise falloff,
trail age, disguise scale, search ordering and a copy of the current goal.
Explicit agent removal clears tracking, searches, messages, trails and
hiding witnesses. Leaving an observer out of a tick still freezes it.

## Evidence

- Ran the original stealthSenses section of tests/libraries/action_bots_tests.cpp
  in both numeric modes. Used lines 1–17 and 877–1197 and a small main
  calling stealthSenses with the repository root. Both passed including
  indexed queries, search deadlines, alerts, persistence and rejection.
- tests/fledge/compare/old_sums/senses_match.cpp compiled against the
  original Senses.h and existing library. Compared 286 sight and noise
  samples including distance bits, search goals, ordered events, 24
  successive kind-48 records and two more before and after explicit
  despawn. The native digests were 8191064044734957202 fixed and
  908707129972834162 float. The two paths share the underlying policy.
  This comparison covers typed packing, calls, state updates and output.
- Pinned 7e23e18aa9 interpreter reproduced those digests. The three
  senses_match tests and two library_senses tests passed in both modes.
  Checks include duplicate tick rejection without callback or state
  changes, the native losOrder and hearing examples, standalone validator
  limits and existing library settings hashes. game/dungeon.fdg checked.
- The first native fixture put pending alerts in the wrong order and
  failed validation. Assigned distinct increasing delivery ticks. The
  first Fledge test parse needed commas between match arms.

## Integration

Senses.h is Ready for the remaining native callers to migrate. Keep the
header for native settings, persistence, consumers and tests. No shared
exports or generated files changed. The complete headless build, unrelated
action bot cases and performance comparison were outside this check.
