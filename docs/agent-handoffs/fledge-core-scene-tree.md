# Handoff: the hierarchy of a scene, pools of the World

2026-12-29, landed in `claude/project-thread-85kgdi`: 5fac54564e, df1d585021. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `scene_tree.fdg` says what hangs on what and where it stands; `ecs.fdg` with `engine/core/Columns.h` lets systems in Fledge take whole columns.
- A pool of the World is one array even while snapshots share its pages.

## Results

- The numbers are the same to the bit in both number modes. 100,000 entities, C++ / Fledge, ms: built 98 / 58, everything placed 23.6 / 24.2, 1000 moved 2.5 / 0.8.
- Slower: a world of 100,000 entities that all change between two snapshots takes 2.0 ms instead of 1.5.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `ecs_scene_hierarchy_simulation_test`, `ecs_scene_hierarchy_test`, `fledge_scene_tree`.

## Not run, open

- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- Worlds in Fledge alone: `ecs_world.fdg`, thread of the game logic.
