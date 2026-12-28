# fledge-apps, stage 22: ways of the camera to another place, marks of other people

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-foresight.md, target `6.0.0`.

- `apps/editor/fledge/handles.fdg` behind `Handles.h`: `nearestTurn` and `glided` (the camera goes to a selected object or an axis),
  `peerLines` (cameras of other people in a shared session), `boxBeside` (chunks of a far forest outside of the picture).
- `StudioScene.cpp` keeps the clock, the state and the drawing.

Results (Linux container, GCC, -O2): 200000 random cases of each with the C++ before and with Fledge: 0 differences, the same bytes.
`tests/fledge/studio_scene.cpp` passes, linked by hand. `StudioScene.cpp` compiles (syntax only).

Next: `engine/data/Json.{h,cpp}` and `JsonCompose.cpp`. The core thread gave them to this one; Studio, the editor and the scripts of
the interface can only move after them.

NOT RUN: a Studio build or real frames of it, WebAssembly, MSVC, macOS, iOS, Android.
