# Dedicated voxel host selection and loopback checks

Base `c750d8dcb3`, implementation `e728ad4bb4`. Latest shared reading was 31.3% switched and 58.4% written.

## Native comparison

`games/voxel-sandbox/apps/server.cpp` uses Project.h and VoxelSession.cpp. VoxelHostRegistration.cpp requires a voxelGame object in the composed rules. The standalone reader already checked the manifest, but could still create a default world for an unrelated rules file with blocks and voxelGen. The dedicated Fledge entry now rejects missing or non-object voxelGame before opening its listeners. The native executable reported `rules: no types defined` for empty rules, and `voxelgame::host: the simulation does not run a voxel world` for otherwise valid grid types. The dedicated entry does not run every unrelated grid validator on malformed non-voxel projects.

The native server selects seed 1 and counts transmitted bytes at the session boundary. For the one-layer fixture from voxel_server_test.fdg, no peers and 20 Hz, the fixed C++ executable and the Fledge interpreter produced the same unsigned decimal output.

| Ticks | Checksum | Bytes sent |
| ---: | ---: | ---: |
| 1 | 16656928447242174231 | 0 |
| 3 | 9218548583861277888 | 0 |
| 9 | 7697005152441651765 | 0 |

## Checks

The pinned interpreter ran voxel_server and voxel_session, 8/8 fixed and 8/8 float. The decimal oracles are fixed only. The session tests include in-memory peers, snapshots, prediction and server edits. The host checks include UDP before WebSocket admission, bounded step work, listener closure, the first checksum above the signed 64-bit range and rejection before listening.

`python3 -B tests/tools/fledge_voxel_server.py NATIVE` passed against the dedicated C++ program with real local UDP and WebSocket listeners. It covers the installed-folder environment override, explicit project paths, missing input, libc++ diagnostics on macOS, narrowed port and tick counts, a busy WebSocket port and exact startup and final lines. All sessions run for at most nine ticks.

The integration owner will build the standalone program and run `python3 -B tests/tools/fledge_voxel_server.py NATIVE STANDALONE` on fixed binaries. This stage did not compile the standalone executable or connect a live player.
