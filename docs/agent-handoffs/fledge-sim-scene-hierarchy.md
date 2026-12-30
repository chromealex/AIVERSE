# Opt-in scene hierarchy in a Fledge match

Implementation 45a0f5dcd0.

Compared against `cb37e53e12` on `codex/nemi-dec29-port`. The two hierarchy headers still have C++ callers. Ready lists the Fledge replacements without deleting them.

- `engine/sim/SceneHierarchy.h` and `engine/sim/fledge/SceneTree.cpp` already use `scene_tree.fdg` for their actual math, linkage, cycle policy and dirty traversal. `game/scene_hierarchy.fdg` now supplies the ECS adapter. Generation checks, row movement, invalidation, detach, rebuild, missing world rows and traversal counters follow those calls. The shared scene loader can pass its prefab transform through `adapter` and uses identity when none was provided.
- `SceneHierarchySystem.h` maps to opt-in `install` on the same match world after setup. It registers a structural hierarchy system at the caller's position and refreshes the tree immediately and on restore. Moments keep local values, links and derived row ownership. Derived numbers are rebuilt. Binary save registration and hashing remain the project module's responsibility, just as installing the native system adds no archive schema. No general scene is created in standard headless games.
- The C++ example in `tests/ecs_scene_hierarchy_simulation_test.cpp` yields world X 12, 22, 12 after rollback, then zero updates at the next step. The new tests assert those results and affine translation, declarations, copy-on-write, invalid cycles, missing derived rows, generation reuse and additive scene unload. The final `Scene hierarchy` filter in `tests/fledge/modules/scene_hierarchy_test.fdg` passed 4/4 fixed and 4/4 float with the interpreter. No native build, full suite or project binary archive test was run.
- `SimulationStepTiming.h` provides a nested thread-local sink to StudioHost. Headless already measures tick samples directly. `CameraSceneAsset.h` is an explicit authoring loader through CameraProjectLoader. Neither header is consumed by stock headless, and neither is marked Ready here.

Next run the full integration gate and cover the authoring loader and Studio timing scope with their respective clients.
