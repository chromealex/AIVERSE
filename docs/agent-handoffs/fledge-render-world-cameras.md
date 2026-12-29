# Cameras of a world, walks as clips and still surfaces in Fledge

- New in `engine/fledge`: `world_cameras.fdg` (cameras and rigs of entities, the camera of the screen), `walk_clips.fdg` (a captured motion, a loop, a walk by rule as clips;
  their quality; held feet), `surface_history.fdg` (whether still surfaces are those of the last frame). They replace 11 files, listed under "Ready, waits for its
  callers" of docs/fledge/render.md; the C++ stays until its callers move.
- Compared with the C++ of 71045111d8 by a program outside the tree: 6300 random games of cameras and 520 random figures, all numbers the same (counts in "Cameras in
  detail"). `surface_history.fdg` has the cases of the old test in its own tests. Module tests pass: 31, 18, 2.
- Not measured: speed. Not built: the whole engine after this stage.
- Next: OpenGL ES programs built by threads, then `ModelCards`, `ModelMerge`, `ModelFiles`, `TreeModel`, `WindRig`.
