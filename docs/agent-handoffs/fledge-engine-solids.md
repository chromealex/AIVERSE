# fledge-engine — stage 4: booleans and Voronoi cells

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-fonts.md.

- `engine/fledge/solids.fdg` joins, cuts and intersects closed bodies and breaks a box into Voronoi cells. C++ uses it
  through `engine/fledge/Solids.h`; `booleanMesh` and `fractureDocument` of the modeling library keep their form.
- The C++ of both is gone from `libraries/modeling/Boolean.cpp` and `Fracture.cpp`. The document of the pieces is still
  made in C++.
- The package `geometry` of Fledge was not used: it works with f64 and closes cuts in another way, so models would change.
- `VolumeCsg.cpp` stays in C++ for now: it has GPU twins, and both sides have to give the same.

Results (Linux container):

- 4500 booleans of random boxes, spheres, cylinders and cones, 1959 of them refused by the same limits: the same as the
  C++ to the bit, in 2.8 s instead of 26.3 s.
- 400 fractures: the same as the C++ with a stable sort. With `std::sort` as it was, 12 of 120 differed, where two
  corners of a cell lie at one angle and differ in the last bits: the C++ left their order to the platform.
- `nemi_solids_tests`: OK on Linux, as a Windows program with the DLL under Wine, and as WebAssembly.
- CTest on Linux: `fledge_solids`, `fledge_mesh_reduce`, `fledge_mesh_unwrap`, `fledge_font`, `modeling_mesh_ops`,
  `modeling_script`, `modeling_generators`, `modeling_parts`, `modeling_volume_fields`, `modeling_examples`: OK.
- `tests/modeling/physics.cpp` (volumes, bonds and seeds of fractures) compiled by hand without Box3D: OK. Its part with
  Box3D and `modeling_authoring`: NOT RUN.
- `modeling_volume_csg` needs the program `nemi_modeling`, which was not built: NOT RUN. The whole suite, MSVC, macOS,
  iOS and Android: NOT RUN here, CI.

In Fledge itself: the branches `claude/decimate-absolute-error` and `claude/glyphs-bytes` hold the pinned commits and are
not merged yet. Keep them.

Next: JSON, zstd, navigation (GPU twins: both sides have to give the same).
