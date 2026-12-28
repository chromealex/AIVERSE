# Fledge in the engine: gfx

Code: `engine/gfx` and the C++ of `engine/compute`; the shaders are with [render](render.md). Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Shaders of the engine as text for Vulkan and WebGPU: bindings, `main()` with the depth of Vulkan, inputs of four bytes, the hash | `engine/fledge/glsl_text.fdg` | C++ of `engine/gfx/vulkan/VkGlslText.cpp` |
| Vulkan device: instance, device, window, memory, buffers, textures, pipelines, draws, compute, ray tracing, reads, times | `engine/gfx/fledge/vulkan/*.fdg` over `vk` of Fledge | C++ of `engine/gfx/vulkan/` (12 files) |

`engine/gfx/fledge` is a Fledge library of its own, `nemi_gfx_fdg`: its state lives as long as the device, not as long as a call. One call
opens the device and gives back a function; every operation goes through it with a number of `GfxOp`. `VulkanDevice.cpp` is the
`gfx::Device` for callers in C++ and goes when they do. GLSL is compiled by glslang there (`VkShaderCompiler.cpp`).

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
Nanoseconds per draw, two runs each: 254 and 242 in C++, 266 and 288 in Fledge; with new uniforms 308 and 325, 354 and 352. `setTexture`
alone 3 and 14, `updateBuffer` 12 to 18 and 24: the call into Fledge costs about 10 ns, small next to the work of a driver for a draw.

- Shader text: a declaration inside the brackets of a `layout(...)` that stands before `uniform`, which no compiler takes, made the C++
  repeat a piece of the text; now it is left alone. Inputs of bytes at both locations 1 and 1x are filled: the C++ took the name of the
  first for a part of the other. Everything else is the same byte for byte, so the packs of WebGPU stay valid.
- Vulkan on 32-bit processors: `vk` and `process` of Fledge are for 64 bits, so 32-bit Android opens no Vulkan device and takes OpenGL ES.
- Vulkan asks for version 1.2 of the API where the loader has it. Ray tracing needs a device of 1.2, which `VK_KHR_ray_query` devices are.

GPU-TWIN: none; work on text and calls of the driver, which run once per shader or draw and not over data that a shader could take.
SIMD: the search for words and the copies of text use the vector code of Fledge itself (`split`, slices).
