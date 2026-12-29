# Handoff: checks of the repository know the code in Fledge

2026-12-29, lands in `claude/project-thread-85kgdi` in the commit that brings this file.

## Done

- `tools/skills/audit.py` looks for operations of MCP in every module of `apps/`, not only in `*_ops.fdg`, and takes the last field of a line without a
  comma. It gave 137 false errors.
- The skills of World Processes and EVOLVE name `scene_marks.fdg` and `process_drag.fdg` instead of two deleted headers.
- `tools/numeric/numeric_mode_debt.json` has the six new C++ sides that pass Q16 to Fledge (MatchCrossing, MatchSession, AoFrames, AoTrees,
  BuildingBoxes, WaterScene). They go when their callers are Fledge.

## Results

- `audit.py --strict`: 0 errors. `check_numeric_mode.py`, `catalog_test.py`, `audit_test.py`, `layers_subsystems_test.py`: pass.
- These were `numeric_mode_debt`, `skill_audit`, `skill_routing`, `engine_layers` among the 14 tests that failed in the cloud.

## Open

- `skill_library_isolation` needs a build with CMake, was not run again.
- nemi_net_tests, fledge_voice_net, polaris_pairs, fledge_match_config, fledge_match_people, fledge_forest_draw, fledge_ground_tasks,
  fledge_model_shapes, library_anatomy_damage: still to be looked at, in the next full build.
