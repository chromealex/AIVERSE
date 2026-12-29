# fledge-actors — stage 25: papers of a world, its forest, horizon and meadows

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `world_papers.fdg`: files of a world, walls and ground of a piece, trees, forest, clearings, horizon. C++ side: engine/world/fledge/WorldFiles.cpp,
  WorldPapers.h and .cpp, Papers.h. TerraWeaveForestManifest.h and TerraWeaveHorizonManifest.h only build the scenes from what was read.
- `meadow_papers.fdg`: meadows and kinds of grass. C++ side: engine/world/fledge/Meadow.cpp.

Checked on Linux, gcc, with the libraries from before: `tests/fledge/world_papers.cpp` gives the digests of the C++ before, values and complaints, in both
kinds of numbers. 2000 forests were compared with fixed point and with the drawing of far trees left out of both programs, as it takes most of the time;
the test itself builds 8. `terraweave_forest_scene_test`, `terraweave_grass_meadow_test`, `meadow` and `tests/world/streaming.cpp` pass.
`tests/world/async.cpp` passes up to its part "simulation"; from there the program linked by hand from old libraries crashes, with the old code too, so
the rest of it was not checked.

NOT RUN: a full configuration and build and the tests of the merged tree (main port thread), Studio, WebAssembly, MSVC, macOS, iOS, Android,
`check_feature.py`.

Next: small decisions in `engine/actor`, written for callers in Fledge (user's rule of 2026-12-29: no work on joints with C++ that will not stay).
