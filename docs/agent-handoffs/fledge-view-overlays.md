# fledge-view, stage 22: elements that help a player

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/overlay_look.fdg`, `overlay_texts.fdg`, `exports/view_overlays.fdg`, `engine/view/fledge/OverlayFile.cpp` (was `GameOverlayData.cpp`).
- `GameOverlayData.h`: rows of Fledge field by field; whole numbers stand where it had `bool`; `parseOverlayColor` is no longer public, nobody
  outside of the file used it.
- Compared with the old C++ on 27000 random pairs of lists: docs/fledge/view.md has the result and the times.

Not run at this commit: the full build and its tests, Metal, a phone.

Next: what `GameOverlays.cpp` and `GameOverlaysDraw.cpp` do with the definitions.
