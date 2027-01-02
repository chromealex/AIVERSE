# Voxel peer replication

Implementation fb6b750673.

Compared engine/net/voxel/VoxelReplication.h and the replication fixture in tests/libraries/voxel_tests.cpp. The new game/voxel_replication.fdg sends ordered unloads, filtered edits and distance-sorted snapshots. The budget excludes unloads and may be exceeded by the last snapshot. Revision gaps invalidate every staged edit for that chunk. The mirror returns old blocks for relighting and keeps remote writes out of the authority edit queue.

An inline increment initially failed to parse. After correction the interpreter passed 4/4 fixed and 4/4 float. Checked canonical VM bytes, reject-before-mutation, duplicate delivery, revision loss, resend, unload order and the native radius-two budget (10 sent, 55 pending). Used empty chunks to isolate scheduling. No native binary or socket run yet. Next use this codec in VoxelSession. Before integration 31.3% switched, 56.2% written.
