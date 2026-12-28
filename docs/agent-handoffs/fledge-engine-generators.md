# fledge-engine — stage 11: generators of models

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-contours.md.

- `engine/fledge/generators.fdg` has the table of kinds and draws the settings; `buildings.fdg` makes houses, rooms, stairs
  and fences, `plants.fdg` trees, bushes and rocks, `model_text.fdg` writes their JSON and draws the random numbers.
- `libraries/modeling/Generators.cpp` calls them through `engine/fledge/Generators.h`. It keeps what works on documents, the
  curves of fence paths and the meshes of the elements (`GenBox`, `GenTube`, `GenCard`: references of the GPU twin).
- The C++ left the order of some random numbers to the compiler: the same seed gave other fences and trees with GCC than with
  Clang. Every system now gives what Clang gave. With GCC, so on Linux, the picture of about a third of the trees and a fifth
  of the fences changes for a given seed.
- The cube root for the leaves of a bush is `pow` now, as Fledge has no `cbrt`: 1 of 20 bushes has a number that differs by
  0.00001.

Results (Linux container):

- 18600 random descriptions of all 7 kinds (with paths, variants and refused values) against the C++ built by Clang: documents
  and errors are the same byte for byte, but for the bushes above. The catalog is the same. It takes 0.7 of the time.
- `tests/fledge/generators.cpp`: OK on Linux with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly.
- CTest: `fledge_*` and `modeling_` image_text, generators, examples, script, parts, curves: all passed.

NOT RUN: the whole suite, Studio, and this stage with MSVC, on macOS, iOS and Android.

Next: the other leaves of `libraries/modeling` (joints, image match, texture bake, collision), then path search over the mesh.
