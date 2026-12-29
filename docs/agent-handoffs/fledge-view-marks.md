# fledge-view, stage 18: marks on the ground

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/view_marks.fdg`, `view_orb_marks.fdg`, `view_ways.fdg`, exports in `exports/view_marks.fdg`; the C++ side is `engine/view/fledge/ViewMarks.cpp`.
- `GameGroundFx.cpp` and `GamePlanetGroundFx.cpp` only keep memory, meshes and the order of a frame. What has to be made again is a byte for each piece.
- `uploadMesh` in `MeshBuilder.h` and `NativeMeshBatch::stage` take rows of points and corners, so that nothing is copied into a `MeshBuilder` first.
- Still C++ there: reading of the looks from `terrain` (`parseLook`), the shadow receipts, the transaction of a frame.

Not run at this commit: the full build and its tests, Metal, a phone. Measurements: docs/fledge/view.md.

Next: the other effects of planets, plants, shores and water of the view.
