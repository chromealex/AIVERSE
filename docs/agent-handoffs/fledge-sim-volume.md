# fledge-sim: the soft block

Owner: engine. Branch `claude/project-thread-gwrynk`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/sim.md.

- `engine/cloth/Volume.{h,cpp}` was deleted with the cloth as nothing calls it, and is back: code without a caller moves to Fledge like the rest.
- `engine/fledge/volume.fdg` makes the block and steps it on the processor, `engine/compute/shaders/volume.fdg` (entry `press`) on the GPU
  through `compute::`, so on every backend with compute and not on Metal alone.
- `simulateVolume` has no callback for the contact of a sphere any more: the rule of the contact is in Fledge on both sides.

Results (Linux container, x64, GCC):

- Old against new side by side: 200 random blocks for each of two seeds, about 430 thousand numbers each, equal to the bit, the same input refused.
  `tests/fledge/volume.cpp` keeps digests of the old C++.
@TESTS@
NOT RUN: Metal, WebAssembly, MSVC, macOS, iOS, Android.
