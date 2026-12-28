# fledge-engine — stage 23: compute shaders of trees, bodies and shadows in Fledge

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-3.md.

- 17 kernels of 13 twins in `engine/spatial`, their GLSL/MSL text in the C++ headers is gone: `voxel_tree`, `shadow_casters`,
  `box_rotations`, `loose_tree`, `delaunay_fan`, `occluders`, `mesh_distance`, `near_points`, `shape_cast`, `swept_boxes`,
  `level_grid`, `portals` and `convex_pairs` (`.fdg` in `engine/compute/shaders`).
- Shared by them: `boxes.fdg` (nodes of a tree of boxes) and `rows.fdg` (a row with the smallest numbers in order).

Results (Linux container, OpenGL ES of Mesa, software):

- The buffers and uniforms of each kernel were taken from the running CTests of the twins. Old and new kernels on them: every
  word of every buffer is the same.
- Times are the same within the noise but for one: pairs of convex bodies took 11 ms instead of 7 ms. Local arrays are filled in
  Fledge before their first use.
- CTest `compute_gpu_gles`, `spatium_gpu_gles`, `nav_gpu_gles` and `fledge_kernels_spirv` pass.

NOT RUN: as in the handoff of stage 20.

Next: the kernels of `engine/spatial` with GLSL and MSL written apart (`GpuRadixSort`, `GpuPlocBuild`, `GpuMortonBvhBuild`,
`GpuNeighborGrid`, `GpuWideBvhQuery` and the others), then `engine/nav`.
