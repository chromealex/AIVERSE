# Shared match vehicle ownership

Implementation 6ce2d5fea1.

Base `dd3c5c28ac`. Latest progress before landing was 31.3% switched and 56.0% written.

Compared `tests/shared_match_test.cpp` typedCar and gridCars with `engine/actor/ActorVehicles.cpp` and `engine/actor/ActorModule.cpp`. The two Fledge scenarios use a compact two-player grid, seed 7, 20 Hz and zero delay. The actor enters the first vehicle from the same vehicles-sports definition, drives 30 ticks, saves while seated, loads into a fresh match and compares checksums after every one of 30 further inputs. The grid race updates bots and injects actor input for 200 ticks. Both grid racers must be started, the actor must own no race and a fresh load must retain both drives and the match checksum. Enabling both vehicle systems must fail.

These scenarios passed before the fixes. Two additional tests each failed with one stale entry instead of zero. Like ActorHost::tickVehicles, `game/actor_vehicles.fdg` now clears the presentation cache when the restore serial changes, including after rollback to an empty pool. Like ActorModule.cpp, `game/actor_save.fdg` clears the drive pool on restore whenever the actor owns a vehicleTypes block, even with no definitions. The grid keeps ownership in the absence of that block.

Linked `tests/fledge/modules/shared_cars_test.fdg` passed 4/4 with the pinned interpreter and filter `shared cars` in default mode and 4/4 with `--feature float`. CPATH points to the repository root for the shared vehicle definition. No native build ran. This fixture substitutes a small circuit for the installed road_race map. Next compare the full mixed template and cross-load with the native runner.
