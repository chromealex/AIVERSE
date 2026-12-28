# fledge-view, stage 3: steps of particles

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `fx_table.fdg` (an effect as rows), `fx_world.fdg` (memory and shared rules), `fx_spawn.fdg` (births), `fx_step.fdg` (steps),
  `particle_program.fdg`. One export, `nemi_fdg_fx_particles`, with a number for the task.
- `Particles.h`, `Particles.cpp` own the memory; `ParticleSystem.cpp` keeps the names, budgets and files of effects.
- Deleted: `FxEmit.cpp`, `FxNoise.h`, `SpectraStaticSphereCollision.h`.
- Still C++: lookup of colours and sizes for drawing, all of `FxRender.cpp`, `Spectra*`.

Differences and measurements: docs/fledge/view.md. Slower than before: random effects with every module
1.14, the fire with smoke 1.12 and worlds with fewer than 30 particles, 0.1 to 0.2 us for
a step.

Results on Linux x86_64 (Release): `nemi_tests` 280964 checks, 0 failed; 24 tests named vfx, spectra, effect and
`fledge_particles` pass, `spectrafx_vulkan_allocator` builds and is skipped (no Vulkan device there), so the program on a card was not run;
the other `fledge_` tests pass except
`fledge_shaders_gles`, which cannot run without EGL. Not run: macOS, Windows, Android, iOS, WebAssembly.

Next: `FxRender.cpp`.
