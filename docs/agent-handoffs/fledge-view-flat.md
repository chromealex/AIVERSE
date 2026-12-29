# fledge-view, stage 54: drawing over the picture of a game without ImGui

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- The owner wants ImGui out of the engine before 6.0.0 (2026-12-29). Commit bbb796eb2: `flat_draw.fdg`, `exports/view_flat.fdg`, `engine/render/FlatDraw.h`.
- Overlays of games and grids, the race, controls for fingers, the loading screen, the pointer of a gamepad, voxel and `apps/place` use it.
- Pictures differ from ImGui by 0.0003 to 0.0007 of full brightness, texts have the same size. 150 calls take 112 us instead of 17: to do.
- A failure on the way: each array or text that an operation of an object with state takes left 16 bytes per call. Operations take an address and a
  count now, in `ui_paint.fdg` and `ui_letters.fdg` too; the rule is in docs/fledge-in-engine.md. 46,000 frames keep the process at one size.

Checked here: the comparison above, own tests of the modules, syntax of the C++ that uses them. Not run at this commit: the full build and its tests, Metal, a phone.

Next: windows with buttons and fields (fledge-view-windows.md).
