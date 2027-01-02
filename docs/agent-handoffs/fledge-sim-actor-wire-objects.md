# Arena objects in protocol 6 snapshots

Implementation 8b1db3177a.

Compared `engine/net/authority/Session.cpp`, `engine/actor/ActorModule.cpp` and `engine/actor/ActorSystems.h` at `5239469c2b`. Last reported migration 31.3% moved and 57.5% written.

`game/actor_authority.fdg` collects the ordered actor objects once per broadcast. `game/actor_wire.fdg` selects the first 128 projectiles, 128 loot items and 32 vehicles in unsigned ID order inside each recipient's interest sphere. Objects exactly on the boundary are included. A later selected object with the same low 28 bits replaces the earlier record, as in the C++ record map. The receiver checks the object count, position and per-type bounds before publishing the new view. It also checks that a record's key agrees with the ID inside its payload.

The existing `actor.shot_bytes`, `actor.thing_bytes` and `actor.car_bytes` own field order. Program state, program speed and target, vehicle controllers and ECS handles remain local to the simulation. The decoded car rows have empty owner handles.

## Reference

A temporary probe on the build volume linked `nemi_authority` with the fixed `nemi_shared_match_test` flags and link dependencies. It put the values in `tests/fledge/modules/actor_wire_objects_test.fdg`'s `_seed` into an otherwise default C++ Snapshot and ran `snapshotRecords`. The table records the unsigned FNV-1a digest of each returned value without its key or any length prefix.

| Object | Key | Bytes | FNV-1a 64 |
| --- | ---: | ---: | ---: |
| Projectile | 536870935 | 112 | 8605334764947466758 |
| Loot | 805306379 | 45 | 1086216128923228275 |
| Vehicle | 1073741831 | 73 | 2273794847218360418 |

The fixed test checks all three results. Both numeric modes exercise visible range and cap order, masked collisions, malformed records and a live loopback delta after confirmation. The second view removes a projectile and updates a loot item while preserving the original snapshot.

Full standalone replacement remains open for last standing, races, locomotion, shared grids, persistence, commander connections, failover, prediction and classic full snapshot reception. This stage does not claim process-to-process interoperability.

In the isolated project stage on the build volume, `fledge test --filter "actor object wire" actor_wire_objects_test.fdg` passed 4/4 fixed and 4/4 with `--feature float`. The previous `fledge test --filter "strategy session" strategy_session_test.fdg` passed 3/3 fixed, including loopback and simulated UDP loss. The next views can use `actor_vehicles.race_view` and `actor_standing.view`.
