# Live edits, parts of scenes and ways through buildings in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Calls: `engine/fledge/exports/live.fdg`.

- Edits of things in a running game (`object_patch.fdg`, `ObjectEdits.h`): what the JSON asks for, checked and turned into numbers.
  `engine/livepatch/ObjectPatch.h` answers for the game and applies nothing by itself, as before.
- Lists of scenes (`scene_manifest.fdg`) and scenes in parts (`scene_cells.fdg`): `engine/scene/fledge/SceneRules.cpp`. Workers, pins and the
  events stay in `SceneStreamingCells.h` until the resources of scenes move.
- Ways through buildings step by step (`building_steps.fdg`) and the buildings that are shown (`building_stream.fdg`):
  `engine/toolkit/fledge/BuildingWays.cpp`.
- Checked, old headers beside the new code in one program: 300,000 random requests of edits; then 7.3 million answers: 400,000 lists of scenes,
  6,600 runs of three parts with 40 frames each, 400,000 ways (57,000 rides), 200,000 plans of up to 30 buildings. 0 differ.
  Pass in hand-made links: `component_patch`, `building_structure_graph_tests`, `building_runtime_tests`, `ecs_scene_load_coordinator_test`,
  `ecs_scene_streaming_cells_test`, `ecs_scene_resource_pipeline_test`, `ecs_static_scene_editor_contract_test`.
- NOT RUN: `livepatch_object` (needs a build of `nemi_actor`), CTest, whole build, other compilers, macOS, web.

Next: `SceneResourceBackend.h`, `SceneCollision*.h`, `PrefabStatic*.h`; `SceneLoadCoordinator.h` and `SceneRuntime.h` wait for the ECS.
