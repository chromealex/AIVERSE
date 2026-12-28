# fledge-apps, stage 18: brushes on planets, pictures of ground

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-game-files.md, target `6.0.0`.

- `apps/editor/fledge/relief.fdg` behind `Relief.h`: the brush for a planet without fine heights, the direction of a place on a face,
  and which cells are under a brush. `PlanetOps.cpp` keeps the document, the JSON of the operations and the cache of directions, which
  still come from `engine/spatial/CubeSphere.h`.
- `apps/editor/fledge/pictures.fdg` behind `Pictures.h`: another size of a picture, and the direction of green in a normal map, for
  `PictureStoneOps.cpp`. The search for stones is `engine/render/PictureStones.h` (render area).

Results (Linux container, GCC, -O2), the C++ before against Fledge: 32000 strokes with all brushes on planets of 1 to 14 cells (1.6
million changed heights, 1.9 million covered cells) and 3000 pictures (1289 turned): 0 differences. On 64 cells a stroke takes 0.27 ms,
before 0.29 ms, smoothing 8.1 ms, before 6.2 ms. `tests/fledge/{relief,pictures}.cpp` pass, linked by hand. `fledge test` 38 of 38.

Trap of Fledge: `let v = match ...` with vectors loses the type and `length(v)` is unknown; write `let v: vec3 = match ...`.

NOT RUN: Studio, WebAssembly, MSVC, macOS.
