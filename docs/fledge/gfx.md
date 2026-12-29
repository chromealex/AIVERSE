# Fledge in the engine: gfx

Code: `engine/gfx` and the C++ of `engine/compute`; the shaders are with [render](render.md). Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Shaders of the engine as text for Vulkan and WebGPU: bindings, `main()` with the depth of Vulkan, inputs of four bytes, the hash | `engine/fledge/glsl_text.fdg` | C++ of `engine/gfx/vulkan/VkGlslText.cpp` |
| Vulkan device: instance, device, window, memory, buffers, textures, pipelines, draws, compute, ray tracing, reads, times | `engine/gfx/fledge/vulkan/*.fdg` over `vk` of Fledge | C++ of `engine/gfx/vulkan/` (12 files) |
| Virtual textures: slots of the atlas and the page table, mip levels of a page, which pages to load, reading what the GPU asks for, the file of pages; levels of a streamed texture | `engine/fledge/{virtual_pages,page_mips,virtual_prefetch,page_archive,texture_residency}.fdg` | C++ in 8 headers `engine/gfx/VirtualTexture*.h`, `TextureMipResidency.h` |

`engine/gfx/fledge` is a Fledge library of its own, `nemi_gfx_fdg`: its state lives as long as the device, not as long as a call. One call
opens the device and gives back a function; every operation goes through it with a number of `GfxOp`. `VulkanDevice.cpp` is the
`gfx::Device` for callers in C++ and goes when they do. It writes pipelines, textures, uniforms, buffers and draws into a list and sends
that with one call, before any other operation or when the list is full: a call into Fledge costs more than most of them. GLSL is compiled by glslang there (`VkShaderCompiler.cpp`).

## Measurements and differences

Milliseconds on one core of an x64 Linux machine, `-O2` for the C++ and the release C of Fledge, the best of three.

| Part | C++ | Fledge |
| --- | --- | --- |
| Text of 72 files with shaders, 4.5 MB, to GLSL 4.50 | 12.7 | 13.0 |
| Hash of the same text | 5.9 | 5.8 |

Vulkan, instructions per operation with those of the driver (lavapipe, callgrind; times of so short calls are noise on a shared machine):

| Operation | C++ | Fledge |
| --- | --- | --- |
| Empty frame | 127206 | 127919 |
| Change of the render target with an empty pass | 59542 | 59938 |

These need `vk.reset` of [Fledge 81](https://github.com/chromealex/fledge/pull/81); before it a call that fills structs clears 64 KB more.
Nanoseconds per operation, two runs each on a machine with other work:

| Operation | C++ | Fledge |
| --- | --- | --- |
| Draw | 280, 298 | 229, 236 |
| Draw with new uniforms of 64 bytes | 429, 506 | 249, 274 |
| Draw with new uniforms and another texture | 4857, 6306 | 5740, 5785 |
| Draw with everything new | 6054, 7070 | 5881, 6141 |
| Scissor and viewport | 1593, 1619 | 391, 459 |
| `setUniforms` alone | 25, 28 | 8 |
| `setTexture` alone | 3 | 3 |
| `updateBuffer`, small | 12, 16 | 25 |

Sets and draws go into a list (`engine/gfx/fledge/Commands.h`); a texture or uniforms set again before a draw take the place of the ones
before. `updateBuffer` is one call into Fledge, which [Fledge 89](https://github.com/chromealex/fledge/pull/89) makes twice as fast.

Virtual textures, microseconds, with the calls of Fledge 89 (before it a call costs 12 ns more):

| Operation | C++ | Fledge |
| --- | --- | --- |
| The slot of a tile that is there | 0.037 | 0.016 |
| The slot of a tile or of a coarser one | 0.103 | 0.056 |
| Reserve and complete a page | 0.868 | 0.881 |
| Table after one new page | 7.0 | 3.0 |
| Whole table | 1706 | 232 |
| Mip levels of a page, sRGB | 915 | 213 |
| Mip levels of a page, linear | 228 | 85 |
| File of pages of a picture 1024x1024 | 22640 | 18047 |
| Pages for 64 regions | 2587 | 279 |
| Reading what the GPU asks for, 320x180 | 2430 | 113 |

- Shader text: a declaration inside the brackets of a `layout(...)` that stands before `uniform`, which no compiler takes, made the C++
  repeat a piece of the text; now it is left alone. Inputs of bytes at both locations 1 and 1x are filled: the C++ took the name of the
  first for a part of the other. Everything else is the same byte for byte, so the packs of WebGPU stay valid.
- Vulkan on 32-bit processors: `vk` and `process` of Fledge are for 64 bits, so 32-bit Android opens no Vulkan device and takes OpenGL ES.
- Vulkan asks for version 1.2 of the API where the loader has it. Ray tracing needs a device of 1.2, which `VK_KHR_ray_query` devices are.
- Virtual textures: the results are the same, bit for bit, on random work (`tests/fledge/virtual_pages.cpp` has the hashes of the C++).

GPU-TWIN: none; text and calls of the driver run once per shader or draw and not over data that a shader could take. The table of pages is
what shaders read; who gets a slot depends on the order of the requests, and the levels of a page are made where the page is loaded.
SIMD: the search for words and the copies of text use the vector code of Fledge itself (`split`, slices).
