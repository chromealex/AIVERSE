# Light from walls on the graphics card in Fledge

- `engine/fledge/gi_card.fdg` with `exports/light_card.fdg` and `engine/render/fledge/GiCard.cpp`: all of `GiGpuSmallScene.h`, `GiGpuPagedCasterPacket.h`.
- Not connected yet, called only by their tests: the grids around a camera (`gi_card.fdg`: cascade, wide, steps, covered, good) and `caster_refit.fdg`.
- Compared with the C++ of 71045111d8: `tests/fledge/light_card.cpp` (37747 calls, the same sum), and by a program outside the tree 200000 grids and 60000
  batches of casters (34219 good, 25781 refused): the same calls and answers. The eleven tests of `tests/render` for these headers pass.
- Next: what `GiMainGpuBridge.h`, `GiGpuCasterRefitMetal.h` and `GiGpuClusterCasterBatch.h` keep from frame to frame, in Fledge for Fledge.
