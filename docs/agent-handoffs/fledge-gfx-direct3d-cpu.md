# fledge-gfx — stage 4: Direct3D 11 and 9, the backend without a GPU

Owner: render. Branch `claude/project-thread-js72uj` from `claude/project-thread-85kgdi`, target `6.0.0`.

Direct3D is Fledge code now, `engine/gfx/d3d/fledge/direct3d/*.fdg` over the `com` module (library `nemi_d3d_fdg`), and so is the CPU
backend, `engine/gfx/cpu/fledge/*.fdg` (library `nemi_cpu_fdg`). `Direct3DDevice.cpp` and `CpuDevice.cpp` are the `gfx::Device` for callers
in C++. The C++ of both is gone; `engine/gfx/d3d/Direct3D.h` stays for the callers. Tables of speed are in `docs/fledge/gfx.md`.

Run:

- Windows x86-64, MinGW, under Wine: `direct3d_random` 11 and 9 (new, hashes of the C++), the RHI tests on 11 and 9 with a target and with a
  window, the device test on 9, the CPU device test, `fledge_gfx_cpu` (new, hash of the C++). The same with the Fledge library as a DLL,
  as with MSVC: `direct3d_random` 11, RHI on 9, `fledge_gfx_cpu`.
- 200 random frames on 11 and on 9 gave the same pictures and texts of errors as the C++; no COM object is left at the end.
- Linux x86-64: the CPU device test, `fledge_gfx_cpu`, `rt_scene_contract`, `splash_boot_steps`; with Mesa lavapipe `vulkan_two_pass_hiz`,
  `fledge_gfx_vulkan`, `vulkan_backend`, `vulkan_texture_table`, `rt_vulkan_accel`, `vulkan_lod_fade`, `rt_gbuffer_vulkan`,
  `rt_reflection_chain_vulkan`, `rt_hit_lighting_vulkan`. On the tree with the shared branch: `vulkan_backend`, `fledge_gfx_vulkan`,
  `rt_vulkan_accel`. Later all other Vulkan tests passed too.
- Not run: real Windows with a real GPU, MSVC. The device test on 11 stops in Wine's own HLSL compiler, with the old C++ as well.

Failures on the way: on Windows with GCC a call into Fledge costs 0.2 microseconds (every variable of a thread is looked up by a function),
so sets, draws and small writes go through `Commands.h`. A program with the Fledge DLL could not be configured since
`nemi_bunker_wars_fledge_dll` was made in another directory than its command: the target itself copies the DLL now (`Fledge.cmake`).

Vulkan: `updateBuffer` up to 4 KB goes into the list; one write after another in a buffer 25 -> 9 ns (C++ 12), anywhere 25 -> 17 ns.

Still slower than the C++: a small `updateBuffer` that does not follow the one before (12 to 17 ns), of Direct3D (10 to 17 ns, but with the
draw after it faster), an empty Direct3D frame (0.6 to 0.7 microseconds under Wine), an empty pass on another target in Vulkan
(https://github.com/chromealex/fledge/pull/81).

Next: OpenGL ES, WebGL and WebGPU are written and wait for Fledge 81, 84 and 88 in the pin; then the common layer, `engine/compute`, Metal.
