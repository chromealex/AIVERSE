# Universal AI director installer · 2026-12-30

Implementation 571efef7a6.

Base `b6b38502de`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.5% written.

Compared `examples/native/universal_ai_director/native/DirectorModule.cpp`
and its Progress schema with `engine/fledge/game/director_module.fdg`.
The installer creates the director after checking four placed anchors,
the computer seats, alliances, encounter pacing and the spawn definition.
It installs observe, budget, director, negotiation, dispatch and content
in native order. Existing rule_minds, mind_turns, tension and ai_choices
supply config, grants, stamps and decisions. GameCore and encounters
own commands, diplomacy, rest and spawning. The lab consumes its own
events at most once per tick with the native 4096-event bound.

The module keeps its state in the match's persistent ECS registry. The
budget uses the common v12 schema and its older readers. The five learned
and social pools that this lab never populates write zero rows and reject
nonempty input. Loading content from other projects with actors in those
pools would require their own schemas. The native factory remains in use
for native project builds.

Direct filtered `tests/fledge/modules/director_module_test.fdg` passed
4/4 in fixed point and 4/4 in float, including rollback, save and resume,
a wounded participant, and invalid settings. The fixed-point reference
was the native headless executable with the director factory, seed 1,
20 ticks per second. Its log for 30 seconds matched the Fledge runner
and ended at `3999bea5887467eb`. The saves at tick 100 matched byte
for byte. The direct test checks `d85fd5588812f6dd` at tick 20 and
`84bffc324920e34d` at tick 100 after restore.

Additional native runs on temporary copies at tick 20 gave
`5a5623bbb7092069` with allyUtility 0 and `8ea3c52c14601ccf` with
spawnCell [10,10] occupied by the participant. Both match Fledge.
Both rejected equal cue thresholds, an unarmed observer as challenger
and a human ally, with matching reasons. No native float comparison or
full suite run in this stage. Next check other native installers for
shared component registrations before combining them in a project.
