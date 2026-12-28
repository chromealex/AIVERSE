# fledge-engine — stage 12: silhouettes of pictures

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-generators.md.

- `engine/fledge/silhouettes.fdg` finds the colour of a background, takes specks out of a mask, fills holes and turns the mask
  into outlines, a turned profile and widths. `libraries/modeling/ImageMatch.cpp` calls it through
  `engine/fledge/Silhouettes.h`.
- Which pixels belong to the mask (`classifySilhouettePixel`), the comparison of masks and `rasterizeView` stay in C++: they are
  the references of GPU twins. The views and the report of `matchSilhouettes` stay too.

Results (Linux container):

- 9000 random pictures and 6 of 2500 x 2000: mask, bounds, notes, outlines, profile, summary and errors are the same as the C++
  to the byte. It takes 1.07 to 0.79 of the time.
- `tests/fledge/silhouettes.cpp`: OK on Linux with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly.
- CTest: `fledge_*`, `modeling_image_text`, `modeling_generators`: all passed.

NOT RUN: the whole suite, `modeling_image_text_mcp`, Studio, and this stage with MSVC, on macOS, iOS and Android.

Next: joints, texture bake and collision fits of `libraries/modeling`, then path search over the mesh.
