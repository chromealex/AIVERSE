# Shared match scenarios on the full grid projects

Implementation 2a9eee6d39.

Compared with `tests/shared_match_test.cpp` at `17145158fe`. Last migration reading 31.3% moved and 57.6% written. This stage leaves the C++ test and CMake in place.

## Scope

`shared_triggerlab_test.fdg` reads the real triggerlab rules and valley map, adds the original two spawns, collider and actor rules, and uses the existing mixed setup. Both computer players run for 1200 ticks. The save scenario runs both command orders for 120 ticks, checks reserialized bytes, advances two copies for 120 more, replaces a live simulation, refuses a truncated save without changing its checksum, rolls back a different instance and finally replays the executed commands alone. It repeats with eager and shared snapshots. Other cases exercise independent host activation and checksum changes, system order, host events, the death trigger and both victory paths.

The typed car test uses the first sports vehicle with its original triggerlab placement, enters the car and drives 30 steps on each side of a save. The grid car test reads the installed road_race project, composes its rules, installs the same character spawns as C++, drives all computer seats for 200 ticks, restores the race, and rejects a conflicting vehicle owner.

`actor_wire_grid_test.fdg` now checks a shifted eye, the one-object cap and the spectator refusal. `actor_prediction_test.fdg` continues the original 100 compared steps with 900 additional porters on the same connection. It measures the actual received records, reserializes each grid value and checks the whole payload byte for byte. It rejects bad flags, an invalid entity index and an out-of-range position on that dense snapshot.

## Reference

Two temporary probes on the build volume linked the original native shared test with its normal target flags. The first ran bothRun, computerPlayerPlaysTheGrid, checksumCoversBoth, both saveRollbackReplay modes, eventsStayApart, result and eachAlone. The other ran typedCar, gridCars and screenObjects.

| Fixed case | Native and Fledge checksum | Additional check |
| --- | ---: | --- |
| Computer players after 1200 ticks | 16238235360681977181 | Seat two grew from 7 to 16 units |
| Ordered commands at 120 | 8864110242306861147 | Both snapshot modes |
| Ordered commands at 240 | 5571238135091869420 | Including replay |
| Typed car after entering and 30 steps | 4362651328609216634 | 201313 bytes |
| Road race after 200 steps | 6136651973690677807 | 4 vehicles, 60941 bytes |

## Matrix

Set `CPATH` to the checkout root and `NEMI_TEMPLATES_DIR` to the installed templates root containing road_race. Stage `tests/fledge/modules/shared_arena_fixture.fdg` with these test modules. The entries under `tests/fledge/modules` are filenames before the `_test.fdg` suffix and their individual filters.

| Module | Filter | Coverage |
| --- | --- | --- |
| shared_triggerlab | shared triggerlab | Full documents, computer players, exact saves, ordering, both hosts and both car modes |
| shared_actor | shared actor | Command dispatch and checksum isolation |
| shared_snapshot | shared snapshot | Owner ordering and failed restore |
| shared_cars | shared cars | Vehicle ownership, telemetry and cleanup |
| shared_result | shared result | Event and result separation |
| shared_damage | shared damage | Grid and actor damage, allied cover, walls and fractional changes |
| shared_crowd | shared crowd | Worker lanes, both fight snapshots, body blocking, blades, grenades and character types |
| actor_wire_grid | actor grid records | Visibility, budget and malformed grid objects |
| actor_prediction | actor prediction | Original loopback movement and dense packet on one connection |
| actor_commander | actor commander | Deterministic command feed, resync, seat release and refusal in float |

Keep the native dynamic per-write audit as an independent check. The Fledge tests verify declared access and system order, with no general runtime write interceptor. The obsolete native batched path counter is documented in [shared crowd](fledge-sim-shared-crowd.md).

## Verification

The standalone triggerlab run passed 8/8 fixed. The combined ten-module matrix passed 42/42 fixed and 42/42 float with the pinned compiler. For the combined check, temporary copies on the build volume shared one test-name prefix to exclude imported unit tests. Numerical references in the table are fixed only. The next step is running the matrix in the main test runner with the installed templates available.
