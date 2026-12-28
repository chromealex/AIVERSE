# fledge-apps, stage 9: brushes for heights

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-plant.md, target `6.0.0`.

- `apps/editor/fledge/relief.fdg` behind `apps/editor/fledge/Relief.h`: the brushes for the corners of a map and the fine heights of a
  planet, the disc of a material, heights that follow their corners, heights to and from 16-bit pixels.
- `TerrainOps.cpp` and `PlanetDetailOps.cpp` keep the document, undo, the operations and what calls engine C++. The PNG itself is still
  stb: its compressed bytes are in files of projects, and no Fledge package writes deflate.
- The brushes of the detail layer are `engine/world/TerrainBrush.h` with a GPU twin: they go with `engine/world`.
- `apps/editor/fledge/Call.h` puts the generated C header into a namespace: the engine's library has a struct `Spot` too, and any name
  could clash later.

Results (Linux container, GCC, -O2), the C++ before and Fledge with the same input: 12000 dabs on maps, 12000 discs, 100 pictures
written and read at another size, 1200 dabs on planets and 1200 moves of corners are equal. `fledge test` 2 of 2. `tests/fledge/relief.cpp`,
compiled by hand, passes.

`nemi_tests` of the shared branch with stages 1 to 6 (10fbe3d8, Release, deterministic): 280964 checks, 0 failed.

NOT RUN: `nemi_tests` with stages 7 to 9, a build in float mode, WebAssembly, MSVC, macOS, iOS, Android.
