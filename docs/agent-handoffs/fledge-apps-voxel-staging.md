# Dedicated voxel server staging

Implementation 5e8ab1d709.

Compared the standalone entries in games/voxel-sandbox/apps and their dependencies with the existing netbot staging. Build with tools/fledge/build_battle.py --app voxel-server and an output path. The voxel protocol admits both numeric modes. Unlike the relay server the voxel entry needs no matchmaker or replay build id.

The staging script passed the voxel-server entry in fixed and float, and the original netbot, server, battle and optional community registry checks. The independent headless AI argument tests passed 3/3 including rejection of AI overrides for this app. No native binary or socket run. Next verify startup and final checksum against the C++ application. Before integration 31.3% switched, 56.4% written.
