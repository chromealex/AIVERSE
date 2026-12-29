# fledge-world — stage 9: banks, rings and currents of water, snow and tiles of ground

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- `slopes.fdg`, `zones.fdg`: ground that slides and banks that wear off (`TerraWeaveSlopeFailure.h`, `TerraWeaveErosionZones.h`,
  `TerraWeaveNereidErosionBridge.h`). `ErosionZones` has `mark(places, out)` for many places at once.
- `key_spans.fdg`, `ripples.fdg`: rings on drawn water and which of them a tile needs (`NereidRipples.h`, `NereidRippleIndex.h`,
  `NereidRippleGpuSelection.h`). `engine/spatial/KeyedIntervalIndex.h` had no other user and is gone; `key_spans.fdg` is what it did.
- `flow_map.fdg`: maps of the current (`NereidFlowMap.h`).
- `snow_grid.fdg`, `snow_ground.fdg`: fine tiles between coarse ones, snow of cells and its tracks (`TerraWeaveSnow*.h`). Tracks and marked tiles are ordered
  lists instead of `std::map`.
- `terrain_patch.fdg`: heights and triangles of a tile (`TerraWeaveTerrainPatch.h`); the triangles are part of the state of the simulation.
- `gpuCaveCompact` takes any field again (`nemi_fdg_cave_edges_by`), so the surface of volumes on the graphics card (`GpuVolumeMesh.h`) is back.
- Digests of old and new are equal on random input: `tests/fledge/{water_banks,snow_ground}.cpp`.

RESULTS

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android, a real graphics card, the float mode of the new parts, `renderbench`,
`check_feature.py`.

Next: the rest of `engine/character/vivid`, the logic of games. The snow of planets and the rest of `engine/world` belong to the main port thread.
