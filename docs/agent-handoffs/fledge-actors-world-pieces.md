# fledge-actors — stage 24: pieces of a world, bridges in rivers, news about doors

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `world_tiles.fdg`: areas, ground, models and boxes of the pieces WorldScene.cpp loads. C++ side: engine/world/fledge/WorldTiles.h and .cpp.
- `bridge_water.fdg`: piers and floats of a bridge in the water, looking at a river, the bridge that fits it (BridgeWorldIntegration.h).
- `leaf_news.fdg`: what happened to a door or roof in one tick (BuildingModuleTypes.h). C++ side of both: engine/buildings/BridgeWater.h,
  engine/buildings/fledge/BridgeWater.cpp.
- Fixed: WorldScene refused every piece of a world with a model that has no `.batching.json` or `.wind.json` next to it, as only `.lmuv` and `.clips.json`
  counted as files that may be missing. `main` has the same fault. The test loads such a world.

Checked on Linux, gcc, with the libraries from before: `tests/fledge/world_pieces.cpp` gives the digests of the C++ before in both kinds of numbers.
`examples/world/streamed` and a small world with a forest and clearings send the same bytes to a graphics device that only notes them, old and new (the
old code with the fault above fixed). `bridge_world_integration_tests`, `building_runtime_tests` and `building_modules_test` pass.

NOT RUN: a full configuration and build and the tests of the merged tree (main port thread), frames on a real graphics card, WebAssembly, MSVC, macOS,
iOS, Android, `check_feature.py`.

Next: small decisions in `engine/actor`, then the next free part.
