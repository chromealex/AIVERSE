# Voxel sandbox content · 2026-12-30

Implementation 9d930c06ac.

Base `3a60281e3b`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.4% written.

Compared `games/voxel-sandbox/native/VoxelGame.cpp` readContent with the
toolkit's VoxelData, VoxelGenData and VoxelTicksData readers. The new
`engine/fledge/game/voxel_content.fdg` consumes the existing rule_worlds
rows. It resolves block names, retains air at zero, checks fluid groups,
supplies voxel_maker and voxel_ticks, and reads the game parameters and
hotbar. Caller supplies composed project rules and applies any match seed.
Render fields are validated by the reader and skipped by this headless host.

Filtered `tests/fledge/modules/voxel_content_test.fdg` passed 3/3 in both
fixed and float. A temporary C++ probe linked against the existing Mac
voxel game library and ran readContent on the installed voxel_sandbox
template. Its blocks, voxelGen and voxelTicks equal the three documents
in `examples/libraries/voxel`. Starting at 1 and accumulating
`n = n * 65599 + value` modulo 2^64 over settings, lands, ores, kinds
and reactions gave 15104448511425613496. Appending all block ids in
chunk (-1, 4, 0) gave 16823721054887448248. Both values matched the
temporary Fledge template test in fixed and float (4/4 each including
the other tests). A first link attempt targeted an incomplete build.
The compatible Mac build provided the libraries. No full build or
network tests. Next connect world streaming, ticks and player state.
