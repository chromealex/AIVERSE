# Handoff: cloth as a whole in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, lands in `claude/project-thread-85kgdi`. The solvers (`cloth.fdg`, `cloth_lod.fdg`, `volume.fdg`) were Fledge before.

## Done

- `cloth_state.fdg`: a cloth with its grid, weather, sleep, and the marks and proofs by which two are known to be the same.
- `cloth_batch.fdg`: many cloths at once, equal ones moved once and copied, `parallel for` on the processor; far cloths that move less often.
- `cloth_gpu.fdg`: all cloths of a grid on the GPU by the kernel `cloth.fdg`, who sleeps comes back later, a download for a look at them.
- `cloth_view.fdg`: the drawing of many cloths as one draw. `volume_press.fdg`: the soft block on the processor or the GPU.
- `cloth_trial.fdg`: cloths by chance for the tests.
- No new functions for C++. The files of `engine/cloth` wait for their callers: `examples/cloth`, `engine/compute/ComputeTwinCatalog.h`, the tests. There is no system over a
  World in Fledge for cloth: `ClothSystem` was a loop over `step`, and nobody but tests used it.

## Checked

- Against the old C++, 400 runs: 200 batches of 40 ticks on a device that writes down every call, refuses some and says at chance who sleeps, 100 on the processor, 100
  times six soft blocks on the device. Places, sleep, sources, counts, bytes, errors and every call with its data are the same. The old `Cloth.cpp` had one line more for it, which
  sorts the cloths that move (see docs/fledge/sim.md, known differences).
- `cloth_trial.fdg` keeps the sums of the old code for 60 batches and 30 blocks. `fledge fmt` ran.

## Not run

A real GPU, `nemi_tests`, `examples/cloth`, speed, wasm, macOS and Windows.

## Next

The rest of `engine/destruction`, without `DestructionDebris.h`, which is a bridge to Box3D.
