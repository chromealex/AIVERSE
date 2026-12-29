# Handoff: the switch from C++ to Fledge, what is free, what holds the rest, in which order

2026-12-29. Branch `claude/project-thread-85kgdi`. This stage only counted and planned: no C++ was deleted, no caller was switched, the engine was not built.
New is `tools/fledge/switch.py`. Written at the merge with the shared branch of 18:15 UTC (`c3bb7459d`).

## Where it stands

`python3 tools/fledge/progress.py`: 31.4 % moved, 54.4 % written. About 226,000 lines of C++ (by its count) are written in Fledge and still stand here, because
other C++ calls them. About 462,000 lines are not written yet.

`python3 tools/fledge/switch.py` (15 s) answers what to do next, after every merge:

- `switch.py free`: C++ that only tests, or nothing, still needs;
- `switch.py blockers 60`: files not in Fledge, by the ready lines they hold; `alone` is what goes as soon as that one file goes;
- `switch.py file PATH`: who holds a file, by which names.

It reads the text of includes and names, it is not a compiler. It can call a file free that is not (operators, names made by macros, code used from CMake or a
script), and it holds a file too long when two files have one name in common. Build before you push a deletion.

What it shows: 7858 lines in 91 files can go; 210805 lines in 1678 files wait. Of the waiting lines about 30,500 have one holder, 20,600 two, and 90,000 more than ten.
So deleting file by file gives little. The rest falls with whole programs: a program that starts in Fledge needs none of its C++.

## Order with the fewest steps

1. **The free list below**, in parts by folder. A part is done when its tests have gone with it (see the rules) and the whole builds.
2. **A match without a picture**: `apps/headless`, then `apps/server`, `apps/netbot`, `apps/battle`. The match is there: `match_setup.begin`, `match_run.step`, computer
   players, rules (`docs/fledge/rule-scripts.md`, `docs/agent-handoffs/fledge-world-rule-scripts.md`), and `tests/fledge/rules/rule_lab.fdg` is already a small
   headless program. To write: the options of `apps/headless/main.cpp` (952 lines) as a Fledge program. The switches that tests and tools use
   (`--checksum-log`, `--record`, `--replay`, `--save`, `--playtest`) come first. Still Lua and in the way: modules of the standard rules in games. This is the
   check for everything after it, because checksums say at once whether a switch is right.
3. **A game from start to picture**: one Fledge program for one template (skirmish), Linux first. What it can stand on: the window (`engine/system/fledge/window_x11.fdg`,
   `window_win32.fdg`, `desktop.fdg`), input (`input_flow`, `input_hands`, `input_names`), devices (`engine/gfx/fledge/vulkan`, `engine/gfx/gl/fledge/opengl`, `gpu.fdg`, `gpu_draw.fdg`),
   the match of step 2, sound (`sound_engine.fdg`), menus (`engine/ui/fledge`). What is missing is the frame of the renderer (step 4) and the view of a game
   (step 5). It need not wait for all of them: ground, models and units first, the other passes as they come.
4. **The renderer**: `Renderer3D.h`, `Renderer3D.cpp`, `Renderer3DModelPass.cpp`, `Renderer3DModelReplay.cpp`, `Renderer3DMainOpaque`, `Renderer3DOpaqueReplay`, rays, shadows and reflections,
   `GeometryScene.cpp`, `Prisma.cpp`. It holds the largest group of ready modules (`engine/render` has 54,700 ready lines; 19,200 of all waiting lines are held by
   `engine/render` alone). STRATA, GI, AO, MACRO and the queue of models are ready below it.
5. **The view of a game**: `engine/view/game` (30,800 lines not written) with `GameView.*`, `GameTerrainRender.cpp`, `GameLook.cpp`, `GamePlanetRender.cpp`; then `apps/client` (19,000),
   `apps/actor`, `apps/place`. With `GameCore.h` they are the last users of the C++ match: then `engine/sim`, `engine/game` and `engine/core/ECS.h` go at once.
6. **Studio and the editor**: `apps/studio-native` (43,700), `apps/editor` (30,200). They hold the documents of maps (`MapDoc.h`) and nearly everything above, so they
   come last, and may be written meanwhile.
7. **What falls by itself at the end**: `engine/data/Json.h`, `engine/fledge/Call.h`, all folders named `fledge` with C++ sides, `exports/`. Do not work on them.

## What holds the rest

Files not in Fledge that alone hold ready lines (second number: their own length). Each is worth its own step.

| Ready lines freed | Own lines | File |
| --- | --- | --- |
| 4410 | 516 | `engine/game/GameCore.h` (goes with the last C++ program that runs a match, steps 2 and 5) |
| 1526 | 2890 | `engine/render/GeometryScene.cpp` |
| 1228 | 1736 | `engine/render/Renderer3D.h` |
| 1120 | 723 | `apps/editor/core/MocapOps.cpp` |
| 1016 | 426 | `engine/fx/SpectraGpuParticles.h` |
| 868 | 419 | `engine/fx/SpectraGpuPoolWorld.h` |
| 691 | 760 | `apps/renderbench/WalkRange.h` |
| 602 | 502 | `engine/nav/MapGrid.h` |
| 499 | 477 | `apps/editor/core/MotionDirectorOps.cpp` |
| 496 | 779 | `engine/world/TerraWeaveCavernsRuntimeFrame.h` |
| 419 | 71 | `engine/render/graph/TextureGraph.h` |
| 340 | 35 | `engine/render/ModelUploads.h` |
| 336 | 216 | `engine/platform/input/EnhancedInputCore.h` |

Cheapest for their size: `TextureGraph.h`, `ModelUploads.h`, `apps/editor/core/MapOps.h` (296 for 11), `engine/game/gen/MapGen.h` (242 for 42), `engine/meta/Service.h` (210 for 38),
`apps/editor/core/TileOps.h` (186 for 24), `apps/editor/core/RoadOps.h` (163 for 9). The headers are short, the work is in who includes them: ask `switch.py file`.

From the main port thread: `roadStripPolygons`, `roadFillPolygon`, `find_room`, `find_room_in`, `nemi_fdg_map_room` and `mapRoom` are to go once the check `cells_inside`/`for_cars`
of the world area is in.

Not written, by folder (lines): `engine/render` 74,700; `apps/studio-native` 43,700; `engine/world` 37,400; `engine/view/game` 30,800; `apps/editor` 30,200; `libraries/include/nemilib` 27,600;
`apps/client` 19,000; `engine/fledge` 15,900 (sides, they fall by themselves); `engine/buildings` 12,300; `demos/anatomy-fps-spas` 11,700; `engine/game` 11,500; `engine/net` 11,000;
`engine/character` 9,800; `apps/renderbench` 9,300; `engine/view` without `game` 8,600; `engine/fx` 7,200; `engine/platform` 7,200; `engine/mechanics` 6,000.

## Rules of the owner that bind a deletion

- "Ничего не удалять" (2026-12-28): an ability that only tests use is not dropped. Before a header goes, its Fledge module must do all it did, GPU version
  too, and have a test of its own (`test` blocks in the module, `tests/fledge/modules/*_test.fdg` or `tests/fledge/kernels`) with sums recorded from the C++. If a C++ test checks more than
  that, move the check first. Not verified for the list below.
- No C++ side that will not stay (2026-12-29): connect programs from the top, in Fledge, and do not wrap ready modules for C++ callers.
- 6.0.0 comes only when all is Fledge. RmlUi, miniaudio and Opus stay in C for 6.0.0; Box3D is rewritten; ImGui goes.
- Every stage has a handoff pushed with it. `docs/fledge-in-engine.md` has the rest: `tools/fledge/land.sh`, the areas, the files in `generated`.

With a file also go its line in `docs/fledge/AREA.md`, its CMake line, its C++ test, and for a side in a folder `fledge` the `@export` functions that only it called.

## Free now by the text

In brackets the lines. 91 files. "Drop the include" means that this file includes it and uses none of its names.

- `apps/editor/fledge/BuildSettings.cpp` (80)
- `apps/editor/fledge/BuildSettings.h` (42); tests: `tests/build/build-size/settings.cpp`, `tests/build/web-exceptions/settings.cpp`, `tests/build/web-shader-warmup/settings.cpp`, `tests/fledge/editor_build_files.cpp`, `tests/webgpu/web_graphics_settings.cpp`; drop the include in `apps/editor/core/Workspace.cpp`
- `apps/studio-native/StudioActorLightingContract.h` (20); tests: `apps/studio-native/tests/StudioActorLightingContractTests.cpp`; drop the include in `apps/studio-native/StudioActorLightingDocument.h`
- `apps/studio-native/StudioBuildingTextureResolver.h` (34)
- `engine/animation/LocomotionPresentation.h` (97); tests: `tests/animation/locomotion_presentation.cpp`, `tests/fledge/figure_bones.cpp`, `tests/fledge/motion.cpp`
- `engine/animation/capture/GpuCapture.h` (270); tests: `tests/render/video_mocap_gpu_fixture.h`
- `engine/animation/capture/GpuPoseImage.h` (69); tests: `tests/render/video_mocap_gpu_fixture.h`
- `engine/animation/director/GpuMotionEval.h` (158); tests: `tests/render/motion_director_gpu_fixture.h`
- `engine/atlas/TextureLibrary.cpp` (85)
- `engine/atlas/TextureLibrary.h` (73); tests: `tests/tests_content.cpp`, `tests/tests_gameplay_kits.cpp`
- `engine/bake/GpuBaker.h` (197); tests: `tests/bake/bake_gpu_fixture.h`
- `engine/bake/GpuMeshDistanceGrid.h` (95); tests: `tests/render/compute_gpu_bake_fixture.h`
- `engine/cloth/Volume.cpp` (77)
- `engine/cloth/Volume.h` (31); tests: `tests/cloth/gpu_parity_fixture.h`, `tests/fledge/volume.cpp`
- `engine/cloth/Xpbd.h` (6)
- `engine/core/Graphs.h` (20); tests: `tests/libraries/nav_path_migration.cpp`, `tests/libraries/tests.cpp`; drop the include in `engine/core/GraphPowerAllocation.h`, `examples/native/libraries/LibraryDemo.cpp`, `libraries/include/nemilib/app/Content.h`, `libraries/include/nemilib/world/EchoEcs.h`
- `engine/destruction/GpuDestructionDebris.h` (86); tests: `tests/render/compute_gpu_destruction_fixture.h`
- `engine/destruction/GpuDestructionLoad.h` (155); tests: `tests/render/compute_gpu_destruction_fixture.h`
- `engine/destruction/GpuDestructionSplit.h` (89); tests: `tests/render/compute_gpu_destruction_fixture.h`
- `engine/destruction/Net.h` (125); tests: `tests/destruction_net_test.cpp`
- `engine/fluid/GpuLiquaFlip.h` (64); tests: `tests/render/compute_gpu_liqua_flip_fixture.h`
- `engine/fluid/GpuLiquaFlood.h` (37); tests: `tests/render/compute_gpu_liqua_flood_fixture.h`
- `engine/fluid/GpuLiquaLattice.h` (77); tests: `tests/render/compute_gpu_liqua_lattice_fixture.h`
- `engine/game/Damage.h` (82); tests: `tests/libraries/RulesBindings.cpp`; drop the include in `engine/game/Combat.cpp`
- `engine/game/ProjectileEvents.h` (15); drop the include in `engine/game/Combat.cpp`, `engine/game/Effects.cpp`, `engine/game/ProjectilePrograms.cpp`
- `engine/game/ProjectileWalls.h` (28); drop the include in `engine/game/ProjectilePrograms.cpp`
- `engine/game/fledge/RulesFields.h` (344); tests: `tests/fledge/rules_files.cpp`; drop the include in `engine/game/fledge/RulesRead.h`
- `engine/gfx/fledge/PageFeedback.cpp` (223)
- `engine/gfx/fledge/PageFeedback.h` (40)
- `engine/grpc/pb/Pb.h` (287)
- `engine/livepatch/LivePatchSettingsAdapter.h` (62); tests: `tests/livepatch/livepatch_session.cpp`
- `engine/markup/MarkupPixelReadback.h` (101)
- `engine/mechanics/AiTreatyPolicy.h` (78); tests: `tests/fledge/mechanics_kit.cpp`; drop the include in `libraries/include/nemilib/BehaviorTreaty.h`
- `engine/mechanics/Diplomacy.h` (113); tests: `tests/fledge/diplomacy.cpp`; drop the include in `libraries/include/nemilib/mechanics/Diplomacy.h`
- `engine/mechanics/EcsOrderedImpactSystems.h` (48); tests: `tests/ecs_hitscan_selection_test.cpp`, `tests/ecs_kinematic_projectile_test.cpp`; drop the include in `engine/game/Combat.cpp`, `engine/game/ProjectilePrograms.cpp`
- `engine/mechanics/EcsSweepQuerySystems.h` (49); drop the include in `engine/mechanics/EcsProjectileSystems.h`
- `engine/mechanics/GpuPolaris.h` (35); tests: `tests/render/polaris_gpu_fixture.h`
- `engine/mechanics/GpuResonance.h` (49); tests: `tests/render/resonance_gpu_fixture.h`
- `engine/mechanics/GpuUmbra.h` (60); tests: `tests/render/umbra_gpu_fixture.h`
- `engine/mechanics/fledge/TreatyOffers.cpp` (13)
- `engine/mechanics/fledge/TreatyOffers.h` (18)
- `engine/net/PlainHttp.cpp` (135)
- `engine/net/PlainHttp.h` (52); tests: `tests/fledge/net.cpp`, `tests/online/online_client_tests.cpp`, `tests/remote_tests.cpp`
- `engine/neural/NeuralImage.cpp` (91)
- `engine/neural/NeuralImage.h` (45); tests: `tests/fledge/neural_files.cpp`, `tests/neural/neural_image_test.cpp`
- `engine/neural/NeuralPolicy.cpp` (137)
- `engine/neural/NeuralPolicy.h` (118); tests: `tests/neural/neural_policy_test.cpp`
- `engine/physis/PhysisFractureDelivery.h` (79); drop the include in `engine/physis/PhysisIntegration.h`
- `engine/physis/PhysisSnowNativeLoad.h` (37); tests: `tests/fledge/reacts.cpp`, `tests/physis_snow_native_policy_test.cpp`
- `engine/render/GiPresentationPolicy.h` (12); tests: `tests/render/lighting_gles_admission.cpp`
- `engine/render/LumaCpuAlphaDrawCapture.h` (165); tests: `tests/render/rt_deform_visibility_caster.cpp`
- `engine/render/LumaRtDeformCasterSource.h` (49); tests: `tests/render/rt_deform_visibility_caster.cpp`
- `engine/render/LumaWeaveHybridAoAlphaGather.h` (11); drop the include in `engine/render/LumaWeaveHybridAoRegionalOwner.h`
- `engine/render/LumaWeaveHybridEvidenceConvert.h` (18); drop the include in `engine/render/LumaWeaveHybridAoReceivers.h`
- `engine/render/LumaWeaveHybridEvidenceFusion.h` (21); drop the include in `engine/render/LumaWeaveHybridTraceFrame.h`
- `engine/render/LumaWeaveHybridLightingResolver.h` (16); drop the include in `engine/render/LumaWeaveHybridLightingDispatch.h`
- `engine/render/LumaWeaveHybridSdfGpuVolumeTrace.h` (21)
- `engine/render/LumaWeaveHybridSdfLightingResolve.h` (22)
- `engine/render/LumaWeaveLegacyBridge.h` (63); tests: `tests/render/lighting_luma_mobile_fallback.cpp`
- `engine/render/MacroReliefVisibility.h` (8); drop the include in `engine/render/MacroAnalytic.h`, `engine/render/MacroReliefRay.h`
- `engine/render/MacroSnowpackBridge.h` (22); tests: `tests/physis_planet_snowpack_test.cpp`, `tests/physis_snowpack_test.cpp`
- `engine/render/MacroTileComposition.h` (43); tests: `tests/render/macro_screen.cpp`; drop the include in `engine/render/MacroGpuScreen.h`
- `engine/render/MacroVirtualPoints.cpp` (54)
- `engine/render/MacroVirtualPoints.h` (57); tests: `tests/fledge/macro_detail.cpp`, `tests/render/macro_virtual_points.cpp`
- `engine/render/StrataRendererPreview.cpp` (127)
- `engine/render/StrataRendererPreview.h` (26); tests: `tests/render/strata_render_routing.cpp`
- `engine/scene/PrefabStaticAuthoring.h` (93); tests: `tests/ecs_static_scene_editor_contract_test.cpp`
- `engine/scene/PrefabStaticDomainRegistry.h` (193); tests: `tests/ecs_static_scene_multidomain_test.cpp`
- `engine/scene/PrefabStaticInspector.h` (131); tests: `tests/ecs_static_scene_editor_contract_test.cpp`
- `engine/scene/PrefabStaticSceneBinding.h` (112); tests: `tests/ecs_static_scene_integration_test.cpp`
- `engine/scene/SceneCollisionBridge.h` (142); tests: `tests/ecs_scene_collision_bridge_test.cpp`
- `engine/scene/SceneCollisionPersistence.h` (43); tests: `tests/ecs_scene_collision_bridge_test.cpp`
- `engine/scene/SceneResourcePipeline.h` (161); tests: `tests/ecs_scene_resource_pipeline_test.cpp`
- `engine/scene/SimulationHost.h` (118); tests: `tests/ecs_multiworld_test.cpp`
- `engine/sim/PrefabStaticCatalog.h` (165); tests: `tests/ecs_prefab_static_catalog_test.cpp`
- `engine/sim/SharedStaticComponents.h` (360); tests: `tests/ecs_shared_static_bench.cpp`, `tests/ecs_shared_static_rss_bench.cpp`
- `engine/sim/SharedStaticPersistence.h` (33); tests: `tests/ecs_shared_static_components_test.cpp`
- `engine/spatial/DenseCellLists.h` (64); tests: `tests/libraries/spatium_migrations.cpp`; drop the include in `engine/game/Avoidance.cpp`
- `engine/spatial/GpuCubeSphere.h` (37); tests: `tests/render/spatium_gpu48_fixture.h`, `tests/render/spatium_gpu49_fixture.h`
- `engine/spatial/GpuGeodesicSphere.h` (42); tests: `tests/render/spatium_gpu49_fixture.h`
- `engine/toolkit/BridgeGenerator.h` (9); tests: `tests/fledge/houses.cpp`, `tests/libraries/bridge_generator_tests.cpp`; drop the include in `apps/editor/core/BuildingBridgeOps.cpp`, `apps/studio-native/StudioBuildingGeneration.h`, `engine/buildings/BridgeWater.h`, `engine/buildings/BridgeWorldIntegration.h`, `engine/roads/RoadBridgeAdapter.h`, `engine/toolkit/fledge/HouseRows.h`, `tools/buildings/building_style_export.cpp`
- `engine/world/PhysisNatureFallHost.h` (104); tests: `tests/fledge/nature_places.cpp`, `tests/physis_nature_fall_host_test.cpp`
- `engine/world/PhysisTerraWeaveFallBridge.h` (475); tests: `tests/physis_terraweave_fall_bridge_test.cpp`
- `engine/world/fledge/NatureFalls.cpp` (133)
- `libraries/include/nemilib/mechanics/EcsImpactQueueSystems.h` (157); tests: `tests/ecs_cross_host_impact_queue_test.cpp`
- `tools/nemibuild/fledge/BrandFiles.cpp` (27)
- `tools/nemibuild/fledge/BrandFiles.h` (18); tests: `tests/fledge/brand_files.cpp`, `tests/tests_view.cpp`
- `tools/nemibuild/fledge/BuildModules.cpp` (86)
- `tools/nemibuild/fledge/BuildModules.h` (49); tests: `tests/fledge/editor_build_modules.cpp`
- `tools/nemibuild/fledge/PluginFiles.cpp` (27)
- `tools/nemibuild/fledge/PluginFiles.h` (18); tests: `tests/fledge/build_plugins.cpp`, `tests/notices/plugin_test.cpp`

## Run

`FLEDGE=... python3 tools/fledge/run.py tests/fledge/rules/rule_lab.fdg RULES MAP 1 10 lab` with the rules and `maps/valley.json` of `tests/checksums/games/lua_lab`, compiler
daf7494932, Linux x64: the match runs 200 steps in Fledge alone and writes its checksums, the last `200 d26e09df573458e6`. Not compared with the C++ again here.

## Not run

No build of the engine, no `ctest`, no `check_feature.py`, no comparison of any module; the list above is a reading of the text only.

## Next

Step 1 by folder with a build after each, step 2 at the same time: it needs none of step 1.
