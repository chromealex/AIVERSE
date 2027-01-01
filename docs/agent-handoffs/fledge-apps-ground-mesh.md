# Fledge, apps: stage 62, the mesh of the ground in Studio

- `apps/editor/fledge/ground_mesh.fdg` makes the mesh that Studio shows for a flat map: colours by letter, two triangles for a square, and the
  squares where shafts of caves come out. It decides which shafts open (inside of the map, reaching the ground, not closed by a filled ball).
  Holes are cut by `engine/fledge/cave_hole.fdg`, used in place through links, as in the game.
- `apps/studio-native/StudioTerrainGeometry.h` only reads the document and hands heights over; the triangles of a planet's chart are made there too.
- `render::MeshBuilder::grow` gives room at the end of a mesh, so that nothing is copied.
- A part of the ground that cannot be cut now leaves the whole ground with the reason, as other errors did; before it was an exception.
- Borders of regions read the corners directly: up to 15 % faster.

Compared outside of the tree with the C++ from before: 1500 random maps with 6362 shafts, also finer grids and too few cells, give the same
corners, numbers, counts and reasons, bit for bit. Times in microseconds before and now: 16 by 16 squares 25 and 4, 64 by 64 406 and 56, 256
by 256 12259 and 1146, with eight holes 14695 and 1599. Borders of a map of 256 by 256: 2390 and 1370, 395 and 244, 857 and 897, 1211 and 473.

`tests/fledge/ground.cpp` has a digest of 60 meshes and the counts of holes.

Not run: the full build, the Studio application, Windows, macOS.

Next: `StudioPlanetPreview.h` and `StudioPlanetLiveTerrain.h` still make their meshes in C++.
