# fledge-apps, stage 11: edits of map layers

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-surface-proxy.md, target `6.0.0`.

- `apps/editor/fledge/cells.fdg` behind `apps/editor/fledge/Cells.h`: discs and rectangles of cells, levels, regions, resources and
  materials, hills, longer ramps, the mirrored half, another size of a map, the map as letters for agents.
- `MapDoc.cpp` keeps the document: undo, objects, roads, JSON, files and the checks against the rules of a game.

Results (Linux container, GCC, -O2): 30000 random edits of 1200 maps with the C++ before and with Fledge, among them odd sizes, places
outside of the map and maps with detail: all layers and texts are equal. `fledge test` 2 of 2.

NOT RUN: `nemi_tests` with this stage, a build in float mode, WebAssembly, MSVC, macOS, iOS, Android.
