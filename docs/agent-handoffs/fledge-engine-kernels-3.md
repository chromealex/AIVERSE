# fledge-engine — stage 22: compute shaders of planets, agents and near points in Fledge

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-2.md.

- `cube_sphere.fdg`, `geodesic_sphere.fdg`, `sphere_index.fdg`, `sphere_levels.fdg`, `sphere_lines.fdg`, `sphere_route.fdg`,
  `orca.fdg`, `nav_funnel.fdg` and `sdf_bvh.fdg` in `engine/compute/shaders`: 15 kernels. Their GLSL/MSL text in the C++ headers
  is gone.
- `plane.fdg` (points of the plane in exact numbers) and `sphere_steps.fdg` (walks from cell to cell) are shared by them.
- A file that begins with `// shaders.py: exact` has only the variant with numbers of `nemi::Fixed`: these kernels are exact in
  both modes of the engine.
- `gpuCubeSphereFunctions` and `gpuGeodesicSphereFunctions` are gone, and the test that put them into a kernel of its own: a
  kernel in Fledge says `use cube_sphere`. `sphere_lines.fdg` and `sphere_route.fdg` do.

Results (Linux container, OpenGL ES of Mesa, software):

- Old and new kernels on the same input (random, and real planets, routes and trees): every word of every buffer is the same.
- Times are the same within the noise. All points within a chord took up to 1.3 times as long in some runs.
- CTest `compute_gpu_gles`, `spatium_gpu_gles`, `nav_gpu_gles` and `fledge_kernels_spirv` pass.

NOT RUN: as in the handoff of stage 20.

Next: the other kernels of `engine/nav` and `engine/spatial` that still call `gpuKernelSource`.
