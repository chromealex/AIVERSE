# fledge-apps, stage 14: handles and camera of the Scene view

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-picking.md, target `6.0.0`.

- `apps/editor/fledge/handles.fdg` behind `apps/editor/fledge/Handles.h`: arrows, rings and squares that move, turn and scale the
  selected object (what is under the pointer, the drag with its steps, the matrix of the preview, all drawing with the readings), the
  small axes in the corner, and orbit, look, zoom, pan and walk of the camera.
- `StudioScene.cpp` keeps the state, the commit and other overlays: captions with a font, zones, brushes, planets.

Results (Linux container, GCC, -O2): 20000 random scenes with the C++ before and with Fledge: 15896 drags of 6 steps each, 25.9 million
triangles of drawings, corner axes and camera ways: 0 differences. `StudioScene.cpp` compiles (syntax only). New test
`tests/fledge/studio_scene.cpp` (also for picking.fdg) passes, linked by hand. `fledge test` 2 of 2.

Traps of Fledge: `vec3 * x` is refused when `x` comes from a `?:` or from `math.clamp` (declare `let x: f32 = ...`), and so is a
`?:` of two vectors as an argument. There is no `%` for floats and no number of decimals in text.

NOT RUN: a Studio build or real frames of it, WebAssembly, MSVC, macOS, iOS, Android.
