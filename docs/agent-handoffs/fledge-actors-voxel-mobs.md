# Voxel mobs, 2026-12-30

Implementation c293e185e4.

Base `ba4f007e16`. `engine/fledge/game/voxel_mobs.fdg` takes the roster, resident world, content and the match's PCG pair. The host calls `tick` once after block updates. `voxel_nav.fdg` uses the common best-first frontier and includes the movement and spawn options used by `games/voxel-sandbox/native/VoxelGame.cpp::tickMobs`. Player and mob movement use the same sweeps and motor with separate speed and height parameters. The roster retains path cells and timers across saves. Dead players stay in the target set until the end of the current mob pass, as in C++.

## Native comparison

Linked a temporary driver to the existing macOS headless libraries. Called the original `VoxelHost::tickMobs` with a real Simulation RNG restored to 12345/77. The fixture in `tests/fledge/modules/voxel_mobs_test.fdg` builds 16 chunks with sky 15, one floor and a one-block ridge. A single inactive player starts at (0.5,1,0.5) beside a mob, then activates at tick 601. Day length 600, cap 3, spawn interval 20, player health 1000. The test isolates the mob phase with a stationary player. The native checksum follows the roster portion of `hashState` (time, next mob, spawn, then player and mob archive bytes).

| Tick | Mobs | HP | PCG state | Roster checksum |
| ---: | ---: | ---: | ---: | ---: |
| 1 | 0 | 1000 | 12345 | 10038020475873199279 |
| 300 | 0 | 1000 | 12345 | 771947844604674937 |
| 600 | 0 | 1000 | 12345 | 13508216088839028950 |
| 900 | 0 | 1000 | 9463534834884940628 | 10573199346997157542 |
| 940 | 2 | 1000 | 9315490956724842272 | 9688144190683126704 |
| 980 | 3 | 1000 | 2099315680227020247 | 12410156131783650179 |
| 1200 | 3 | 964 | 2099315680227020247 | 1448887958794536777 |
| 1500 | 0 | 880 | 17417013112328902273 | 17154199222417792305 |
| 1800 | 3 | 847 | 18109403139460663668 | 17609185473857167350 |
| 2100 | 0 | 757 | 3839720273460739446 | 17748194273689308889 |
| 2400 | 3 | 700 | 13007947934793705386 | 6960721837657467826 |

All eleven fixed-point checks matched. Float checks cover PCG, health and counts only. The first 600 ticks consume no draws and remove the old mob immediately. A second native driver ran `engine/bots/voxelnav/VoxelNav.h` on a one-block ridge and a water column. Both paths matched cell for cell, including the three-block drop. Both exhausted-budget and low-ceiling queries returned no route. Additional tests cover lethal damage, losing all targets and creative immunity.

Fledge tests including imports passed 49/49 for voxel_mobs and 19/19 for voxel_player in each numeric mode. Formatting and manifest checks passed. The native fixture first lacked GameCore registration libraries and was linked with the headless target's existing dependency list. The original motor helper name interfered with race_bot type inference in combined imports and became `move_with_motor`.

Next verify complete host matches, streaming and resume through `voxel_match`. Generic diagonal agents and custom spawn filters are outside the options used by the game. The C++ host remains available. Port progress 31.3% replaced, 55.4% written.
