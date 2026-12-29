# fledge-world — stage 3: water

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- In Fledge now: what NEREID computes for the simulation (`water.fdg`, `flood.fdg`, `shore.fdg`, `water_cells.fdg`) and the meshes of its surface
  (`water_sheet.fdg`). The C++ of these is deleted; the headers in `engine/world/nereid` hold the types, check the settings and call `engine/fledge/Water.h`
  and `WaterSheet.h`. ECS systems, `NereidRipples.h`, `NereidFlowMap.h` and the scene (`NereidWaterScene.h`) are still C++.
- `NereidPlanetSedimentTransport.h` of `libraries` takes its one shared formula from `shore.fdg`.
- `sphereWaveOffset` is gone; `sampleWaterSphere` gives the wave. `tests/ecs_nereid_sphere_water_test.cpp` uses that.

Results (Linux container, x64, GCC), on the merge with c08088a7:

- Old against new on random water: every number of the simulation is the same to the bit; `tests/fledge/water.cpp` keeps the digests.
- Build of 686 steps with all tests of TerraWeave, NEREID, LIQUA, World Processes and Fledge of this area: no error.
- ctest `terraweave|wind_rig|spatium_terraweave|^fledge_|nereid|liqua|world_process|physis.*(snow|climate)`: 196 of 213 passed. 11 tests of other areas
  were not built then; see below. `terraweave_photo_mcp`, `terraweave_meadow_mcp`, `liqua_mcp` need the MCP host, which this build lacks.
  `terraweave_vulkan_forest`, `terraweave_gles3_forest`, `liqua_render_vulkan` need a GPU, two more are skipped for the same reason.
- The 11 tests of other areas were built after that and passed.

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android.

Next: the life of forests, soil and landscapes, then the horizon, caverns, maps, buildings, characters, the logic of games.
