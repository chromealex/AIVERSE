# Standalone planet project copies

Base deaf61e3df. Registration 657ed63800. Implementation 87f5f982ea.

The planet and ordinary World Processes projects share an ID. The native
PlanetDemoModule installs surface data and PHYSIS. AUTO now identifies the
five pinned native files and requires world.bodies and physis on every map.
It selects the dedicated installer for a relocated project, including offline
CPU and universal kits. A generic kit cannot provide that installer.
Keep the native path for modified factories, native hot reload and projects
outside these checks.

## Checks on 87f5f982ea

- tests/tools/fledge_headless_installer_copies.py passed for four projects,
  both numeric modes, explicit and implicit native directories, edits with
  preserved timestamps and map changes. The planet distribution test in
  tests/tools/fledge_headless_kit.py passed including simulated universal kits.
- Built actual renamed projects with spaces in AUTO, headless only, Release
  arm64, fixed and float. Both planet CTests passed per build.
  tests/tools/fledge_headless_processes.py matched the original OFF factory
  on demo, banks, forest and grass for 120 ticks per map. Compared checkpoints,
  outcomes, save data and bot sidecars and resumed across hosts both ways.
- tools/fledge/headless_speed.py ran eight pairs after warmup, one worker,
  seed 1, default map, 2400 ticks. Median loop time in fixed fell from
  33 to 24 ms (89d8f705059f9cc4), float from 30.5 to 22 ms
  (24d5f8fd1aba4654). These results cover the planet example only.

Next check additional native factory variants against their own C++ owners.
Keep the OFF reference available for comparison.
