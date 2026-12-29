# fledge-gfx — stage 3: virtual textures, and Vulkan draws faster than in C++

Owner: render. Branch `claude/project-thread-js72uj` from `claude/project-thread-85kgdi`, target `6.0.0`.

Virtual textures and the levels of a streamed texture are Fledge code now: `engine/fledge/virtual_pages.fdg` (slots of the atlas, the page
table), `page_mips.fdg`, `virtual_prefetch.fdg` (which pages to load), `page_archive.fdg` and `texture_residency.fdg`. The headers
`engine/gfx/VirtualTexture*.h` and `TextureMipResidency.h` keep their types and call `engine/fledge/VirtualPages.cpp`. The results are the
same bit for bit: `tests/fledge/virtual_pages.cpp` has hashes of what the C++ gave on random and on wrong inputs.

The Vulkan device got a list of commands: `VulkanDevice.cpp` collects pipelines, textures, uniforms, buffers and draws and sends them with
one call. Draws take 229 to 274 ns, 280 to 506 in C++; the tables are in `docs/fledge/gfx.md`.

Run on Linux x86-64 with Mesa lavapipe and llvmpipe:

- `fledge_virtual_pages` (82 checks), the tests of the `.fdg` files, 30 ctests that use virtual textures.
- 44 ctests with Vulkan pass, the ray tracing, subsurface, weather and virtual shadow ones among them. `markup_opaque_vulkan` skips itself.
- Not run: `liqua_render_vulkan`, `studio_vulkan_panel` (not built here); no real GPU, Android, Windows or macOS, and nothing with a window.

Failures on the way: the resolve of a tile took 0.05 microseconds more than in C++ until its search became one flat loop; the test of the
caster roster needed `StrataTree.cpp` in its program; loops with calls that may allocate are slower than recursion or one outer loop.

Still slower than the C++: a small `updateBuffer` (12 to 25 ns, https://github.com/chromealex/fledge/pull/89 halves the cost of a call), an
empty pass on another target (https://github.com/chromealex/fledge/pull/81), the text of all shaders by 2 %.

Next: OpenGL ES and WebGL (written, wait for Fledge 81 and 84 in the pin), WebGPU (waits for 88), Metal, Direct3D, the CPU backend,
`engine/compute`.

## After it

- `engine/gfx/fledge/Commands.h`: the list of sets and draws, shared by the devices. `setTexture` alone 11 -> 3 ns as in C++, `setUniforms`
  alone 18 -> 8 ns (C++ 25). `fledge_gfx_vulkan` passes.
