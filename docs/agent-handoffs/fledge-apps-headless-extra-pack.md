# Additional public packs in ordinary grid and voxel projects

Base `b20237c3d3`, implementation `623d17f323` on codex/nemi-kit-check. Last shared progress 31.3% switched, 58.4% written. Plan and delivery record docs/fledge/apps.md, manifest docs/features/fledge-apps.json.

## Ownership

apps/headless/main.cpp dispatches only actor to playFps before ordinary play. Its grid and voxel branches parse game.json and map JSON directly, use fileReader for composed rules and std::ifstream for tiles and scripts. Replay calls the same loadMap and loadRules. Only ActorRunner.h installs platform::makeContentReader. Fledge mirrors this split in game/headless_cli.fdg and game/headless_project.fdg. The world reader in game/headless_actor.fdg remains unchanged.

tools/fledge/headless_data.py now permits an extra public RPAK in data-only game or voxel projects. It records the pack as a dependency and reads only the 64-byte header plus file size for admission. Pack.h and pack_file.read_head supply versions, flags, table bounds and compressed size constraints. It rejects links, external or protected flags and unknown formats. No client archive entries are loaded or verified by the grid and voxel simulations. Missing loose inputs, new scripts, project installers or bindings still cannot qualify via this change. No CMake, protection or generated file edits.

## Checks

Ran tests/tools/fledge_headless_data.py with the pinned checkout. The CMake AUTO and build-time check matrix passed, including default and explicit game, voxel and actor with inline and split packs. Preserved-mtime edits reject unsupported flags and out-of-range directories. A final refinement also checks split table offsets and confines the symlink fixture to POSIX.

Ran tests/tools/fledge_headless_extra_pack.py with the arm64 fixed native and standalone runners from the earlier distribution check and the original skirmish and voxel_sandbox JSON. The first attempt used save-at zero, which disables saves in ordinary play. Switched to the one-second boundary in both runners. The test packs malformed rules.json into a valid public archive alongside valid loose rules. Twelve runs (two programs, two games, three layouts) matched final checksums, checksum log bytes and save bytes. Skirmish produced e9ec714dd33473bb and voxel_sandbox 1c36f20908198f7c at seed 1. The test also rejects a missing loose rules file and a bad split table offset.

Measured 15 Python eligibility checks per case in loose, stored and split order. Median microseconds in the first run were 24,411 / 24,669 / 24,362 for grid and 998 / 1,007 / 1,037 for voxel. Repeating after the split offset check gave 26,557 / 25,149 / 25,214 and 1,194 / 1,098 / 3,617 respectively on a busy build volume. The checks run at configure and build time only.

Next compare other eligible data-only projects. No runtime speed claim or full module suite here.
