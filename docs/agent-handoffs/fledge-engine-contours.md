# fledge-engine — stage 10: text and SVG as flat outlines

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-outlines.md.

- `engine/fledge/contours.fdg` draws lines, curves and arcs as outlines and lays out text; `engine/fledge/svg.fdg` reads SVG
  documents. `textOutlines` and `svgOutlines` call them through `engine/fledge/Contours.h`.
- Fonts, project files and their cache, the checks of the options and the texts of the warnings stay in
  `libraries/modeling/Outline.cpp`.
- A number after `Z` in a path is refused now. The C++ never came back from such a document.
- A number out of range in a shape without a fill no longer refuses the document, as the shape is not drawn.
- "unsupported command" now starts with `modeling: ` as the other errors do.

Results (Linux container):

- 3000 texts, 20000 random documents, 20000 broken ones and the 6 SVG files of the repository: outlines, warnings and errors
  are the same as the C++ to the bit, but for 12 broken documents with a number out of range in a shape without a fill, and
  for numbers after `Z`. Text took 0.7 of the time, SVG the same time.
- `tests/fledge/contours.cpp`: OK on Linux with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly.
- CTest: `fledge_*` and `modeling_` image_text, generators, examples, script, parts, curves: all passed.

NOT RUN: the whole suite, `modeling_image_text_mcp`, Studio, and this stage with MSVC, on macOS, iOS and Android.

Next: generators of `libraries/modeling`, then path search over the mesh.
