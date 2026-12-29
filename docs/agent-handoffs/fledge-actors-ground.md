# fledge-actors — stage 17: tiles of a large ground

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `ground_stream.fdg` (TerraWeaveStreaming.h), `sparse_ground.fdg` (TerraWeaveSparseTerrainAuthoring.h), `authored_ground.fdg`
  (TerraWeaveWorldHeightSource.h), `snow_cover.fdg` (engine/render/TerraWeaveSnowVisualPolicy.h). C++ sides: engine/world/fledge/Ground.cpp and
  TerrainPatch.cpp, engine/render/fledge/SnowCover.cpp. The classes keep their maps of tiles; what they work out is in Fledge.

Checked on Linux, gcc, with the libraries from before: `tests/fledge/ground_tiles.cpp` gives the digests of the C++ before in both kinds of numbers;
`terraweave_streaming_test`, `terraweave_sparse_authoring_lod_test`, `terraweave_horizon_test`, `physis_snow_native_policy_test`, `spatium_terraweave` and
`tests/fledge/horizon.cpp` pass.

NOT RUN: a full build and the tests of the merged tree (main port thread), WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: TerraWeaveForestScene.h, TerraWeaveTerrainRuntime.h, then the rest of `engine/buildings`.
