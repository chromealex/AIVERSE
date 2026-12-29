# Fledge: the steps of LIQUA on the GPU

Area sim of the move to Fledge, 2026-12-29. engine/fluid, part 2 of 3. Not connected: the C++ callers (GameLiquids, tests) move later.

## Done

- `liquid_gpu.fdg`: what the kernels read, a step of the particles, of water on a grid and of the lattice, smoke, marks of a flood, the mesh and its buffers to draw.
- `liquid_steps.fdg`: batches of steps in one frame, for many volumes, with room for emitters that grows after a refusal.
- `gpu_words.fdg`: numbers of the simulation as the words of the shaders. `gpu_kernels.fdg`: compiles a list of kernels, all or none.
- After a refused kernel the new code lets go of all of them; the old one kept those of the sort.

## Checked

- Old and new against a device that writes down every call and refuses some: equal in fixed point (six seeds) and float (two), 720 runs.
- With refused kernels: nothing is left on the device.
- `fledge check` and `fledge test` of the four files.

## Not run

A real GPU, the whole engine and test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

- Part 3: `LiquaRender.cpp`.
