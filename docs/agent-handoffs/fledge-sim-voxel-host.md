# Voxel host clock, public helpers and save restoration

Implementation a5095a9686.

Branch `codex/nemi-dec29-port`, starting revision `d3f3285284`.
Last tracker 31.3% switched and 56.2% written.

Compared `games/voxel-sandbox/native/VoxelGame.cpp` and `VoxelGame.h`
with `engine/fledge/game/voxel_*.fdg`. The match runs stream, active
players, scheduled block updates, relighting and mobs in that order.
The player phase now takes the already incremented 64-bit world time,
also used for notifying block changes. The motor interval comes from
the content's tickRate. Previously the host used the previous match
tick and the match's own rate. Wrapping to 32 bits is confined to the
stored cooldown and hit stamps. The command shape check is separate
from decoding, consistent with GameCore dispatch without a grid.

`voxel_match.open` returns the Run and Host together. The same Host
holds the current roster, content, world and queue after a restore.
`begin` keeps the original runner API. `voxel_player` exposes daylight
and command ownership. `voxel_actions` exposes the two body boxes.
`voxel_roster` exposes the player constructor and individual archive
functions, also used to save and hash the full roster.

`voxel_world.load_columns` uses the 2^20 record limit of
`engine/toolkit/voxel/VoxelPersistence.h`, independent of the pending
edit limit. Width and vertical bounds come from the save. The supported
height is still the 33 inclusive layers allowed by readContent.
`voxel_stream.restore` lights each complete resident column top down
before inserting the next one and clears derived render marks. Archive
validation and restoration complete before replacing live state.

## Verification

Filtered interpreter results in each of fixed and float were 4/4
`voxel_host_test.fdg`, 4/4 `voxel_actions_test.fdg` and 3/3
`voxel_roster_test.fdg`. The first action test needed an explicit
unsigned loop counter conversion. The new restore fixture needed a
single-expression callback and element-wise comparison. Checks cover
10 Hz movement under a 20 Hz match, respawn on world tick 41, time
above signed range, input routing, daylight, collision heights, archive
round trip, changed bounds and column visibility during relighting.

## Switch status

The game paths in VoxelGame.cpp and VoxelGame.h have Fledge owners.
Content, stream, world, player, actions, turns, roster, navigation, mobs
and match cover the game host. The voxelGame object selection in
`headless_project.fdg` covers the registration in
`VoxelHostRegistration.cpp` for the standalone runner. CMake still
links the native host and registration into game executables and
VoxelSession.h still includes VoxelGame.h. No C++ was removed. The
session itself is a separate stage.

Next rerun the active-player `voxel_match_test.fdg` and
`tests/tools/fledge_headless_voxel.py` in the build window. The
earlier native comparison is in `fledge-apps-voxel-match.md`. This
stage ran no native binaries, build or complete match suite.
