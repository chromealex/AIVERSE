# PHYSIS wind falls in a Fledge rigid scene

Branch codex/nemi-planet-headless-physics, base 5862d2526b, implementation a839b48207. Engine progress at the start was 31.3% switched and 58.3% written. PhysisTerraWeaveFallBridge.h already appears in Ready, so this fills a coverage gap without counting the header again.

## Ownership

The generic ledger, binding, ack, repair, terrain revision, ordered reconciliation and safe pose validation in engine/fledge/nature_falls.fdg already match the respective operations in engine/world/PhysisTerraWeaveFallBridge.h. Its previous tests supplied mock bodies. engine/fledge/nature_rigid.fdg now connects those operations to the same Fledge Box3D scene as other host physics.

- Give host an existing scene, a per-species body spec resolver and a standing-tree visibility callback. Call advance with the existing fall store, PHYSIS state, land and budget (64 in the C++ convenience overload) after authoritative updates and before stepping. Reconciliation can retry failed bodies even with an empty outbox.
- create_body reuses fallen_tree.falls, plant_soil and rigid_scene. It uses TerraWeaveFallenPhysics.h capsule shape, damping, tilt and category. When both components are zero, LandMoves.cpp::fallingBody selects Forest.cpp::evenFall using the plant identity. Only the derived body gets that direction.
- Call reconcile after rollback or repair. capture and restore cover only bodies made for this host and leave the scene clock to the caller. forget clears ownership without destroying unrelated bodies. The ECS, ledger and PHYSIS clock never receive floating-point motion.
- Delivery record in docs/fledge/world.md and manifest in docs/features/fledge-world.json. No changes to C++, generated sources, CMake selection or renderers.

## Verification

macOS arm64, compiler 7e23e18aa9, fledge fetch --locked with 14 packages in a separate staging directory on the designated build volume. Built just tests/physis_terraweave_fall_bridge_test.cpp and the current Scene.cpp with Clang C++20 and disabled physics FP contraction. Linked existing Release engine, Fledge, physics and Box3D archives. The unchanged native test passed. A temporary copy printed two original archive payloads without changing its assertions. The native run with the older Scene archive and the one with the current Scene.cpp produced identical pose bytes.

- The 84-byte frame comes from poseBytes after the first scene step for tree (14,551), tick 17, soil revision 47. The 94-byte record comes from host::io on NatureFallHostState immediately before the first checksum in nativeWindCausesRealTreeFall, tree (21,711), tick 5. Both native COW modes emitted the same ledger. The Fledge persistent resource wraps that payload in one presence byte checked separately.
- python3 tools/fledge/module_tests.py nature_rigid passed. Direct fledge test --filter "nature rigid" nature_rigid_test.fdg and the same command with --feature float both passed 3/3. tests/fledge/modules/nature_rigid_test.fdg compares both payloads byte for byte. It runs the climate, force, contact, stress and fracture systems at 20 Hz with a 40 m/s wind, restores the pre-tick components and repeats the fall. Other checks cover COW outbox restore, resurrection, one-time repair, changed event identity, shrub and grass, malformed second pose, stale handles, missing species, retry and external body ownership.
- Early checks caught a missing Box3D include, an incompatible old engine archive, a missing staged gpu.c, a reserved name and a storage-only argument type. The first body failed until the zero-direction rule was restored. Adding the original one-cell PHYSIS initialization reproduced the correct entity and event key. The native linker issued a common alignment warning and the compiler rounded existing literals in fallen_tree.fdg.

## Remaining checks

The native fixture still covers separate four-metre NEREID nutrients and full Simulation persistence. The new tests focus on the fall bridge. They do not replace the complete native target or exercise a GPU forest. Run native and Fledge gates on other hosts before retiring the C++ test consumer. Host float frame bytes are local replay data outside the lockstep checksum.
