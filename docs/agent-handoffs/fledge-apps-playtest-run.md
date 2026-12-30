# Playtest run documents

Implementation 52e6030ccf.

Base b20237c3d3, Fledge 7e23e18aa9. Last shared progress 31.3% switched
and 58.4% written. Regenerate nemi_fdg for the observer export.

engine/fledge/playtest_run.fdg now builds the run document for both
game/playtest.told and engine/playtest/Playtest.cpp. The latter is also
used by the editor. It supplies borrowed strings and value rows while
the call is active. Each seat owns the next sorted counter keys and
values. Native incidents can have position and goal independently.
Frames outside the available labels are omitted as in Observer::toJson.

The two playtest_run tests passed fixed and float, covering empty arrays,
counter boundaries, rounding, optional coordinates, a missing frame and
a signed entity. Relinked arm64 Release Playtest.cpp and nemi_fdg_apps.c
against the existing compatibility libraries. tests/playtest_test.cpp
passed with five incidents and nine frames. No editor build ran.

Compared Skirmish for 2, 5 and 10 seconds and perk_arena for 3 seconds
with seed 7 and workers 0. Exercised no frames, no twin, short idle,
dead-end, frozen and stuck thresholds. Before and after each host gave
the same output, stderr, status, run bytes and PNG bytes. JSON also
matched the pre-switch 257968fad3 executable. Its PNG compression differs
from standalone. All eleven decoded RGBA images matched exactly.

In fresh output directories after warmup, 15 rotating runs of the
10 second Skirmish case with seven frames gave median process times of
61.41 ms for the original C++, 610.01 to 612.67 ms for compatibility
and 39.38 to 39.28 ms for standalone. Compatibility still has expensive
tick crossings. Check the combined build after the movement changes.
