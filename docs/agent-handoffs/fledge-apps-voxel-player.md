# Voxel player movement and input · 2026-12-30

Implementation f9c4c5b6fe.

From games/voxel-sandbox/native/VoxelGame.cpp at c9caa848c3.
game/voxel_player.fdg encodes and decodes the seven argument command,
calculates day darkening and steps the player with the shared voxel_ways
solver. The solid callback must include unloaded cells. It handles the
motor constants used by readContent, fluid samples, jump, crouch,
step up, support probing and fall speed. No changes to the native host.

Reference built against both native nemi_headless link lines using
the VoxelGame.h API. A single resident chunk had a one-block step at
x=8, a drop of three at z=8 and water below height 6 for x<4. For
each input in tests/fledge/modules/voxel_player_test.fdg the native
probe called command, decodeInput and movePlayer at 20 Hz. It folded
Q16 xyz positions, xyz velocities, pitch, fall speed, grounded, inFluid
and skyDarkening for a 1001 tick day using the test's recurrence.

| Inputs | Deterministic | Float |
| --- | --- | --- |
| 1 | 537524496 | 26116820 |
| 32 | 2123429744 | 2075850334 |
| 256 | 1258059507 | 1381558025 |
| 4096 | 1688460971 | 1105557570 |

python3 tools/fledge/module_tests.py voxel_player passed. The test
also checks each bad command boundary. Next connect world storage,
streaming, gameplay ticks, inventory and save state before accepting
voxel projects. No end-to-end voxel match yet. 31.3% switched, 55.4% written.
