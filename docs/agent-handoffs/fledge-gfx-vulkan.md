# fledge-gfx — stage 2: the Vulkan device

Owner: render. Branch `claude/project-thread-js72uj` from `claude/project-thread-85kgdi`, target `6.0.0`.

The C++ device in `engine/gfx/vulkan/` is gone (12 files); `engine/gfx/fledge/vulkan/*.fdg` has it, over `std/vk`. It is a library of its
own, `nemi_gfx_fdg`, with `engine/gfx/fledge/VulkanDevice.cpp` as the `gfx::Device` for callers in C++. `tools/fledge/generate.py` writes
it for 64-bit targets only. What is different and the measurements are in `docs/fledge/gfx.md`.

- `tests/render/vulkan_scope_timing.cpp` and `vulkan_cached_readback.cpp` looked into the C++ classes. Now: tests in `vulkan/timing.fdg`
  (wrap of the ticks, units) and `vulkan/memory.fdg` (which memory a big read takes), and `tests/fledge/gfx_vulkan.cpp` on a device
  (pairs and bounds of scopes, reads around 64 KB); that one gives the same with the old C++ device.
- Lost with the second: injected failures of `vkAllocateMemory` and `vkMapMemory` for cached memory. The code falls back to ordinary
  memory as before, but no test runs that path.
RESULTS
Failures on the way: validation messages for a missing `sType` of nested stages and for placeholder images that were destroyed too early,
both fixed; ray tracing crashed on an instance of version 1.1, which has no `vkGetBufferDeviceAddress`; now the instance is 1.2.

Next: raise the pin of Fledge once https://github.com/chromealex/fledge/pull/81 is in (`vk.reset` clears 64 KB per call without it), then
texture streaming and virtual textures, OpenGL ES, WebGPU, Metal, Direct3D, the CPU backend, `engine/compute`.
