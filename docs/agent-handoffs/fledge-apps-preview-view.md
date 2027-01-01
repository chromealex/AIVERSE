# fledge-apps, stage 20: clicks, drags and the camera of the preview window

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-pull-handles.md, target `6.0.0`.

- `apps/editor/fledge/preview_view.fdg` behind `PreviewView.h`: whether a press of a mouse or of fingers is a click or a drag, and look,
  orbit, pan, move and zoom of the camera in doubles. `StudioPreviewInput.h` keeps the actions of InputFlow, the profile and the devices.
- `nemi_studio_preview_input_tests` now links `nemi_editor_fledge`.

Results (Linux container, GCC, -O2): 180000 random batches of input (mouse, keys, fingers, pads, cancels) with the C++ before and with
Fledge: 1248 clicks, 109068 moves of the camera: 0 differences, the same bytes. `StudioPreviewInputTests` passes, linked by hand.

Fledge has no `fmod` for f64 in `std/math`: the module declares `extern fn fmod`.

NOT RUN: a Studio build or real frames of it, WebAssembly, MSVC, macOS, iOS, Android.
