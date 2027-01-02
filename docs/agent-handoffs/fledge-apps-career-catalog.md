# Compiled career projects

Plan f81fa840e2 and implementation 3c1a647960 after 1f5728e3a9 on
31dd29c8bf. See the separate career API handoff for the seven operations.

apps/headless/fledge/Default.cmake tracks the career source with the other
catalog inputs. tests/tools/fledge_headless_raid.py now reuses the positive
and BAD fixtures from project_career_test.fdg. Compare the native and Fledge
script logs and pinned checksums, including independent handler failures.
The C++ reference reports four errors. The combined module test with
project_career, project_progression, headless_actor, region_pending and
actor_region_archive passed 398 checks in each numeric mode.

The first binary run exited 2. The test stopped reading the Lua body at an
escaped quote at the end of a line. bf8ed4951a consumes doubled quotes in
Fledge literals. After the fix, run tests/tools/fledge_headless_raid.py
with native, standalone and template root arguments plus --benchmark,
then repeat with float binaries and --float. Both mixed orders, career,
career_errors, progression, perk_arena, raid and extraction matched in both
modes. Career checksums ba25cd90cf02009f and 7f6ea74f989cfd1b, errors
de7de69572f7b232 and ec02fd55b9e7bccd.

Mac arm64 Release, C++ from 257968fad3 against standalone, 8 repetitions,
seed 7, 120 seconds. Career loop 4 to 2 ms for 2400 ticks in both modes,
step 1.189 to 0.231 us fixed and 1.200 to 0.235 us float, p95 2 to 1 us.
Perk Arena loop 23.5 to 21 ms and Extraction 9 to 5 ms in both modes.
These are whole runs with setup callbacks, not timings of individual API calls.
Next exercise commerce in both compiled runners.

The combined build matched all 108 native rows from headless-checksums.sh.
Income 11000 ticks took 16 to 8 ms (p95 step 2 to 1 us). Six float project
hook comparisons passed. CTest passed 31/32 initially. The catalog rejection
failed twice at the expected diagnostic. Unlike the other cached input tests,
the perks edit could trigger a CMake regeneration before running the cached
target. 494be25897 preserves the timestamp for that edit. The negative check
still requires the exact diagnostic and the next configure must select OFF.
The failed test passed twice with --repeat until-fail:2 (60.10 and 63.92 s).
