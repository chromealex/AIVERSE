# fledge-engine — stage 14: rectangles and portals of a navigation mesh

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-nav-path.md.

- `engine/fledge/nav_rooms.fdg` joins the spans of a tile to rectangles and finds the portals with their wall corners.
  `engine/nav/NavMesh.h` calls it through `engine/fledge/NavRooms.h`, tile by tile as before.
- The link test of a source stays C++: Fledge asks it through a function pointer, for no more spans than the C++ did.
- `locate`, `raycast`, the corridor of an agent and the upkeep of dirty tiles stay in C++.

Results (Linux container):

- 2160 meshes in each numeric mode (one to three floors, tiles of 7, 16 and 32, coarse tiles, 1920 of them after a change):
  the digests are the same as those of the C++ and of a fresh build.
- With a link test that costs next to nothing a build takes 1.13 to 1.23 of the time of the C++, as that one had the test
  inline. A refresh of these maps took 0.36 ms instead of 0.32 ms.
- `tests/fledge/nav_rooms.cpp`: OK with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly.
- CTest: 25 of 25, all `fledge_*`, the `nav_*` tests that use the mesh, `building_authored_world`,
  `terraweave_caverns_multinav_test`.

NOT RUN: the whole suite, `nemi_headless` and the game library since this stage, Studio, and stages 8 to 14 with MSVC, on macOS,
iOS and Android.

Next: spatial indexes, joints, texture bake and collision fits of `libraries/modeling`.
