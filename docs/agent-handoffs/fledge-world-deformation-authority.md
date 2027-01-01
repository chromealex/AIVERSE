# Deformation motion registration and ordinary headless physics

Branch codex/nemi-planet-headless-physics, base 12c3713755, implementation 951a0d6c8b. Engine reading 31.3% switched and 58.4% written.

## Scope

The native headless runner never calls advanceNatureFallHostBarrier. Only tests/physis_terraweave_fall_bridge_test.cpp does. Adding a local rigid scene to every headless simulation would change host ownership. Instead, compare ordinary PHYSIS, heat and soft ground in the CLI and close the missing GameCore registration for explicitly authorized hosts.

- game/match_setup.begin_with_physics(w) is the explicit equivalent of SimConfig.singleAuthorityPhysics. Ordinary begin, map generation and the existing installer and policy functions keep it off. This capability comes from the caller alone.
- game/match_run.can_use_single_authority_physics follows Simulation.h. Only Offline or Authority without a session may use the capability. game/match_peer.why_not and game/actor_commander.attach reject a simulation with the flag before binding input or loading a peer snapshot.
- As in GameCore.cpp, prefer a sprite object over the model view. Use game/deformation_motion.carried for box3dMesh, collision (default true) and box3dDynamic. The existing game/saved_parts.carried_dents registers game.deformation.motion v3 and both migrations. Mark the component for the existing moment archive as it has no crossing pool. The scene and native handles remain host-owned.
- Registered the stage in docs/fledge/world.md and docs/features/fledge-world.json. No changes to the ordinary CLI, CMake, generated sources or C++.

## Native comparison

On macOS arm64 used the existing Release C++ archives of 257968fad3 for both numeric modes. A temporary C++ probe instantiated GameCore and Simulation with the two plates from tests/physics/deformation_mesh.cpp. Used seed 7, tick rate 20, default delay 2, all six WorldRole values and both capability settings. Checked the dynamic model and sprite as well as a model with collision, mesh or dynamic individually disabled. The current deterministic Release archives produced the same results. The linker warned about reducing common alignment to the platform limit.

tests/fledge/modules/deformation_authority_test.fdg matched the 60 setup checksums per mode and capturePersistentSchema bytes for a moving plate with vertical velocity -3.5, sleep, limit 9 and policy 3. Fixed checksums without and with motion were 165b2ff68739029a and f1be4c349b74d11e. Float checksums were a97a8b179174f72d and edf5ef2d58d9afb3. The test restores v1, v2, v3 and a shared moment, and checks rejection of mismatched saves. An early rollback test changed a pool without calling before_write. Corrected the test to follow the same deferred capture contract as a host.

For ordinary headless, used the existing C++ reference and Fledge Release executables on a temporary project based on match_setup._matter_fixture. The original fixture ends on the first competitive tick. Give both teams a living structure and use owner and pos as in tests/fledge/modules/matter_setup_test.fdg. Run seed 7 for two seconds with --workers 0, 1 and 4, --checksum-log and --save-at 1. Within each mode all six logs and all six saves matched byte for byte. The worker count configures the Fledge path batch. These comparisons do not claim parallel physics execution.

| Mode | Tick 20 | Tick 40 | Save bytes |
| --- | --- | --- | ---: |
| Fixed | 5e6a839aa55f65dc | 7677e48d6b982ec4 | 72156 |
| Float | 9fbd2e188b988018 | 14f7f60a0242c48b | 72164 |

The CLI binaries predate the change. The new source regression executes the same 40 complete steps and compares C++ checkpoints and cross-worker save bytes. With Fledge 7e23e18aa9 the new deformation and matter tests passed 3/3 in each mode. python3 tools/fledge/module_tests.py actor_commander deformation_authority matter_setup passed all three suites, including the refusal and successful ordinary attach in tests/fledge/modules/actor_commander_test.fdg.

The mesh renderer, geometry and publication in engine/view/game/DeformationMesh.cpp remain separate work. The next host integration needs an explicit owner for the scene and a readback barrier before saving. Keep the native mesh integration test until this is covered.
