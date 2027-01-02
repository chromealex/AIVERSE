# Gather Lab through the headless project registry

Implementation 92ef80a0c1.

Base `d3f3285284`. Progress before this change was 31.3% switched and 56.2% written.

## Native comparison

`examples/native/universal_ai_gather/native/GatherModule.cpp` passes a callback
to `installAiAuthoredRuntime` even when the community is off.
`BehaviorAuthoredEcs.h` schedules it as `ai.before-plan`. Keep that position
between the shared budget and planner in both modes. The installed callback
does nothing in the bare project.

`BehaviorGameInteractions.h::reconcileAiGameGatherSlots` checks the current
owner's visibility and gathering rights. Keep seat 2 for ranking and dispatch,
but reconcile a live order against its worker's current seat. A transfer to
another eligible computer can preserve the lease. A human seat loses it.
Match the native organization budget diagnostic for a cap below 256.

## Ready headers

The following files under `examples/native/universal_ai_gather/native` now
have Fledge owners listed in `docs/fledge/world.md`. The reference checks
below use modules in `tests/fledge/modules`.

| Header | Compared behavior and regression coverage |
| --- | --- |
| GatherModule.h | GatherBook and GatherProgress archive fields, slot capacity, expiry and release in gather_module_test. The new gather_headless_test restores occupied slots into a fresh match. |
| Community.h | Worker authorization, depot membership, election, sample order and budget gates in gather_lab_test, gather_offices_test and gather_headless_test. |
| CommunityCreativity.h | Budgeted planner alternatives, trip receipts and archive validation in gather_creativity_test. |
| CommunityEvolution.h | Trial progression and one depot evolution after scored trips in gather_evolution_test. |
| CommunityLlmStrategy.h | Disclosure, cached choice lifetime and cancellation in gather_llm_strategy_test. |
| CommunityReports.h | Evidence roots, one-hop relays, assessment, cursor persistence and rejection in gather_reports_test. |
| CommunityStory.h | Repeated events, deposit ordinals, scene restore and dialogue disclosure in gather_story_test. |

## Checks this stage

The new test uses the real rules and gather map via `match_setup.begin_with`
and `project_modules.attach_with`, seed 29, rate 20, delay 0. For the bare
variant it drops the community section and changes the creative worker to
definition 1. Before the fix all three tests failed on stage order, transfer
and the budget diagnostic. Afterwards the pinned interpreter passed 3/3
fixed and 3/3 float. Checksums match immediately after loading tick 2 and
after continuing both matches to tick 3.

Additional fixed interpreter filters passed for story (3), reports (4),
creativity (2), evolution (1) and strategy (3). Other tests listed in the
table are existing coverage and were not rerun here.

Keep `GatherModule.cpp` outside Ready. Its view snapshot and component
inspection still depend on native presentation and inspector code.
Server integration is separate. No native build or long match ran here.
Next compare the contention, community and advice cases with native
headless through `tests/tools/fledge_headless_gather.py`.
