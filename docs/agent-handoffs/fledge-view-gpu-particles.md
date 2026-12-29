# fledge-view, stage 14: emitters on the GPU

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/compute/shaders/particle_move.fdg` is the step of a particle for `particles.fdg` and, through a symlink in `engine/fledge`, for the CPU.
- `engine/fledge/gpu_particles.fdg`, `effect_budget.fdg`, `effect_routes.fdg`; C++ side `engine/fx/SpectraFxGpuParticles.cpp` and `SpectraFxFiles.cpp`.
- `configureState` and `SpectraFxGpuLodSettings` now ask `emitter_files.fdg`; of the double range checks only `validAppearance` is left.
- `fx_world.fdg`: the numbers of chance are 32 bits without masks, the same sequence.

Not run at this commit: the full build and its tests, Metal, a phone. Measurements: docs/fledge/view.md. Small calls are still slower than C++.

Next: function libraries of graphs and what decides whether a graph runs on the GPU; the queues as objects after Fledge 103.
