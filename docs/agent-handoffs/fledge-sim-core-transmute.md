# GameCore TRANSMUTE map setup

Implementation 665af90b96.

Follows 03fbd39d26. Last migration reading 31.3% switched, 57.8% written.

## Native comparison

`engine/game/GameCore.cpp` calls `setupTransmuteMap` after the core command declaration and before project modules. The standalone match did neither registration nor placement for these components. The original new test failed on the missing seven schemas and shared command. Compared `engine/game/TransmuteMap.cpp`, `engine/mechanics/EcsTransmuteHost.h` and `tests/ecs_transmute_gamecore_test.cpp`.

`game/match_setup.fdg` invokes `game/transmute_setup.fdg` in that setup slot. The existing document reader validates authored components against the placed entity array before any pool is installed. `transmute.fdg` owns the properties, lease operations and persistence. The host adds command 0xF102, a shared load validator and the return system. The seven columns and optional eighth budget column enter the existing save, checksum and rollback registry. The command handler and the existing bridge reuse ownership and stream checks from `game/transmute_map.fdg`. The bridge keeps its original pool reads. The module uses the actual ECS columns.

The unconfigured path performs one pass over map entities at setup with key indices. It allocates no missing nodes, creates no pools, registers no command or system and adds no work to ordinary ticks. The optional access audit observes the actual schema bytes. No performance benchmark ran in this stage.

## Checks

The new `tests/fledge/modules/transmute_map_test.fdg` covers maps with no bodies, free and budgeted endpoints, invalid bounds and static collider placement. The match checks duration, live ownership, sequence jumps, simultaneous mass transfer and restitution copy, charges, audit, eager rollback, peer restore, expiry and unpaid retries. A first arena ended immediately under default elimination rules. A long score victory condition keeps both players active for the exercise.

Using the same arena, the C++ headless executable with seed 29, one second, save at one second and a checksum log returned cd3e52b22c4114f1 at tick 20. A temporary interpreter check read that native save, compared the state with an independent Fledge run and found no byte differences in the 6769-byte saves. The module test pins that fixed-point checksum. No network session or new application build was run here.

The pinned compiler fetched locked dependencies in a dedicated staging directory. Its interpreter passed 11/11 fixed and 11/11 float across transmute_map, core_map and example_intents.

## Remaining scope

No Ready change for `GameCore.h`. Its native compute-device bindings and asynchronous ORCA and LIQUA ownership remain outside this map setup. Continue testing networking and contact consumers separately. No changes to CMake, generated outputs or native sources.
