# fledge-engine — stage 5: field of the navigation mesh

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-solids.md.

- `engine/fledge/nav_field.fdg` runs the stages raster, filters, open spans, connections, erosion, regions and contours of
  `engine/nav/NavMeshGeneration.h` on the words that the GPU twin shares. `GenField::update` calls it through
  `engine/fledge/NavField.h`. The C++ of these stages is gone.
- Still C++: the snapping of triangles to the lattice, the windows of a change, `nav::Mesh` and the search of paths.
- A target that includes `NavMeshGeneration.h` has to link `nemi_fledge`.
- Repaired: `setTriangles` with a window that reaches over the edge of the grid wrote outside of the field.
- Found and kept, as the GPU twin does the same: the outline of a contour stops being refined as soon as its first line
  gets a new corner. Only `contours()` shows it, the mesh does not use it. A repair has to change both sides.

Results (Linux container):

- 300 scenes with random settings, 35 of them refused, and 1590 changes: every word and digest the same as with the C++.
  Building took 1.54 s instead of 1.40 s, changes 0.72 s instead of 0.78 s.
- The generation part of the GPU test on OpenGL ES (Mesa, software): 7104000 words the same as on the GPU. The complete
  `nav_gpu_*` programs: NOT RUN.
- `nemi_nav_generation_tests`: OK on Linux, as a Windows program with the DLL under Wine, and as WebAssembly.
- CTest on Linux: `fledge_*`, `nav_generation`, `nav_corridor`, `splat_proxy_scene`, `compute_twin_catalog`,
  `numeric_mode_debt`: OK. The whole suite, MSVC, macOS, iOS and Android: NOT RUN here, CI.

Next: snapping and `nav::Mesh`, or JSON and zstd.

Fledge packages: `decimate` and `unwrap` are in the main branch of Fledge now, as commit
`94b6b94b5e2df4d9b65d4337f2a5f9b7ab5a091a`, and pinned there. Their content and the generated C are the same as before.
`glyphs` is still pinned on the branch `claude/glyphs-bytes` (`22993e19`), which is not merged. Keep that branch.
Earlier commits of this branch pin `f4890505`, which only `claude/decimate-absolute-error` and `claude/glyphs-bytes` hold.
