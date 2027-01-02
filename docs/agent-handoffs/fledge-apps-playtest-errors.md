# Offline playtest errors and refused steps

Implementation 5b3298e774 on 8ab01e5555 with 8e8f79039c and 5265993e04.

PlaytestHost.cpp uses the cumulative error count. game/playtest.fdg now looks
back through the retained log only after that count increases, using the
native generic message if the new error is already gone. Passive seats follow
the native array, object and byte conversion rules.

An offline host that refuses a step used to leave the loop spinning.
The chosen behavior is a crash incident with the last completed replay tick
and no determinism claim. Refusal during the second simulation fails the
determinism check. This policy concerns offline playtests only.

The first headless_playtest_admission_test.fdg fixture ended before the gate
because it had no key buildings. Selecting score victory fixed the fixture.
All seven selected module suites passed on rerun. Admission, headless_script_log,
project_guards, script_cooldowns, project_callbacks and script_errors passed
directly in fixed and float modes.

The previous offline Fledge binary failed the stream incident assertion.
Against native 257968fad3, tests/tools/fledge_project_playtest_errors.py
passed both cases with identical checksums, exit status 1 and two-way replay.
Release wall medians in ms for 11 pairs after warmup were 92.29 to 36.34
(stream) and 28.70 to 12.47 (burst). These are end-to-end timings.
tests/playtest_headless.py passed. All 27 Release CTests passed in 249.18 s.
All 108 headless checksum rows matched the native reference byte for byte.

Progress remains 31.4% switched and 59.1% written. Native callers still
require PlaytestHost.cpp. Next check remaining project-specific fallback
requirements before removing the native entry point.
