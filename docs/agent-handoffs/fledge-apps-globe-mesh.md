# Fledge, apps: stage 63, the mesh of a planet in Studio

- `apps/editor/fledge/globe_mesh.fdg` makes the mesh of a planet: from the document, and from the heights that a running game sends, where some
  squares have all their corners and meet the others in straight lines.
- `StudioPlanetPreview.h` and `StudioPlanetLiveTerrain.h` still read the documents, choose the colours of a look and ask
  `spatial::CubeSphere` for directions. Each corner of the grid is asked once; before it was once for each of its four squares.

Compared outside of the tree with the C++ from before: 160 random planets, with and without fine heights and looks, and their running games
with all faces and single ones, give the same corners, numbers, extents and texture places, bit for bit. Times in microseconds before and now:
128 by 128 squares on a face 33800 and 12800, 64 by 64 7200 and 3000, 8 by 8 106 and 51; a running game 950 and 332.

Slower: one height at a place (`globeHeight`) takes 24 ns, before 10 ns. It is the price of a call into Fledge; PR 87 of chromealex/fledge
makes such calls lighter.

`tests/fledge/globe_mesh.cpp` has a digest of 40 planets.

Not run: the full build, the Studio application, Windows, macOS.
