# fledge-world — stage 8: meadows, brushes, fire and wind for a picture, pages of buildings

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- `meadow.fdg`: kinds of grass, tufts, places of blades (`TerraWeaveGrassSpecies.h`). `placeMeadowBlades` places all blades of a patch in one call.
- `ground_brush.fdg`: dabs, paint, stamps and strewn things (`TerrainBrush.h`, `TerrainScatter.h`). The shader `terrain_brush.fdg` stays its twin.
- `nature_view.fdg`, `nature_cues.fdg`, `nature_looks.fdg`: fields, flames, scars, effects and sounds of fire, wind and tornadoes
  (`PhysisNaturePresentation.h`, `PhysisNatureCues.h`, `PhysisTornadoCues.h`). Reading the ECS world stays in the header until the ECS moves.
  `NaturePresentationFrame` has one list `cells` instead of eight lists; the built-in looks are `std::string` now.
- `building_pages.fdg`: one picture for a whole building, triangles by room (`BuildingTextureAtlas.h`, `BuildingVisualGroups.h`).
- Digests of old and new are equal on random input: `tests/fledge/{meadow,ground_brush,nature_cues,building_pages}.cpp`.

Results (cloud, Linux, GCC 13, `-O3`): 63 of 63 test programs that touch these parts pass (five of them through `ctest`, they need arguments);
`nemi_tests` 280963 checks, 0 failed; `nemi_editor_core` and `nemi_client` build. `nemi_compute_gpu_gles` and `nemi_compute_gpu_vulkan` do not
compile since the stage of caves (`gpuCaveCompact` lost its version for any field); the next stage brings it back.

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android, a graphics card, the float mode of the new parts, `renderbench`,
`check_feature.py`.

Next: the rest of `engine/character/vivid` (import, DNA, wardrobe, LOD, walk preview), water and shores of `engine/world`, the logic of games.
