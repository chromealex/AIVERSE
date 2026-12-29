# Fledge port: characters on the ECS (nemilib/Behavior*.h), stage 1, and what is left of this part

Date: 2026-12-29. Work branch: `claude/project-thread-k3zqm5`, stages go into `claude/project-thread-85kgdi` by `FLEDGE=<compiler> tools/fledge/land.sh`.
Nothing is half done on another branch: all that was begun is in this stage.

## Done

New modules on `ecs_world.fdg`. Nothing calls them yet, so the old headers stay (docs/fledge/sim.md, "Ready, waits for its callers").

- `engine/fledge/mind_turns.fdg`: BehaviorBudgetEcs.h, BehaviorSimulationLodEcs.h, and the gate for one action at a time (`attempt`).
- `engine/fledge/mind_plans.fdg`: BehaviorEcs.h, BehaviorIdentity.h, BehaviorTraceEcs.h.
- `engine/fledge/mind_groups.fdg`: BehaviorBlackboardEcs.h, BehaviorGroupEcs.h, BehaviorOrganizationEcs.h.

The rules under them (`attention`, `plans`, `whereabouts`, `teams`, `offices`) were Fledge already.

## Checked

- 1,500 random worlds of 30 ticks, 1.45 million lines: the same answers and the same bytes of every save after every tick as the old headers. In them are
  damaged saves, budgets of versions 1 to 11, breakpoints of a debugger, a world that is turned back, and arguments that make no sense.
- `fledge check` and `fledge test` of the three modules pass.
- Weakly covered, as random operations seldom come there: giving an office by `install` (a few successes) and `may_order` (one success).
- Not run: the build of the whole and the common tests, macOS, Windows, phones, web. Speed was not measured.

## How to compare with the old code

`LAB=<empty folder> FLEDGE=<compiler> tests/fledge/lab_minds/compare.sh turns_plans_groups [FIRST_SEED] [SEEDS] [TICKS]`, after `tools/fledge/generate.py`.
The first run compiles the generated C for some minutes. A `.py` writes random operations as numbers, the `.cpp` carries them out with the old headers in a
real Simulation, the `.fdg` with the new modules; the texts must be equal. For a new stage add three files with one new name; `lab.h`, `lab_base.fdg` and
`gen_base.py` are for all of them. `DUMP=1` for the old program and a second argument for the new one show bytes instead of sums.

## What is left, in this order

1. Selves: BehaviorMemoryEcs, PersonalityEcs, LivingWorldEcs.
2. Lessons and customs: AdaptiveEcs, LearningEcs, CaptureEcs, ModelBinding, GameDirector, CultureEcs, EvolutionEcs.
3. Guesses: PredictionEcs, CounterfactualEcs, CreativityEcs.
4. Words: DialogueEcs, EmergentStoryEcs, IntelligenceEcs, OwnerEvents, StoryOwners, NarrativeDialogue.
5. Places and deals: EnvironmentEcs, InteractionEcs, Perception, SocialEcs, DecisionEcs.
6. Files and tools: BehaviorData, AuthoredEcs, Diagnostics; LlmBridge, LlmBridgeEcs, LlmHost, LlmHostPump, LlmSpoolTransport.
7. Adapters to a game: GameAlliance, GameInteractions, GameOrders (on `engine/fledge/game`).
8. Then `mechanics/Spectra*.h`, `mechanics/EcsVfxPresentation.h`, `mechanics/project/*`, and `app/`, `net/`, `devices/`, `runtime/` of `libraries/include/nemilib`.
   Not begun and not read yet.

BehaviorSmartObjects.h is not in this part, its rules are in `smart_places.fdg`. The headers of three or four lines go with the C++ that includes them.

## Good to know

- The rules are done for nearly all of these: `memories`, `temper`, `habits`, `tension`, `strategies`, `culture`, `rumours`, `small_talk`, `tales`, `forecast`,
  `attention`, `whereabouts`, `plans` (.fdg). `engine/fledge/Minds.cpp` and `Plans.cpp` show how each is called and which lists grow or shrink
  around the call; what is left is components, order in a tick, who may, and saves.
- Pattern: a component is a struct that is never changed in place. Copy the lists, run the rule on the copy, and only if it agrees call
  `ecs_world.changes(pool, row)` and put the new one in. The tick and the questions to the game ("may it") are parameters.
- Two fields must not hold the same struct (`Planner.schedule` and `own`): a struct is a reference, so a change in one shows in the other.
- Nodes of a tree lie in `nodes` and once more in `conditions` as 64-bit words: use `mind_plans.add_node`.
- A slice `a[i..j]` is a copy. `&` binds weaker than `-`. A name of a local or parameter must not equal an imported file. Names of tests, exports and exported
  structs are unique over all of `engine/fledge` (here with `Mind` in front). A text with values in it needs `$"..."`.
- Names and versions of saves must stay: see `registerPersistent...` in each header.
- Rules of the owner: keep all abilities, GPU twins too; use packages and std of Fledge before own code; Fledge calls Fledge, no new C++ sides that will not
  stay; a handoff for each stage in the same push; speed is tuned at the end, before 6.0.0.
