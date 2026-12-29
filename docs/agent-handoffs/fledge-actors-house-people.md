# fledge-actors — stage 21: people in houses, linked rooms, houses that break

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `house_walker.fdg`, `house_rider.fdg`: the steps of BuildingAgentNavigation.h. They ask for all they need, so `advanceBuildingAgent` and
  `advanceAuthoredBuildingAgent` are templates now: a test can answer in place of the game.
- `house_links.fdg`: BuildingGraphChanges.h (which owner has heard what; one record for each scene instead of three maps) and
  BuildingGraphOwnerAdapters.h. `house_ground.fdg`: BuildingAuthoredNavSource.h. `house_damage.fdg`: BuildingDestructionAdapter.h.
  `lift_frame.fdg`: BuildingLiftPlatformModel.h, RuntimeBuildingModel.h. C++ side: engine/buildings/BuildingRules.h and fledge/BuildingRules.cpp.

Checked on Linux, gcc, with the libraries from before: `tests/fledge/house_people.cpp` gives the digests of the C++ before in both kinds of numbers;
`building_runtime_tests`, `building_dual_leaf_restore_tests`, `building_authored_world_test` and the example `runtime-building` pass.

NOT RUN: a full configuration and build and the tests of the merged tree (main port thread), WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: owners of doors and lifts in `engine/buildings`. BuildingWorldRuntime.h waits for the World of entities.
