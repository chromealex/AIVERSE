# fledge-apps, stage 19: handles of gravity places and what a planet hides

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-planet-brushes.md, target `6.0.0`.

- `apps/editor/fledge/handles.fdg` behind `Handles.h`: `pullDragBegin`, `pullDragged`, `pullDrawing` for the places of a planet that pull
  (centre and radius). `StudioScene.cpp` keeps the state, the limit of a valid centre and the commit; `rayPlane` is deleted.
- `apps/editor/fledge/picking.fdg` behind `Picking.h`: `shellInside`, the ball inside of the surface of a planet, and `shellHides`.

Results (Linux container, GCC, -O2): 20000 random scenes with the C++ before and with Fledge: 15136 drags of 4 steps, 3.2 million triangles
of drawings, 200000 questions what is hidden, 20000 surfaces: 0 differences. `StudioScene.cpp` compiles (syntax only).
`tests/fledge/studio_scene.cpp` passes, linked by hand. `fledge test` 39 of 39.

NOT RUN: a Studio build or real frames of it, WebAssembly, MSVC, macOS, iOS, Android.
