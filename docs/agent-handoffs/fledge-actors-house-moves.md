# fledge-actors — stage 22: doors, gates and lifts that move

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `house_doors.fdg`: BuildingApertureOwner.h, BuildingDualLeafOwner.h, BuildingLiftDoorOwner.h, BuildingLiftColliderOwner.h, BuildingDynamicNavSource.h,
  the reach of all openings in BuildingEcsReconcile.h, who stands on a cabin in BuildingLiftEcsBridge.h. One function (`swap`) now puts the boxes of all
  of them elsewhere and back.
- `house_orders.fdg`: ticks of BuildingApertureFixedTick.h, BuildingDualLeafGameSession.h, BuildingCirculationScene.h, BuildingActorLifecycleTick.h, the
  check of frames in BuildingLiftReplication.h.
- C++ side: engine/buildings/BuildingDoorRules.h, fledge/BuildingDoorRules.cpp; fledge/Asked.h holds what is thrown while Fledge asks.
- Different: when a door of a lift cannot be put into the world at the start, the mesh of ways is not marked any more, as nothing has changed.
- `tests/fledge/house_fixture.h`: the houses of `house_panes.cpp`, now also for `house_moves.cpp`. Their lifts had no upper floor and were never tried;
  now they have one, so one digest of `house_panes` is new (taken from the C++ before, equal in Fledge).

Checked on Linux, gcc, with the libraries from before: `tests/fledge/house_moves.cpp` gives the digests of the C++ before in both kinds of numbers, and the
houses of `house_panes.cpp` too;
`building_dual_leaf_restore_tests`, `building_runtime_tests`, `building_modules_test`, `building_authored_world_test`, `building_lift_authored_ecs` pass.

NOT RUN: a full configuration and build and the tests of the merged tree (main port thread), WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: what is left in `engine/buildings`: BuildingWorldRuntime.h and BuildingEcsRuntime.h with the World of entities, pictures of doors and lifts.
