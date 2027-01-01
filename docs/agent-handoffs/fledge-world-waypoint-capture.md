# Authorized waypoint sample capture

Implementation 75f434b31c.

Base 070e654eea. Compared the command receipt path in WaypointModule.cpp,
the pinned capacity and labels in BehaviorCaptureEcs.h and the feature
bounds in habits.fdg. Only confirmed planner moves enter the persistent
resource. The row ID uses tick and sorted binding ordinal. Inputs are
the eight pre-action route features. No learned actor or player identity
is recorded. This covers match capture, not dataset export from the editor.

The first check rejected a setter lambda. Replaced it with a named setter.
The pinned compiler then passed 226 checks including imports in each of
fixed and float. waypoint_module_test.fdg mode 5 checks the original
capacity-five C++ runs at ticks 1, 60, 200 and 600. Final checksums
17420458230435342100 and 8823579123364234972 matched. Both archives
yielded IDs 256, 257, 258, 22274 and 22785. Verified restore at tick 60,
rejection of a changed capacity on load, and nine invalid configurations.

Next run the standalone capture variant with the original native factory
and exchange saves, then land through tools/fledge/land.sh after the
external volume quiet window. Last progress was 31.3% switched, 55.5% written.
