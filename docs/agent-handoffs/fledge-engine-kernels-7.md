# fledge-engine — stage 26: fields, noise, sound, video, animation, light baking, networks and modeling in Fledge

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-6.md.

- 77 kernels of 25 twins, their GLSL and MSL text in the C++ headers is gone (about 3600 lines). `.fdg` in `engine/compute/shaders`:
  `cell_fields`, `noise`, `map_noise`, `map_distance`, `flat_vision`, `note_voices`, `speech`, `voice_noise`, `video_colors`,
  `terrain_brush`, `pose_image`, `motion_capture`, `motion`, `light_baker`, `neural`, `liqua_surface`, `fur`, `parts`,
  `picture_match`, `joint_sweep`, `mesh_points`, `outline`, `sculpt`, `shape_field`, `texture_baker`.
- Shared by them: `turn.fdg` (quaternions), `pcg.fdg` (random numbers), `triangle.fdg` (a ray and a triangle), more in `boxes.fdg` and
  `wide.fdg`; `noise.fdg` also gives octaves for places in floats (`rough`).
- The kernel for random numbers in `neural` uses the work buffer only, so one buffer is bound.
- `roundEven` in `NeuralOps.h` gave 1 for 0.49999997 and a wrong number for large odd ones; now it is exact on both sides.
- `GpuVolumeMesh.h` still has shader text: it goes together with the caves.

Results (Linux container, OpenGL ES of Mesa, software):

- Old and new kernels on the buffers and uniforms taken from the running CTests: the kernels in whole numbers give the same words. Of
  those in floats most give the same words too; `motion`, `light_baker`, `parts`, `joint_sweep`, `sculpt`, `shape_field`,
  `texture_baker` and `voice_noise` differ in the last bits. Rays that graze an edge in `texture_baker` can hit or miss another triangle.
- Not compared this way, only by the CTest against the CPU: the first three kernels of `motion_capture` and `liqua_surface::to_draw`.
- Times are the same within the noise, noise in space takes a quarter of the time.
- CTest: `compute_gpu_gles`, `video_mocap_gpu_gles`, `motion_director_gpu_gles`, `bake_gpu_gles`, `liqua_render_gles`,
  `twin_bench_gles`, `fledge_kernels_spirv`, `compute_twin_catalog`, `bake_tests`, `neural_tests`, `library_noise`, `video_core`,
  `terrain_brush` and `liqua_mesh` pass.

NOT RUN: as in the handoff of stage 20. The WGSL pack must be recorded again for the new kernels.

Next: caves with the volume mesh, destruction, texture compression, SpectraFX, cloth; then the compute passes of the renderer.
