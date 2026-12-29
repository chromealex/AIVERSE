# fledge-passes — stage 5: draws that the graphics card decides

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `draw_commands.fdg`, `draw_hiding.fdg`, `depth_chain.fdg`, `gpu_owned.fdg`; C++ side `engine/render/fledge/GpuCommands.cpp`.
- A recording device saw the same calls and bytes from old and new code: GCC and Clang, both number modes (`tests/fledge/gpu_commands.cpp`).
- `vulkan_two_pass_hiz` and `vulkan_lod_fade` pass on the software Vulkan driver, built by hand.
- A fault of the old code is fixed, see `docs/fledge/render.md`. Slower by 1 to 12 us for each list of commands; numbers there.
- `GpuLodRuns.h` (Metal) stays C++ until `Renderer3DModelGpu.cpp` moves.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), Metal, MSVC, phones, web.

Next: the rest of the passes of Renderer3D, then the lens, compositor and frame of PRISMA.
