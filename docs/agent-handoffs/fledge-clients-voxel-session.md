# Voxel sandbox network session

Implementation 313adcca45.

Integration base `76d1a7b767` plus the voxel host and roster changes exposing `open`, `player` and `io_player`. Before landing, 31.3% switched and 56.4% written.

Compared `games/voxel-sandbox/native/VoxelSession.cpp` and its header with `VoxelGame.cpp`, the native session test in `games/voxel-sandbox/tests/game_tests.cpp`, the hash, archive and simulation defaults and the replication contract. `engine/fledge/game/voxel_session.fdg` uses the match queue, the same player archive and motor, `net_conn` reliable and latest messages, and `voxel_replication`. The match itself stays at 20 Hz as selected by C++ SimConfig with zero tick rate. The motor and snapshot cadence use the voxel game's own configured rate. Protocol 1 hashes the two compact documents and a 32-bit version. Only input angles travel as Q16 in both builds. A snapshot carries native simulation numbers.

The initial syntax check caught an invalid fallback expression in the receive loop. Both ends now drain messages with `net_conn.all`. The pinned interpreter filter `voxel session` in `tests/fledge/modules/voxel_session_test.fdg` passed 3/3 fixed and 3/3 float. Checks cover an independently computed content id, 34-byte inputs, 329-byte snapshot with one remote player and one mob, rejection of malformed messages, bounded queues, stale and equal ticks, content mismatch and reconnect. A loopback server and client used a flat, single-layer map with 13 chunks and a 30 Hz motor. Checks include ack progression, replay of pending inputs, synchronized movement, server edits, and authority checksum isolation from local edits.

No real transport or native build was run. The smaller loopback exercise leaves the original 200-step project test with more than 200 chunks and C++ cross-endpoint verification for the integration pass. Wire the voxel server and client applications to this session before retiring the native paths.
