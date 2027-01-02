# Shared playtest observation

Implementation 9355f25851, based on 46793075e0. Last integration reading
31.3% switched and 58.4% written. This stage reduces the two observer
implementations without changing any simulation system or main.cpp.

## Native reference and ownership

Compared engine/playtest/Playtest.cpp with game/playtest.fdg. Both now
use playtest_watch.fdg for eight names in IncidentKind order, the three
failure classes, the freeze latch and the selection of stuck episodes.
Native incidentKindName keeps copied strings after Fledge thread memory
ends. The public methods and enums of Playtest.h are unchanged. Recompile
users of Observer because its private layout changed.

The input hosts still own the optional diagnostic source and ECS reads.
A stuck group uses the first flagged input in that cell, even when rows
were filtered or groups reordered. The owner and goal come from that
input. The centroid remains the first report position on later episodes.
Only accepted cells acquire an index into the append-only incident list.
This list is bounded by the configured incident cap (64 by default).
A dropped cell can be counted as dropped again. The original freeze
threshold is inclusive and uses the unsigned tick difference. A finished
match keeps the previous latch. Both hosts retain incident capture and
frame limitations.

## Checks and integration

- Checked the refreshed exports/apps.fdg in a separate staging directory.
  The first observer check found a stale staged map_ways.fdg without
  finish_blocked. Refreshing it from this base resolved the error.
- tests/fledge/modules/playtest_observer_test.fdg passed four checks in
  each of fixed and float using the pinned interpreter. Includes a live
  two-player observer with consecutive stuck episodes, incident limits,
  changed goals, unchanged match checksum, negative cells and packed IDs,
  freeze reset and rollover and every incident class.
- No shared library generation or native build was run here. The integration
  owner must regenerate the four apps exports and rebuild Playtest.cpp,
  engine/game/PlaytestHost.cpp, tests/playtest_test.cpp and the separate
  tests/fledge/playtest_watch.cpp driver. Run playtest_test and
  playtest_headless through CTest and check the 12-case watch driver
  against bc33e71723f45db7. No land or push from this branch.
