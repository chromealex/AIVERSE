# Waypoint planners in the match ECS

Implementation d058eb835b.

Started from 8a69937aeb. The planner stage of examples/native/universal_ai/native/WaypointModule.cpp is in engine/fledge/game/waypoint_module.fdg. WaypointPolicy.h and WaypointModule.h supply the retry, arrival and binary layout reference. The current installer rejects optional channels it cannot run.

The player, entity generation, ownership, unit, needs, movement and order checks follow BehaviorGameOrders.h. Actors reference the same g.world as match units. rule_minds reads authored definitions and profiles. mind_turns and mind_plans own budgeting, GOAP, HTN, tree evaluation and dispatch stamps. A route checks the actual movement queue after game_core.apply_command. Only an accepted command records an episode and affect via memories and temper. Only an observed idle arrival advances the milestone. Nine schemas register through persistent_ecs.part.

## Comparison

The temporary C++20 probe linked the original WaypointModule.cpp and GameCore. Both numeric builds used the shipped rules and map, seed 29, 20 Hz and no command delay. For this stage the config omits learnedModel, livingWorld, onlineLearning, decisionAnalysis and the fourth binding. The map still contains all five entities.

tests/fledge/modules/waypoint_module_test.fdg exercises WaypointPolicy.h and the three actors on the actual map. Its test host registers the same native module identity and places the waypoint systems after the core. The first accepted order at tick zero produced no arrival. All three units reached their second milestone by tick 137. The test restores a save at tick 60 and checks the subsequent match against C++.

| Tick | Fixed checksum | Floating-point checksum |
| --- | ---: | ---: |
| 1 | 9384316912560638244 | 8588449835005412644 |
| 60 | 13607534968280073445 | 4307074810314220626 |
| 200 | 6003517400731469745 | 4185035712423983619 |
| 600 | 5099424129453482717 | 6054355680160764607 |

The original tests/libraries/behavior_waypoint_policy_tests.cpp passed. Direct Fledge tests with the pinned compiler passed 218/218 in each numeric mode. Next connect pinned policy inference, online outcomes, collective plans and decision analysis before claiming the full sample. Progress before integration was 31.3% migrated and 55.5% written.
