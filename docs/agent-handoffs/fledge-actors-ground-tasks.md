# fledge-actors — stage 20: what a large ground has to do

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `ground_tasks.fdg`: the calculations of TerraWeaveTerrainRuntime.h. C++ side: engine/world/fledge/TerrainTasks.cpp, header
  engine/world/TerraWeaveTerrainTasks.h. The class keeps the tiles, the card, collisions, ways and the order in which they are published.
- IDs for all tiles with fine snow are asked first and checked together, before that one after the other. Which refusal is told is the same.

Checked on Linux, gcc, with the libraries from before: `tests/fledge/ground_tasks.cpp` gives the digests of the C++ before in both kinds of numbers;
`terraweave_review_fixes_test` (it uses the class) and `terraweave_streaming_test` pass.

NOT RUN: a full configuration and build and the tests of the merged tree (main port thread), `sun_vsm_renderer_casters_gpu`, WebAssembly, MSVC, macOS,
iOS, Android, `check_feature.py`.

Next: the rest of `engine/buildings` that does not need the World of entities.
