# fledge-engine — stage 15: plain shapes, modifiers and collision fits

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-nav-rooms.md.

- `engine/fledge/shapes.fdg` makes boxes with round edges, balls, cylinders and cones, and holds the modifiers `transform`,
  `mirror`, `array`, `subdivide`, `normals`, `uv` and `uvAtlas`; `simplify` is in `mesh_edit.fdg` next to weld. It also
  finds the smallest box, ball or capsule around the points of a node and the volume of a mesh.
- `libraries/modeling/Geometry.cpp` and `Collision.cpp` read and check the descriptions and call it through
  `engine/fledge/Shapes.h`. Modifiers work on the vertices in place.
- `libraries/modeling/FledgeMesh.h` holds the conversions that several files of the library had each for itself.

Results (Linux container):

- The same as the C++ to the bit and with the same texts when refused: 7500 shapes, 20000 modifiers on a pool of random meshes,
  and the collision JSON of 3000 models. Time against the C++: shapes 0.97 to 1.02 (a plain box 1.18, 13 us), modifiers
  0.73 to 1.01, collision 0.89.
- `tests/fledge/shapes.cpp`: OK with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly.
- CTest: 34 of 34, all `fledge_*` and the `modeling_*` tests without `fur_mcp`, `forma` and `pack_publish`; `authoring`,
  `asset_pack` and `image_text_mcp` ran for the first time since stage 1.

CI: run 52187082812 (stages 1 to 7) has 12 of 14 jobs passed. Windows MSVC failed in `agent_work_copies` only, which downloads
packages in parallel and is not part of this work. macOS and iOS were still building.

NOT RUN: the whole suite, `nemi_headless` and the game library since stage 14, Studio, and stages 8 to 15 with MSVC, on macOS,
iOS and Android.

Next: spatial indexes, joints, texture bake.
