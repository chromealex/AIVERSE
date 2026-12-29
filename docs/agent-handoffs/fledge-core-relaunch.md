# Handoff: a paused game that goes on in a new build

2026-12-29, landed in `claude/project-thread-85kgdi`: 694f7f4288. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `engine/fledge/relaunch.fdg` writes and reads the bundle and compares two builds; `engine/livepatch/Relaunch.cpp` runs the simulation.

## Results

- No separate comparison with the old code is recorded for this stage.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `livepatch_asset`, `livepatch_component`, `livepatch_effect`, `livepatch_entity_effects`, `livepatch_hot`, `livepatch_logic`, `livepatch_look`, `livepatch_lua_twin`, `livepatch_material`, `livepatch_native`, `livepatch_object`, `livepatch_pack_sound_gen`, `livepatch_relaunch`, `livepatch_session`, `livepatch_sound_gen`, `livepatch_terrain`, `livepatch_types`, `livepatch_ui`.

## Not run, open

- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- `Relaunch.*` goes with `engine/sim` (thread of the game logic).
