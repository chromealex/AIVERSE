# Voxel sandbox players and mobs · 2026-12-30

Implementation 2e047bf74f.

Base `5f1e6717ec`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.4% written.

Compared setup, io, serializeState and hashState in
`games/voxel-sandbox/native/VoxelGame.cpp`. The new
`engine/fledge/game/voxel_roster.fdg` uses voxel_player.Body and Input,
voxel_ticks.Spot and the shared game archive and digest. Call start with
the computed spawn and the number of players on the map. Call io after
world and tick arrays on a roster initialized to the expected player
count. A failed read leaves it unchanged. The caller still needs to
validate and restore world and ticks before committing a full load.
Call hash after the two world and tick hashes. The native checksum
excludes the player and mob vector counts but includes path lengths.

A temporary C++ probe linked with the existing Mac voxel game library.
The one player and one mob fixture in
`tests/fledge/modules/voxel_roster_test.fdg` yielded 367 bytes,
archive digest 169120167115224708 and state suffix digest
3521641743077031404. Zero Real fields allow both number formats to use
the same native reference. A separate round trip exercised nonzero
fractions. Both fixed and float passed 3/3 direct filtered tests,
including all 367 truncated inputs and six corrupt field offsets.
No full build or network test. Next integrate world, tick and roster
state in the voxel host.
