# fledge-world — stage 4: forests, soil, land, horizon, maps from a seed

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- In Fledge now: the life of forests, dead wood and what it feeds (`forest.fdg`, `dead_wood.fdg`), plants in the ground (`plant_soil.fdg`), grass on ground
  that changes, banks after a flood, digging (`grass_cover.fdg`, `earthworks.fdg`), heights, climate and plants of landscapes (`lattice.fdg`, `land.fdg`,
  `mountains.fdg`, `globe.fdg`), the horizon (`horizon.fdg`), noise and relief of maps from a seed (`map_noise.fdg`, `map_ground.fdg`, `map_shape.fdg`).
  The C++ of these is deleted; the headers in `engine/world` and `engine/game/gen` hold the types, check the settings and call `engine/fledge/Forest.h`,
  `Land.h`, `Horizon.h`, `MapMake.h`.
- Fixed on the way: with a rotated start outside of a narrow map the C++ of the generator read beyond its memory.
- Everything that was slower after the first stages and is not a single small question is now as fast as the C++ or faster, but for two that are 1.05.

Results (Linux container, x64, GCC), on the merge with 60239b37:

- Old against new: 2400 maps, forests, soils, landscapes and horizons are the same to the bit; `tests/fledge/forest.cpp`, `land.cpp`, `horizon.cpp` and
  `map_make.cpp` keep the digests of the C++.
- Build of 769 steps in two parts, with `nemi_tests` and all tests of TerraWeave, NEREID, LIQUA, World Processes and Fledge: no error.
- ctest `terraweave|wind_rig|spatium|^fledge_|nereid|liqua|world_process|physis.*(snow|climate)|heightmap|horizon|landscape`: 234 of 304 passed. Not built:
  62, of SPATIUM and `view_spherical_horizon`. `terraweave_photo_mcp`, `terraweave_meadow_mcp`, `liqua_mcp` need the MCP host, which this build lacks;
  `terraweave_vulkan_forest`, `terraweave_gles3_forest`, `fledge_gfx_vulkan`, `nereid_sea_renderer` need a GPU.
- `nemi_tests gen_` (388 checks, golden maps among them) and `nemi_tests city_` (231493 checks): 0 failed.

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android.

Next: ways, roads and what stands on maps, planets, cities; caves; then buildings, characters, the logic of games.
