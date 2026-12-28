# fledge-view, stage 3: steps of particles

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `fx_table.fdg` (an effect as rows), `fx_world.fdg` (memory and shared rules), `fx_spawn.fdg` (births), `fx_step.fdg` (steps),
  `particle_program.fdg`. One export, `nemi_fdg_fx_particles`, with a number for the task.
- `Particles.h`, `Particles.cpp` own the memory; `ParticleSystem.cpp` keeps the names, budgets and files of effects.
- Deleted: `FxEmit.cpp`, `FxNoise.h`, `SpectraStaticSphereCollision.h`.
- Still C++: lookup of colours and sizes for drawing, all of `FxRender.cpp`, `Spectra*`.

Differences and measurements: docs/fledge/view.md. Slower than before: effects of some hundred particles with many plays, 1.1 to 1.3 times, and worlds with
fewer than 30 particles.

Results: RESULTS

Next: the compiler of Fledge reads the head of an array and checks the bound at every access; keep them for accesses with the same index.
Then `FxRender.cpp`.
