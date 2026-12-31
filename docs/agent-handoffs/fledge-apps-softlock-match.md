# Headless map analysis for native projects

Implementation 8fff5f1c8a.

Base 785ea6cf85. Integration reading 31.4% switched and 58.9% written.
The native executable gives its existing game to headless_softlock through
the match snapshot. Fledge now owns the model, puzzle verdicts, search,
frame drawing, artifact paths, JSON and status. Both hosts use offline_reports.
The native program no longer calls SoftlockMap.cpp or links lib_puzzle_solvers
directly. The editor and authoring tests still need the old C++ API.
The standalone host uses image.encode. The native host passes the same stb
codec it uses for playtest pictures. Pixel input is borrowed and each result
is copied before the scratch buffer can be reused.

## Evidence

- Moving project preparation out of the analysis module avoided mutable
  project reader tables in the exported library. An initial direct image
  import failed wasm32 generation. The first encoder injection incorrectly
  used default argument syntax. Explicit parameters and the codec boundary
  compiled for all generated variants. A portable uncompressed PNG matched
  pixel for pixel but slowed the native case from 24 to 32 ms, so it was
  replaced. A concurrent float compile mixed two generated ABI versions
  and failed with FDG1005. Rebuilding the C object and relinking corrected it.
- The final headless_softlock module suite including imports passed 361/361
  per numeric mode. headless_playtest and imports passed 362/362 per mode.
  tests/tools/fledge_headless_softlock.py compares the same five fixtures as
  tests/softlock_mcp.py, with and without pictures. The two solvability cases,
  stuck and repaired maps and invalid area matched the old host for exit code,
  both streams, parsed report, file set and decoded RGBA. PNG compression
  differs between hosts. The MCP server itself was not tested here.
- Release arm64. Rebuilt fixed main and generated game against existing
  native libraries. Rebuilt the float OFF target with CMake. Median wall
  times for 21 alternating runs of the stuck case, in ms, old/new without
  and with pictures: fixed 19.68/19.78 and 24.32/24.49, float 19.04/18.91
  and 23.91/23.56. The fixed path is slightly slower. Follow up the repeated
  game.json read in native dispatch. Both links issued the existing alignment
  warning. The earlier seven-run float sample with pictures was 24.66/26.76.
- Standalone build_battle.py --release, median of five: fixed 19.17/6.95
  and 24.87/7.38, float 18.89/5.98 and 23.88/7.36. All 32 deterministic
  openings, 30 three-way restores and 30 float 300-tick comparisons passed
  with the legacy road_race restore switch.
