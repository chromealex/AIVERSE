# Optional forest physics in planet-demo

Implementation d807eb7291 based on 4d0a988ed0. Whole-engine reading before this stage was 31.3% switched and 58.1% written.

## Scope

The C++ project links WorldProcessesPlanetPhysicsHost.h when NEMI_PLANET_FOREST_PHYSICS_HOST is enabled. Installation also requires singleAuthorityPhysics, explicitly set by the offline client. The ordinary C++ headless program does not set it. The Fledge project therefore keeps project_native.fdg as the default. A host must explicitly stage examples/native/world_processes/planet-demo/native/project_physics.fdg as project_native.fdg, request planetForestPhysics alongside planetForest and own the simulation. The ordinary headless and AUTO selections are unchanged.

Both installers call game/process_demo to retain the authored PHYSIS fields and clear only the common acceleration. game/process_module.install_with takes an optional installer and keeps the original unlinked rejection in install. game/process_forest_physics registers the ordered planet.physics system with the same resource access as installPlanetForestPhysicsAuthority. The optional project maps published descriptors and readback to rigid_scene, rigid_step and the existing Box3D package.

Compared with WorldProcessesPlanetPhysicsHost.h and PlanetTerrainCollision.h, the forest host needs whole coarse bodies only. It admits the complete list before stepping, validates the old handles and revision, checks seam heights with planet_tiles, prepares all changed meshes before creating bodies and retains unchanged tiles. One body-local scene per active planet receives standing plants, motion records and PHYSIS forces. All motion batches must pass bounds and completeness checks before a single resource commit. Caches clear on failure or restore and rebuild on rate, topology or tick discontinuities. Only the ECS data enters snapshots. The example has no harvest system. Other hosts with harvest state need to supply their own predicate to step. Partial residency and snow detail are outside the forest host.

## Checks

In a separate package on the designated build volume, stage the engine modules including game, the alternate installer above and tests/fledge/compare/by_script/rigid/planet_forest_test.fdg. Set CPATH to the repository root for the demo files. Use the prepared 14-package lock and rigid modules with compiler 7e23e18aa9. Run fledge fetch --locked and fledge test --filter "planet rigid" planet_forest_test.fdg, then repeat with --feature float.

All four tests passed in fixed and all four in float. A moving ball crossed the target plane with the ground absent and stopped at its radius on a generated mesh with the ground present. Earlier checks caught vector type inference and a value-struct mutation in the fixture. The tests now use explicit vector intermediates and write the altered rooted plant back to the authoritative list.

Compared by source with tests/world_processes_gamecore_native_test.cpp::checkScheduledPlanetForestPhysics. Its durable fall produced motion ticks 0, 1, 0 across rollback. The tests also check lockstep rejection, natural fall on the actual planet map, matching future bytes after a save restore and snapshot rollback, selective replacement of one of 24 ground tiles, stale revision refusal and recovery from an invalid handle. No fresh native comparison of float contact trajectories was run.

Pinned compiler daf7494932 with 13 locked packages passed fledge check for the original headless entry and default demo installer without rigid_scene present. Existing process_forest_test and process_consequence_publisher_test passed 6/6 in each numeric mode, including unlinked rejection. An earlier reused test folder lacked field_changes.fdg. Linking the current source fixed the fixture. The headless import closure has no rigid modules with either default installer.

No shared package changes, AUTO change, C++ removal or Ready claim. After integrating the new compiler and package lock, wire the optional fixture to the regular gate and compare live trajectories with the native offline host before enabling a shipping selection.
