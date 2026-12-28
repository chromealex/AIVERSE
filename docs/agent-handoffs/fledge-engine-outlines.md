# fledge-engine — stage 9: outlines of solid text and logos

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-curves.md.

- `engine/fledge/outlines.fdg` cleans the outlines, finds regions and holes, cuts them into triangles and moves them inwards
  for the bevel. `extrudeOutlines` calls it through `engine/fledge/Outlines.h`.
- Fonts to contours, SVG and the walls stay in `libraries/modeling/Outline.cpp`. The walls use `outlineRingVertex`, the
  reference of the GPU twin.
- A build can no longer be cancelled between the regions of one text while they are planned, only before and after.
- With more than 16 holes that have the same rightmost place, the order in which they join the outline is now that of the
  input on every platform; the C++ left it to the library.

Results (Linux container):

- 400 texts in two fonts and 9000 other shapes (nested stars, random tangles, plates with holes), with and without bevels:
  mesh, warnings, bevel and the inputs of the GPU twin are the same as the C++ to the bit, also what is refused (1716).
  Texts took 0.60 of the time, the others 0.51 to 0.69.
- `tests/fledge/outlines.cpp`: OK on Linux with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly;
  `curves.cpp` again there.
- CTest: `fledge_*` and `modeling_` edges, mesh_ops, examples, script, parts, generators, joints, curves, volume_csg,
  surface, image_text: all passed.

`glyphs` is in the main branch of Fledge now, so all three packages are pinned at one commit of it, `d86c05c2`. The generated
C did not change by a byte. Earlier commits of this branch still need `claude/glyphs-bytes` and
`claude/decimate-absolute-error` there: keep both until this branch is integrated.

NOT RUN: the whole suite, `modeling_image_text_mcp`, Studio, and this stage with MSVC, on macOS, iOS and Android.

Next: SVG paths and generators of `libraries/modeling`, then path search over the mesh.
