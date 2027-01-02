# Bot descriptors and terrain distances

Implementation 216a35d614.

Compared ComputerPlayer.h, ComputerPlayerHost.cpp, AIControllers.h and .cpp,
ComputerPlayerTerrain.cpp and LocalInputHistory.h. Explicit descriptors pass
their configuration to the first update just as to load and save. Ordinary
ticks keep the old fast path. The registry replaces entries in place and
includes every registered name after the two core kinds, even a duplicate
builtin name. Distances share the route walk, snap sources within eight cells
and pass a saved mask through the normal terrain builder.

Replaced the unused prediction stop with the two-world copy operation.
In-place peer correction already retains the live pool and discards missing
seats. Normal rollback still restores recorded bot state.

Filtered interpreter results in both fixed and float were 3/3 bot_descriptor
and 6/6 registered_bots. Tests cover two matches, seat removal, independent
prediction routes, nearest cells, capped distances, registry ordering, save,
restore, rollback and delayed commands. The split Ready entry for the
softlock header corrects the tracker format. Native callers remain. Repeat
native replay comparison after the build window.
