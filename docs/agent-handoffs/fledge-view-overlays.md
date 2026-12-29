# fledge-view, stages 22 and 23: elements that help a player

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/overlay_look.fdg`, `overlay_texts.fdg`, `exports/view_overlays.fdg`, `engine/view/fledge/OverlayFile.cpp` (was `GameOverlayData.cpp`).
- `GameOverlayData.h`: rows of Fledge field by field; whole numbers stand where it had `bool`; `parseOverlayColor` is no longer public, nobody
  outside of the file used it.
- Compared with the old C++ on 27000 random pairs of lists: docs/fledge/view.md has the result and the times.

- Stage 23: `overlay_draw.fdg`, `exports/view_overlay_shapes.fdg`, `engine/view/game/fledge/OverlayShapes.{h,cpp}`: shapes, screen, plan, cells. 11500 random scenes
  equal in every bit. `GameOverlaysDraw.cpp` keeps the GPU buffers, ImGui, fonts and what needs the simulation.

Not run at this commit: the full build and its tests, Metal, a phone.

Next: conditions, events and texts of `GameOverlays.cpp`.
