# Waypoint decision analysis

Implementation b14d290413.

Started at edcac58cc6. Progress before integration was 31.3% migrated and 55.5% written.

## Scope

engine/fledge/game/waypoint_analysis.fdg and engine/fledge/game/waypoint_module.fdg implement the decisionAnalysis branch of examples/native/universal_ai/native/WaypointModule.cpp and RouteAnalysis.h. The match installs ai.prediction and ai.counterfactual, reserves credits on the shared mind_turns schedule, and passes the current verified lane and progress to forecast. Only an accepted action creates a pending decision. Its result comes from a later observation, independent of the cadence of new decisions. A learned actor may request a final summary after its last movement. Optional authorizeCapture is not used by the shipped project and remains unsupported.

## Comparison

The original WaypointModule.cpp linked with GameCore ran the unchanged examples/native/universal_ai rules and maps/waypoints.json, seed 29, 20 Hz and zero delay. tests/fledge/modules/waypoint_module_test.fdg ran the same project through the match setup test host, including save and restore at tick 60. All eight checksums matched the two C++ builds.

| Tick | Fixed | Float |
| --- | ---: | ---: |
| 1 | 14713250011504576532 | 9394118930211131060 |
| 60 | 11323389388182409799 | 2514181490596059399 |
| 200 | 4530883296450904756 | 8812851116979390004 |
| 600 | 5785071771644612442 | 7120749917867010034 |

Direct waypoint_module tests passed 224/224 in each numeric mode with the pinned compiler. The test also checks pending forecasts at tick 1 and two verified positive outcomes by tick 600. tests/fledge/modules/waypoint_analysis_test.fdg separately compares five persistent ECS hashes against the native component lifecycle in both numeric modes.

## Next

For an optional capture regression, retain every shipped setting and add authorizeCapture=true and planning.capture with capacity 5 and labels [1,2]. The same original C++ probe at tick 600 produced 17420458230435342100 fixed and 8823579123364234972 float. BehaviorCaptureEcs.h requires a pinned resource and records only confirmed planner actions, ordered by tick and binding index. No training occurs in the simulation. These optional capture values have not been compared with Fledge.
