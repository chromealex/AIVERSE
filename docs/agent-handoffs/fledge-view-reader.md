# fledge-view, stage 57: the screen reader and texts that do not fit

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/ui_tree.fdg` with `engine/ui/fledge/Tree.cpp`: the documents of RmlUi through one door. What comes next in `engine/ui` uses it.
- `engine/fledge/ui_reader.fdg`: the whole screen reader; `engine/fledge/ui_fit.fdg`: texts that do not fit. `exports/view_tree.fdg` for C++ that is left.
- Removed: `engine/ui/UiScreenReader.cpp`, `engine/ui/UiTextFit.cpp`. `ScreenReader::describeElement`, `hidden` and `lastSpoken` had no callers and went.
- `gpu.c` has two more calls for doors: `nemi_gpu_word`, `nemi_gpu_tell` (a text goes in).

Checked here: old and new code on the same 3,000 random screens, 60 steps each (focus, pointer, new values, live places, documents that open and close):
the same words in the same order, the same reports; memory over 60,000 frames; own tests; syntax of the files that changed and of their users.
Not run at this commit: the full build and its tests (`ui_screen_reader.cpp`, `ui_viewport.cpp` call this code), a real narrator.

Next: events, scrolling with a finger, fields and keyboard of `UiLayer` over the same door, then menus.
