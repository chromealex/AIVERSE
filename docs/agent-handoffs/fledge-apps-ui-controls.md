# Fledge, apps: stage 60, single controls of a UI kit

- `apps/editor/fledge/ui_controls.fdg` makes frames, buttons, check marks, switches, sliders, bars and the sheet of all buttons: it checks the
  request, cuts and repeats the parts, draws the sheet and writes its styles and the places of its parts. `tools/art2d/UiControls.cpp`
  (339 to 43 lines) only hands pictures over. The cuts come from `engine/fledge/ui_patch.fdg`, as in the game.
- The colours of a button are worked out once for its four states.
- `tests/fledge/ui_kit.cpp` has a digest of 21 controls.

Compared outside of the tree with the C++ from before: 1500 random requests, also wrong ones, give the same pixels, parts, styles, documents
and errors. Times in ms before and now: frame 9.49 and 9.47, button 9.2 and 8.6, all buttons 210 and 196, check mark 9.6 and 9.2, switch 8.5
and 8.0, slider 8.9 and 8.5.

Not run: the full build, CTest `ui_sprites`, Windows, macOS.

Next: the sheet of a whole kit in `tools/art2d/UiSprites.cpp`.
