# fledge-view, stages 35 to 40: gas, volumes and particles on the graphics card

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `gas_gpu.fdg`, `volume_draw.fdg`, `particle_pool.fdg`, `particle_draw.fdg` in `engine/fledge`; exports in `exports/view_volumes.fdg` and
  `exports/view_pool.fdg`; C++ side in `engine/fx/fledge/GpuGas.cpp`, `GpuPool.cpp`, `ParticleDraw.cpp`. The old headers keep their names.
- The pool is an object with state: C++ holds its memory and reads 32 numbers of it in place.
- Stage 38: `graph_cloud.fdg`, `exports/view_cloud.fdg`, `engine/fx/fledge/GraphParticles.cpp` for `SpectraGpuParticles.cpp`; 4,700 long scenarios with
  refusals, a broken device, reads that come later and memory limits: no difference.
- Stage 39: `graph_pool.fdg`, `exports/view_graph_pool.fdg`, `engine/fx/fledge/GraphPool.cpp` for `SpectraGpuPoolWorld.cpp`; 18,000 scenarios, 3,000 of them
  with groups on the graphics card, no difference. The first comparison never reached the card (a spread that it refuses); with it two faults came up
  and are gone: a look that was shown stayed pending, and a source with the same group twice was not refused.
- Stage 40: `fx_show.fdg`, `exports/view_show.fdg`, `engine/fx/fledge/ParticleSystem.cpp` for `ParticleSystem.cpp`, `FxRender.cpp`, `FxInternal.h`,
  `FxSpawnBasis.h`, `ParticleShapes.*` and most of `fledge/Particles.*`. The checks of the forms and pictures of particles moved from
  tests/fledge/interface.cpp into `fx_shapes.fdg`.
- The objects of stages 38 to 40 grew with every frame, because questions to C++ went through function values. They go through `AskDoor.h` now, and
  memory stays the same over thousands of frames.
- `gpu.fdg` and `gpu_draw.fdg` can now take part of a list for a buffer or a picture without copying it.
- Compared with the old code by a device that writes down each call: 160,500 random scenarios, no difference. See docs/fledge/view.md.
- tests/spectrafx_vulkan_allocator.cpp called a function that stage 9 had removed; it calls `compileGpuProgram` now.

Not run at this commit: the full build and its tests, Metal, a phone.

Next: the cue scheduler and the shared world, then emitters and their shared memory.
