# Handoff: sums of tests for Clang, and the generated files of the shared branch

2026-12-29, lands in `claude/project-thread-85kgdi` in the commit that brings this file.

## Done

- 43 tests of `tests/fledge` took several random numbers in one call, so Clang (the Mac) gave them other input than GCC. They have a second sum now,
  `BY_ORDER(gcc, clang)` of `tests/fledge/by_order.h`, recorded with Clang from the Fledge code that gives the first one.
- `tools/fledge/land.sh` with `GENERATED=1` keeps the generated files of its own branch in every merge. A merge with files of the older compiler had put
  90dc4d3cc0 back over daf7494932 (7218a4bf11).

## Results

- With GCC: the sums are the old ones; 42 of the 43 pass a syntax check, `script_float.cpp` needs the headers of Lua from the build. They run in the next full build.
- With Clang on x86-64 each passed when its sum was recorded, on 37ee8644ff.

## Open

- 18 more tests fail with Clang, and the script that recorded the sums found nothing to record in them; why is not known yet: follow_rig, region_book, region_rest, atlas, people_show, people_edits,
  match_config, match_people, goals, encounters, progression, harm, vehicle_care, race_driver, diplomacy, capture, soft_ground, liquid; and texture_files.
- 35 tests give other sums on ARM than on x86-64 (sin, exp and such of the C library). A Mac still says that they fail.
- The full check on the Mac Studio waits for its build disk, which hardly answers.
