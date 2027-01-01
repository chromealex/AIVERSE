# Select built-in project factories in deterministic headless builds

Implementation 9646e111e6.

Compared the native registrars in examples/genres/rts and the two
universal AI samples with the factories dispatched by project_modules,
wave_rules and resource_goal. The ten named repository projects now
qualify for AUTO when using their own native directory. Keep float,
foreign modules, added project installers, custom locations, debug
hot reload and unsupported toolchains outside this selection.

CMake tests on macOS arm64:
- The selection matrix passed and all ten real configurations selected
  a standalone C target while reusing the same fixture directory.
- Built the action-rpg selection and ran the eight registered tests.
  All passed. After registering Director and Waypoints, reconfigured
  for universal_ai_director and both additional CTests passed.
- Compared tests/tools/fledge_headless_modules.py against the native
  eight-module runner. All eight final results, full checkpoint logs,
  and reciprocal loads from second five passed. The shortest run was
  survival at tick 541. The three longest reached tick 1801.
- The two AI native comparisons are detailed in
  fledge-apps-headless-ai-restore.md. No fixture checksum changed.

Next compare further project installers with the native builds.
Arbitrary C++ factories and unrestricted Lua still need the old path.
