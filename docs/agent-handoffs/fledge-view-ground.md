# fledge-view, stage 16: the ground of a map

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/view_ground.fdg`, `view_ground_fine.fdg`, `view_water.fdg`, `view_cells.fdg`; the C++ side is `engine/view/fledge/ViewGround.cpp`.
- `GameTerrainRender.cpp`, `GameTerrainDetail.cpp` and `GameTerrainDetailMesh.cpp` keep the drawing and give their arrays to it.
- `engine/compute/shaders/smooth_noise.fdg` is one noise for the shader `terrain_brush.fdg` and for the processor (a link in `engine/fledge`).
  The port of `engine/world/TerrainBrush.h` can take it too.

Not run at this commit: the full build and its tests, Clang, Metal, a phone. Measurements: docs/fledge/view.md.

Next: `GameTerrainSurface.h` and `DetailSurface::at` with the game code that asks them; the editor's `apps/editor/fledge/ground.fdg` can share `view_ground.fdg`.
