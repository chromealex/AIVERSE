# fledge-apps, stage 7: the ground of a map in Studio

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-base64.md, target `6.0.0`.

- `apps/editor/fledge/ground.fdg` behind `apps/editor/fledge/Ground.h`: height of a corner, of a point and of the drawn mesh, borders of
  regions, the grid with the top of models used as ground. `StudioTerrainGeometry.h`, `StudioRegionBorders.h` and
  `TerrainTileSurface.h` keep `MapData`, the camera and the models.
- The mesh of the ground stays in C++: it needs the cuts of caves (`engine/world`). It asks each corner once now.
- `groundCorner`, `groundHeight`, `drawnGroundHeight` and `topHeight` cost about 30 ns a call: ask for a corner once in a loop.

Results (Linux container, GCC, -O2), the C++ before and Fledge with the same input: 270000 heights, 6000 sets of borders, 120000 heights
of tops and 200 meshes are equal bit for bit, with NaN and infinite positions among them. `fledge test` 3 of 3. `tests/fledge/ground.cpp`,
compiled by hand, passes.

NOT RUN: CTest `fledge_ground` and `studio_terrain_geometry`, Studio itself, a build in float mode, WebAssembly, MSVC, macOS, iOS, Android.
