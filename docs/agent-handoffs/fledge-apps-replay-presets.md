# Fledge, apps: stage 73, saved replays of effects

- `apps/editor/fledge/replay_presets.fdg` holds the rules for a preset (stage, camera, seeds, parameters of the graph), the plan for files
  that moved to other folders, and the form of a preset for other projects.
- `SpectraGraphOps.cpp` (1197 lines, now 1086) finds files by GUID, makes fingerprints, reads and publishes presets.
- The host checks the files of the candidate once more after the plan, as before.

Compared outside of the tree with the C++ from before: 14,900 calls of nine operations on 1400 random projects with moved, changed, deleted
and doubled files, wrong presets and wrong portable forms give the same answers and the same files.

Times before and now with small graphs: save 138 and 98 us, get 79 and 73, check 33 and 37, list 39 and 52, plan 94 and 135, import plan 95 and
152 us. A plan is made when a person asks for one, and it reads all files of the replay.

Not run: the full build with this stage, `nemi_vfx_ops_tests` with it, Windows, macOS.
