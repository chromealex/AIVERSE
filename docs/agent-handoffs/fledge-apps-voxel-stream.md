# Voxel column streaming · 2026-12-30

Implementation 1993b5256b.

Implementation follows games/voxel-sandbox/native/VoxelGame.cpp at
e2ae917662. Columns load highest chunk first. Chunks are present before
lighting starts. The stream orders wanted columns by distance to the
nearest centre then signed x and z, deduplicates overlapping requests,
and drops distant columns outside every keep radius.

C++ Simulation with GameCore, seed 1 at 20 Hz and the rules of
tests/fledge/modules/voxel_stream_test.fdg gave spawn height 32 at
(-1,4). The initial 39 chunks hashed to 14532451593874575765.
Activating a player at (160,32,160) added the nearest two columns,
giving 45 chunks and 531692300240229251. Deactivating that player on
the next tick restored the initial set and hash. Fledge matched both
in deterministic and float mode and retained an edited chunk on a
second return. No full voxel host check here. Next connect the match,
lighting after turns and the roster.
31.3% switched, 55.4% written.
