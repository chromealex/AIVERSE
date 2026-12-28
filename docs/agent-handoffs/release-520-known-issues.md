# Known issues of 5.2.0

For the release notes. Each item says since when and what was checked.

## Green patches from reflection probes on Vulkan

- Seen on Windows, RTX 5080, Vulkan, in about one run out of ten: bright green patches on glossy surfaces of a scene with `reflectionProbes`.
- Not new: 5.1.0 has them as well (`v-waterfx-05`, 2 frames of 20).
- On 5.2.0 they come from the probes: `v-probes-05` 2 of 20, planar mirrors alone 0 of 20, water alone 0 of 20.
- Cause unknown, nobody searched the code yet. Start: `Renderer3DProbes.cpp` (capture of the six faces and the prefilter pass) and the
  Vulkan barriers around it. Probes are baked once, so a bad tile stays until the next bake.
- Reproduce: `tools/renderbench/renderer_parity.py capture --gfx vulkan --filter v-probes-05`, repeated 20 times.
