# Headless AUTO for renamed copies of the game examples

Implementation f876800c53.

Baseline 4758bf115a. The built-in modules already present in project_modules.fdg
can serve complete copies of the four demos, eight genre projects and four
native labs listed in tests/tools/fledge_headless_copies.py. No C++ file from
the copied directory is executed by selection.

Default.cmake reuses the factory hashes, including file names, registration
and private headers, before reading the registered ID. headless_data.py
requires one matching rule declaration and validates the project and maps.
Both checks run again on build. Arbitrary native installers, a mismatched
registration, a second directory, added headers, links and hot reload stay
on the native path. Planet and flat gravity remain separate.

## Checks

- Ran tests/tools/fledge_headless_copies.py CHECKOUT --compare NATIVE FLEDGE
  twice. All 16 projects selected the standalone runner in a reused CMake
  cache. Original C++ and Fledge had identical tick 80 checksums, simulation
  and bot saves, successful eight-tick restore probes and reciprocal loads.
  Changed Gather's private header and the rule ID while preserving timestamps.
  Both build guards failed as expected. Selection recovered after restoration.
- Used the original arm64 Release headless objects and libraries from
  257968fad3. Recompiled the 16 matching factory sources at their original
  settings with the combined native registrar. Compared with 4758bf115a
  standalone Release. Five alternating samples after warmup using
  tools.fledge.headless_speed.measure and compare, seed 1, workers 0,
  max 120 game seconds, agreed on every checkpoint and result. Median loop
  times in ms for C++ / Fledge in test order were 8/5, 14/8, 4/2, 5/3,
  3/2, 52/22, 54/23, 1/1, 15/7, 6/4, 3/2, 10/4, 8/5, 11/8, 8/6 and
  28/18. Mean step and loop checks passed in each case.
- With no compiler environment a real generic arm64 kit selected the copied
  action RPG and passed kit, factory and data checks. This check reused the
  existing kit and did not rebuild the executable. Float selection checked
  on Gather, no float runtime comparison in this stage.

Next keep genuinely edited C++ factories on the native path until their own
Fledge implementations are available. The project selector cannot map them
by ID alone.
