# fledge-engine — stage 7: welding, neighbours, solidify, extrude

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-bevel.md.

- `engine/fledge/mesh_edit.fdg` holds the modifiers `weld`, `solidify` and `extrude`, the choice of triangles (`select`, also
  for fur) and `meshTopology`, on which smoothing, displacement, sculpting and baking of curvature stand. C++ calls it
  through `engine/fledge/MeshEdit.h`; the C++ of these parts is gone.
- `meshTopology` keeps its place in `nemilib/modeling/MeshOps.h`, so programs that use that header link `nemi_fledge` now
  (the GPU test programs too).
- `bevel.fdg` welds with the function of `mesh_edit.fdg` instead of its own.
- Smoothing and displacement stay in C++: they are the references of GPU twins.

Results (Linux container):

- The same as the C++ to the bit: 2100 topologies (4.1 times as fast), 1500 welds (1.4 times), 1500 solidified (2.5 times)
  and 1500 extruded meshes (3 times; 197 of them refused with the same text). Shapes, booleans, rough ground, random triangles.
- `tests/fledge/mesh_edit.cpp`: OK on Linux (also ASan and UBSan), under Wine and in WebAssembly; `bevel.cpp` again there.
- CTest, 20 of 20: `fledge_*`, `compute_twin_catalog` and `modeling_` edges, mesh_ops, examples, script, parts, generators,
  joints, curves, volume_csg, volume_fields, texture_bake, sculpt, surface.
- `nemi_compute_gpu_gles` on Mesa: PASS (mesh operations, baking and sculpting against their references).

NOT RUN: the whole suite, Studio, MSVC, macOS (Metal test program), iOS, Android, the Vulkan and WebGPU test programs,
whose link lines changed.

Next: curves and generators of `libraries/modeling`, then path search over the mesh.
