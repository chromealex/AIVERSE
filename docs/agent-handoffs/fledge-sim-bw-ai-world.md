# Bunker Wars bot battle view

Implementation 97f603545f.

Branch `codex/nemi-dec29-port`, starting revision `2ff3621eff`.
Last tracker 31.3% switched and 56.0% written.

Compared `games/bunker-wars/native/bw-ai/BwAIWorld.cpp` through the battle
row conversion against `engine/fledge/game/bw_ai_world.fdg`. The caller
keeps one Routes cache per bot and passes it to build on each decision.
The returned World exposes rows from the project's `battle.fdg`, entity
and position lists, map dimensions and counters. Its route data is
shared with the cache and should be consumed before the next build.

The lane signature and ordered points control geometry reuse. Tower
range changes invalidate coverage and proximity, while current send
gates are read on every pass. March projection joins walking units,
spawn groups and pending garrisons. Current strength includes pending
orders until expiration. Production and tower estimates reuse game stats.
Both match and screen time use integer division as in `engine/core/Fixed.h`.
The original rounded ratio was one Q16 step high at tick one of 20 Hz.

The pinned interpreter passed 4/4 fixed and 4/4 float in
`tests/fledge/modules/bw_ai_world_test.fdg` with the BW world filter
and staged battle module. Initial type errors in the numeric maximum
and test gate mutation were corrected. Checks cover unchanged simulation
checksum, alliances, pending discounts, tower statistics, row lengths,
reverse traversal, cache invalidation, gate changes, screen reentry
and a pending march with no walking unit. No native run or full suite.

Next connect the view to the map state update, thinking and command
paths, then compare complete native bot traces on project maps.
