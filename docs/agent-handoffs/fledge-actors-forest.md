# fledge-actors — stage 18: forest

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `forest_wind.fdg` (TerraWeaveWind.h, TerraWeaveWindField.h), `owned_ground.fdg` (VegetationOwnershipCatalog.h), `forest_view.fdg` (TerraWeaveFlora.h and
  the calculations of TerraWeaveForestScene.h). C++ side: engine/world/fledge/ForestView.cpp.
- New: engine/world/TerraWeaveForestPlants.h, what is known of single plants. TerraWeaveForestScene.h keeps loading, jobs, the card and shadows.
- If a list of saplings has several faults, one outside of the ground of the forest is told first now.

Checked on Linux, gcc, with the libraries from before: `tests/fledge/forest_view.cpp` gives the digests of the C++ before in both kinds of numbers;
`terraweave_forest_scene_test`, `terraweave_flora_test`, `terraweave_streaming_test`, `terraweave_horizon_test`, `physis_nature_runtime_test` and
`tests/fledge/horizon_model.cpp` pass. The box around a square was compared with a copy of the old lines on 20,000 random squares.

NOT RUN: `sun_vsm_renderer_casters_gpu`, a full build and the tests of the merged tree (main port thread), WebAssembly, MSVC, macOS, iOS, Android,
`check_feature.py`.

Next: TerraWeaveForestAdapter.h (how trees are drawn), TerraWeaveTerrainRuntime.h, then the rest of `engine/buildings`.
