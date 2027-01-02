# Collective waypoint routes

Implementation 019a0f5cc1.

Started at ca7c7ddd5c. Progress before integration was 31.3% migrated and 55.5% written.

engine/fledge/game/waypoint_module.fdg now handles the livingWorld option from examples/native/universal_ai/native/WaypointModule.cpp and CollectiveRoute.h. It validates the observer, destinations, shared budget and member seats. rule_worlds.detail reads the distance policy. mind_turns owns cadence. mind_groups owns the shared board, links and plan. temper.choose reads the actor's current traits and episodes. The command owner and the observation pass both resolve the actor's assigned lane. The second leg waits for all first arrivals.

The original C++20 probe used every shipped option except decisionAnalysis. The sample has five units, four actors and three group members. Seed 29, 20 Hz and zero delay. tests/fledge/modules/waypoint_module_test.fdg checks the reversed lanes, restores at tick 60, and confirms two accepted orders and two arrivals per group member at tick 600. All eight native checksums matched.

| Tick | Fixed | Float |
| --- | ---: | ---: |
| 1 | 7994839837789654299 | 15684298125087624719 |
| 60 | 17468850220489822128 | 29735685609615888 |
| 200 | 11129886851239935724 | 4692891563396038016 |
| 600 | 36006054794968882 | 10395887578969404598 |

The first compiler check rejected mutation of an immutable thinker value. Changing the local copy to a variable fixed it. Direct tests with the pinned compiler passed 223/223 in both numeric modes. Next integrate decision analysis and optional authorized training capture.
