# Fledge in the engine: gfx

Code: `engine/gfx` and the C++ of `engine/compute`; the shaders are with [render](render.md). Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Shaders of the engine as text for Vulkan and WebGPU: bindings, `main()` with the depth of Vulkan, inputs of four bytes, the hash | `engine/fledge/glsl_text.fdg` | C++ of `engine/gfx/vulkan/VkGlslText.cpp` |

## Measurements and differences

Milliseconds on one core of an x64 Linux machine, `-O2` for the C++ and the release C of Fledge, the best of three.

| Part | C++ | Fledge |
| --- | --- | --- |
| Text of 72 files with shaders, 4.5 MB, to GLSL 4.50 | 12.7 | 13.0 |
| Hash of the same text | 5.9 | 5.8 |

- Shader text: a declaration inside the brackets of a `layout(...)` that stands before `uniform`, which no compiler takes, made the C++
  repeat a piece of the text; now it is left alone. Inputs of bytes at both locations 1 and 1x are filled: the C++ took the name of the
  first for a part of the other. Everything else is the same byte for byte, so the packs of WebGPU stay valid.

GPU-TWIN: none; work on text and calls of the driver, which run once per shader or draw and not over data that a shader could take.
SIMD: the search for words and the copies of text use the vector code of Fledge itself (`split`, slices).
