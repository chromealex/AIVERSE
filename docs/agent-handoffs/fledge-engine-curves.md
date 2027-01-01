# fledge-engine — stage 8: curves and the surfaces along them

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-mesh-edit.md.

- `engine/fledge/curves.fdg` makes the points of all kinds of curves (round corners, Catmull-Rom, Bezier, circle, equal
  distances, offset) and the surfaces of `sweep`, `extrude`, `loft` and `lathe` with their caps.
- `libraries/modeling/Curves.cpp` only reads and checks the descriptions now (282 lines instead of 661) and calls it through
  `engine/fledge/Curves.h`.

Results (Linux container):

- 3000 random descriptions of each kind, the same as the C++ to the bit and with the same texts when refused: 2D curves, 3D
  curves (time as before), sweeps (0.71 of the time), extruded outlines (0.6), lofts (0.48), lathes (0.7).
- `tests/fledge/curves.cpp`: OK on Linux with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly;
  `mesh_edit.cpp` and `bevel.cpp` again there.
- CTest, 17 of 17: `fledge_*` and `modeling_` edges, mesh_ops, examples, script, parts, generators, joints, curves,
  volume_csg, surface.

CI: run 52162780275 (stage 1) ended with MSVC, MinGW, Linux arm64, Linux Clang, Android and Web passed; the failures are the
template catalog (503) and the Mac runner. Run 52187082812 has stages 1 to 7; not finished when this was written.

NOT RUN: the whole suite, Studio, and this stage with MSVC, on macOS, iOS and Android.

Next: outlines of text and logos (`libraries/modeling/Outline.cpp`), generators, then path search over the mesh.
