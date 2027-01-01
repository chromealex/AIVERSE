# Optional Gather review advice

Implementation 31e4770818.

Base `6b8cb3965b`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.5% written.

Compared the request, cancellation and reply branches of the native
`CommunityStory.h` and `GatherModule.cpp` with
`libraries/include/nemilib/BehaviorLlmBridgeEcs.h`.
`engine/fledge/game/gather_story.fdg` uses the common `game/ai_llm_bridge`
and registers the v1 single boolean `demo.ai.community.llm-dialogue`
only for configured reviews. Waiting retains the speaker revision.
Every proposed choice must still have the same audience, facts, options,
catalog, scope and revision. The reply adds a preference before
`small_talk.choose` and the ordinary action gate. Expiry or a changed
snapshot falls back to local dialogue.

The pinned compiler accepted `tests/fledge/modules/gather_story_test.fdg`
with `fledge check`. Added cases exercise the restricted vocabulary,
rejected undisclosed choice, direct local reply, restore while waiting,
expiry and revoked disclosure. The fixed interpreter passed the focused waiting and expiry case.
The full suite is pending. Run `python3 tools/fledge/module_tests.py gather_story` and the
native comparison for the dialogue and combined configurations next.

The example assigns 0x7ffe to replies. `engine/sim/Simulation.cpp`
and `game/match_run.fdg` dispatch live edits first at the same ID.
The direct decoder test covers the bridge and scorer only. No live
command routing was changed and no network or external model was used.
