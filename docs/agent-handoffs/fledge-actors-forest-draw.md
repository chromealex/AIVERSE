# fledge-actors — stage 19: how trees are drawn

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `forest_draw.fdg`: the numbers of TerraWeaveForestAdapter.h. `wind_sway.fdg`: those of TerraWeaveVertexWind.h and WindRigShader.h. C++ side:
  engine/render/fledge/ForestDraw.cpp, header engine/render/TerraWeaveForestDraw.h (the forest near the horizon can use it without the whole adapter).
- TerraWeaveForestAdapter.h keeps models, materials, upload, proofs of the shadows and the calls of the renderer.
- Repaired before (029a79350): stage 17 had written its test over `tests/fledge/ground.cpp` of the Studio. That one is back, ours is `ground_tiles.cpp`.

Checked on Linux, gcc, with the libraries from before: `tests/fledge/forest_draw.cpp` gives the digests of the C++ before in both kinds of numbers;
`terraweave_model_test`, `wind_rig_test`, `terraweave_forest_scene_test`, `terraweave_horizon_test`, `tests/fledge/wind_rig.cpp` and
`tests/fledge/horizon_model.cpp` pass. Roots, the place of the eye and the reach of a kind of tree were compared with a copy of the old lines on 200,000
random ones.

NOT RUN: a full configuration and build and the tests of the merged tree (main port thread), `sun_vsm_renderer_casters_gpu`,
`terraweave_linux_forest_backends`, `terraweave_metal_forest`, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: the calculations of TerraWeaveTerrainRuntime.h, then the rest of `engine/buildings`.
