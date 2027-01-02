# Voxel host in the headless runner · 2026-12-30

Implementation 3ac1488af6.

The program now picks the voxel host from the voxelGame object, as
VoxelHostRegistration.cpp does. It uses match_run for command dispatch,
checkpoints and the save envelope. The host owns streaming, block updates,
player actions and mob behavior. Playtest starts both its original and its
verification match with the same project factory. No grid benchmark runs
on a voxel world.

With the C++ reference from the deterministic build and the complete
Fledge runner, tests/tools/fledge_headless_voxel.py passed against
voxel_sandbox. At 200 ticks seed 1 the checksum was f8aa890c3015822c.
The logs, saves and bot state matched byte for byte. Both directions
of replay and loading worked. All three restore checks passed. Both
programs refused the path benchmark and their one-second playtest
reports agreed on players and checksum 1c36f20908198f7c.

The active-player reference used native GameCore and Simulation::inject
every ten ticks with the inputs from voxel_match_test.fdg. The Fledge
test passed in both modes with a fresh load at tick 50.

| Tick | Deterministic | Float |
| --- | --- | --- |
| 1 | 3885408878737749491 | 14543053112375121967 |
| 20 | 9432944557034604936 | 8720267371810213293 |
| 50 | 11042567723509565707 | 61894766812049427 |
| 100 | 3168224805828182691 | 1079575125271987821 |

Next check projects using standard rules. The default build still
has the native host for runtime scripts and external modules.
No full CTest rerun. 31.3% switched, 55.4% written.
