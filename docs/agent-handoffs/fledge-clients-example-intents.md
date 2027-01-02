# Native sample proposals and director delivery

Implementation cb3a2b7841.

Base `a8853f5d55`. Before landing, 31.3% switched and 57.0% written.

Reviewed the remaining C++ files under the income, mechanics520, transmute, universal_ai, universal_ai_director and world_processes examples. Native builds still call the original factories.

- `game/example_intents.fdg` uses the existing planning evaluator with the two projects' actual trees. Workshop checks the seat, tick, script kind, command index, module, label and uniqueness before offering facts. Stable labels select a copy of an offered command. Transmute maps the mass condition to bit zero and writes the Mass/Transfer fields in `EcsTransmuteHost.h` order, preserving Real and sequence bits. This covers the proposal API only. No execution rights are granted by the proposal.
- `game/director_delivery.fdg` implements the compatibility wrapper in `DirectorDelivery.h` through the stamp, freshness and authorization checks of `BehaviorDecisionEcs.h` and `BehaviorGameDirector.h`. The director example delegates to this gate, keeps ownership checks and handles emitted events itself. Its existing progress codec matches the header field order and rejects excess challenges and alliances.
- The [income comparison](fledge-world-resource-goal.md) covers both Q16 settings and stock grants. The current registry uses `resource_goal` and `native_system`. Workshop registration already delegates to `workshop_module`. World Processes uses `process_module` and the planet [project installer](fledge-apps-project-native.md) handles Surface, PHYSIS and the zero gravity baseline. The optional planet forest physics authority remains native. Keep `PlanetDemoModule.h` outside Ready.

## Verification

The interpreter passed 3/3 fixed and 3/3 float in `tests/fledge/modules/example_intents_test.fdg` with filter `example intents`. Compared against the offer priority and refusal cases in `tests/libraries/mechanics520_actions_tests.cpp`, the proposal in `tests/ecs_transmute_gamecore_test.cpp` and director admission in `tests/ecs_ai_director_encounters_test.cpp`. Tested all 19 workshop actions, both input orders, copy isolation, a missing offer, transmute wire fields, stale grants, authorization denial, consumed stamps and rest delivery. The existing director tests for wounded rest and a free spawn cell also passed individually in fixed. Both new modules passed the checker through their direct or importing entry points.

No native builds or full-suite runs. Next compare the native examples alongside these fixtures and address the optional physics authority separately.
