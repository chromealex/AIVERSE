# fledge-view, stage 12: fog of war

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/fog_look.fdg`: looks, reading them, numbers for the shaders. `engine/fledge/fog_field.fdg`: cells, blur, the sheet, heights of the volume.
- `engine/view/VisibilityField.cpp` keeps the pipeline and buffers and calls Fledge. `VisibilityLook` has the order of `Look` in `fog_look.fdg`, with
  flags as whole numbers and `preset` last; static asserts hold the two together.
- Slower than before: reading a look, 0.3 us once per game (the rows between the C++ `Json` and Fledge).
- Not run: Metal, a phone.

Measurements: docs/fledge/view.md.

Next: queues of cues, graphs of emitters.
