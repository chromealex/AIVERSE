# Gather community story

Implementation f83fc095c2.

Base `7874739ec8`. Last project measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.5% written.

Compared the source of `examples/native/universal_ai_gather/native/CommunityStory.h`
and GatherModule.cpp with the shared story, dialogue, journal and scene
owners. `engine/fledge/game/gather_story.fdg` collects the original event
ordinals, samples the base before scheduling, then spends the story and
dialogue channels on separate entities. `game/gather_journal.fdg` supplies
the shared owners with the one-quest, one-scene definitions and stores
their maps and journal in the native v1 component layout.

`tests/fledge/modules/gather_story_test.fdg` exercises the repeated
subject, three subsequent deliveries, review, delayed response to stale
knowledge, disclosure denial, resumed state and rejected event order.
Pinned `fledge check` first rejected `contains` on entities. Using
`any` fixed both sites and the test source passed the second check.

Runtime checks were deferred during the build pause. Run
`python3 tools/fledge/module_tests.py gather_story`, then compare a
native gather save and tick checksums after the community owner connects
the observer and scheduler hooks. External advice with nonzero LLM
intervals remains outside this stage. No dispatcher or target changes.
