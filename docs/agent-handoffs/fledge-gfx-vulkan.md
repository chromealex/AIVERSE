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

Run on Linux x86-64 with Mesa lavapipe:

- 41 Vulkan tests pass, among them `vulkan_backend`, `rt_renderer`, `rt_gbuffer`, `rt_reflections`, `sun_virtual_shadows`,
  `terraweave_vulkan_forest`, `vulkan_texture_table`, `subsurface_frame_vulkan` and `weather_frame_vulkan`.
  `sun_vsm_renderer_casters_vulkan` needs more than its limit of 180 s on this machine: run alone it passes in 276 s, with the old C++
  device too, and prints the same.
- All tests of the `fledge_` group pass, the GLES ones included: `EGL_PLATFORM=surfaceless` gives OpenGL ES 3.2 of Mesa without a display.
- Not run: `liqua_render_vulkan`, `studio_vulkan_panel`; skipped by itself: `markup_opaque_vulkan`. No run on a real GPU, on Android or
  on Windows, and none with a window.

Failures on the way: validation messages for a missing `sType` of nested stages and for placeholder images that were destroyed too early,
both fixed; ray tracing crashed on an instance of version 1.1, which has no `vkGetBufferDeviceAddress`; now the instance is 1.2.

Next: raise the pin of Fledge once https://github.com/chromealex/fledge/pull/81 is in (`vk.reset` clears 64 KB per call without it), then
texture streaming and virtual textures, OpenGL ES, WebGPU, Metal, Direct3D, the CPU backend, `engine/compute`.

Later: the library reads the environment with `getenv` itself (`env` of `state.fdg`). `process` of std brought the start of programs, whose
`posix_spawn` Android has only from API 28, while the engine supports 26. The C and `VulkanDevice.cpp` compile with NDK r27c for
arm64, API 26. Not run on a phone.

## Rays on lavapipe, 2026-12-29

- `rt_renderer_vulkan` crashed in the cloud with the lavapipe of `/opt/lavapipe`, which is built for the browser there. `vkEndCommandBuffer` fails
  on the build of an acceleration structure, and the frame was submitted all the same. The C++ backend before the port (706ff26d5b^) crashes in the
  same place with it, in a small program with the same scene of rays.
- With lavapipe of the system (`/usr/share/vulkan/icd.d`, Mesa 25.2.8) the test passes with 25 checks, and the small program passes too, with
  the code before and with this one, without a message of the validation layer. Use that driver for tests of rays.
- A frame that the driver could not record is not submitted any more: the device is lost, `[vulkan] the driver could not record the frame` says why.
