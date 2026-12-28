# fledge-engine — stage 17: smooth subdivision and bevels of convex meshes

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-delaunay.md.

- `engine/fledge/rounding.fdg` has the modifiers `smoothSubdivision` and `bevel` (convex meshes).
  `libraries/modeling/Advanced.cpp` checks the settings and calls it (17 lines instead of 192).

Results (Linux container):

- 3000 subdivisions: the same as the C++ to the bit and with the same texts when refused, in 0.16 of the time.
- 2946 bevels: 2944 the same, in 0.48 of the time. In the other two, points of a cut lie at equal angles around its middle; the
  C++ left their order to `std::sort`, which is free to choose. With `std::stable_sort` in the C++ all 2946 are the same.
- `tests/fledge/shapes.cpp` with both: OK with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly.
- CTest: 35 of 35, all `fledge_*` and the `modeling_*` tests without `fur_mcp`, `forma` and `pack_publish`.
- `nemi_headless` builds with stages 14 to 16.

CI: no run since stage 7; the disk of the Mac runner is full.

NOT RUN: the whole suite, Studio, and stages 8 to 17 with MSVC, on macOS, iOS and Android.

Next: other structures that are built once (bounding spheres, sphere topology), joints, texture bake.
