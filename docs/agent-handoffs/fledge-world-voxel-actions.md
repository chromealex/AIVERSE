# Voxel sandbox player actions

Implementation a1241ee787.

Started at 69b1b4cd1b. Tested with the roster from de0386eb1f and stream from 1993b5256b. Compiler version follows engine/fledge/generated/VERSION.

engine/fledge/game/voxel_actions.fdg ports applyCommand, tickPlayer, target, give and changed from games/voxel-sandbox/native/VoxelGame.cpp. The caller advances world time and supplies the tick and motor interval. Commands flow through voxel_player.decode. A player's first sequence may be zero. Movement uses voxel_player.move with unloaded terrain solid. The slot is selected before waiting for a missing column.

Block selection uses voxel_ways.line, stopping on missing terrain and looking through fluids. Mob selection uses world_solids.against_box on the same segment. A block wins equal-distance ties. Placement tests strict overlap, so a touching face is allowed. Edits use voxel_world.set, voxel_stream.change and voxel_turns.notify in order. The original host checks every living player for obstruction, including inactive slots. An attack resets the breaking flag while retaining the progress counter. A fresh placement press may override the repeat delay.

## Checks

A temporary C++20 harness extracted the original movement, targeting, change, give and tickPlayer methods, exposing private members and dropping the unused Simulation argument for this probe. Both native numeric modes returned identical results for seven ticks. A two-tick stone break through water gave one item, sand placement consumed one item and set the next placement tick to 8. The mob took five damage at tick 5 with the next attack at tick 15. Queue hashes were 2119153104339219929, 1677720552951542071 and then 5472582556512845456 through tick 7.

tests/fledge/modules/voxel_actions_test.fdg reproduces the native targets, inventory, timers, damage and pending queue hashes. Additional tests cover stale and malformed commands, partial inventory overflow, missing terrain, overlap, creative mode, landing damage, respawn and unbreakable blocks.

Direct Fledge runs passed 50/50 in each numeric mode including dependencies. python3 tools/fledge/module_tests.py voxel_actions passed. python3 tools/fledge/progress.py reported 31.3% migrated and 55.4% written before integration.

Next connect apply and tick in the sandbox host and check combined snapshots with scheduled turns and mobs. Native host registration and client prediction remain separate.
