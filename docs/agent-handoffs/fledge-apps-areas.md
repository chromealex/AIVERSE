# Fledge, apps: stage 59, dragged areas

- `apps/editor/fledge/area_edit.fdg`: dragging the centre or an edge of an EVOLVE area, scaling a group around a pivot, snapping to edges of
  neighbours, what a handle says for a place of the mouse, the points nearest to the mouse. C++ side: `apps/editor/fledge/AreaEdit.{h,cpp}`.
- `StudioWorldProcessesEditing.h` (479 to 336 lines) and the operations of `StudioSession.cpp` call the same functions, so the preview and the
  committed edit cannot differ. Regions of planets (`StudioPlanetRegionEditing.h`) use the same dragging. `libraries/include/nemilib/world/EvolveAreaScaleMath.h` is gone; it had no other users.
- Test `tests/fledge/area_edit.cpp`; the stage before got its own, `tests/fledge/map_check.cpp`.

Compared outside of the tree with the header from before, 24000 questions for each of eight functions: no differences except one that is
meant: while a group is resized along one axis, the drawn place along the other axis is now rounded to centimetres (0.5 cm at most), as the
committed edit does. Times in us before and now: preview 1.15 and 0.97, snapping 0.48 and 0.53, group 0.68 and 0.62, scale of a group 2.7 and
3.5 (it now checks all members before it refuses), handle under the mouse 1.15 and 1.23, nearest object 0.29 and 0.44. Each runs at most once
for each move of the mouse.

`StudioSession.cpp` and `StudioHost.cpp` pass a syntax check. Not run: the full build, CTest, Studio, Windows, macOS.
