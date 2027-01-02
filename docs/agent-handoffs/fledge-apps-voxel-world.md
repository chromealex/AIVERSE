# Resident and parked chunks · 2026-12-30

Implementation 1fca42f518.

The match storage in game/voxel_world.fdg uses the existing voxel_files
and voxel_saves codecs. It retains resident revisions, tracks simulated
writes, dirty neighbours and edit overflow, parks edited chunks and
regenerates clean ones on load. Keys sort as signed x, y, z, using the
height interval accepted by VoxelGame::readContent and its default width.
This part does not replace VoxelWorld.h for replication or region tools.

Compared with engine/toolkit/voxel/VoxelWorld.h at e2ae917662. Native
probe linked with nemi_headless and the stone and water registry. Used
the 4096 writes from tests/fledge/modules/voxel_world_test.fdg and a
two-entry edit limit. The following world hashes agreed.

| State | Hash |
| --- | --- |
| Empty | 9978539688854241757 |
| 36 resident | 7596292026503455528 |
| After edits | 10901455059305554719 |
| 24 unloaded | 269512091761807885 |
| All reloaded | 10901455059305554719 |

Filtered tests passed in both modes. module_tests.py voxel_world
voxel_player passed. The test also checks an invalid block, a damaged
resident count and a save/load round trip with parked data. Next add
column streaming and rebuild derived light in the voxel host.
31.3% switched, 55.4% written.
