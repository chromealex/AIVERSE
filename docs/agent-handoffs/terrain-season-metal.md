# Seasonal cover on Mac

Branch `claude/taiga-engine-hooks`, implementation `0fa0ea161a5df0ccde2337f667c00bcec7734cf1`.
Main was integrated in `a893e0e4bb` before this stage. No runtime or save schema change.

- `tests/physis_integration_test.cpp` uses PHYSIS external snow and ice on distinct
  cells. A fresh simulation matches the saved checksum and the next two ticks.
  The host reapplies derived NEREID water rise. The external writer remains available.
- `tests/render/season_cover_frame.cpp`, `CMakeLists.txt` add the native
  `season_cover_frame` test. Two fixed threshold fields use four uniform
  SeasonSurface states. At each of low, medium and high quality, 28,800 land pixels
  changed and zero water pixels changed on snow. Ice changed 28,800 water pixels
  and zero land pixels. The thaw readback matched the starting frame byte for byte.
  The sample is synthetic terrain drawn by the production renderer on Metal.
- `skills/world/aiverse-terraweave/SKILL.md`, `docs/terrain/AGENT_HANDOFF.md`,
  `docs/features/terrain-season-cover.json`, `docs/devlog/systems.json` and
  `docs/devlog/live/site.json` describe the actual PHYSIS and NEREID contracts.
- `docs/evidence/terrain-season-metal.json` records the native rerun and checks.
  The focused executables used existing Mac build flags and libraries with the
  updated test translation units in a separate directory. Initial isolated links
  needed the game view library and replacement of the correct entry point object.
  The new CMake target still needs the combined build. Catalog and site checks passed.

Next: run both CTests in the merged build. Verify the editing path in Studio and MCP,
measure larger maps, capture the real WebGL demo and complete publishing review.
Do not mark this item done on the strength of the flat native fixture.
