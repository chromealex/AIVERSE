# InputFlow with names, and the hands on the window of MARKUP, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`.

- `engine/fledge/input_names.fdg`: actions, contexts and bindings by their names (`Flow`), over the rows of `input_flow.fdg` and with the types of
  `input_file.fdg`, so what is read from a file goes in as it is.
- `engine/fledge/input_hands.fdg`: what a window hears as controls, buttons and sticks on a screen, gamepads (`Hands`). It has the kinds of events of
  `engine/platform/Platform.h`. The state of the gamepads is given to `pads`; nothing here asks the system for it.
- `engine/fledge/markup_hands.fdg`: `Shortcuts` (open, close, clip; which keys the game does not hear) and `Drawing` (marks, nearer, further, moving).
- No new functions for C++. The old files stay until their callers are Fledge: `docs/fledge/media.md` and `apps.md`, "Ready, waits for its callers".
- Checked beside the old C++ in one program with the same random calls: 6 million steps of InputFlow with its adapter, 4.5 million of the shortcuts,
  4.5 million of the drawing: 0 differ. Also wrong names, circles of chords, numbers that are not finite, lost focus, four gamepads.
- Not run: `nemi_tests`, a real window or gamepad, speed.
- In `apps/client` C++ only: `MarkupPaint.h`, `MarkupCausesView.h`, `MarkupDebugHost.h`; they draw with ImGui, which leaves the engine.
