# fledge-gfx — stage 1: shader text for Vulkan and WebGPU

Owner: render. Branch `claude/project-thread-js72uj` from `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/gfx/vulkan/VkGlslText.cpp` is gone; `engine/fledge/glsl_text.fdg` has it, called by `engine/fledge/GlslText.cpp`. The header keeps its
functions. What is different and the times are in `docs/fledge/gfx.md`.

- 60000 random texts and 72 files with shaders: the same as the C++, but for one text that no compiler takes (`docs/fledge/gfx.md`).
- PASSED on Linux x64: `fledge_glsl_text`, `webgpu_glsl_text`, `nemi_vulkan_tests` on lavapipe, `fledge test` of the part,
  `check_feature.py docs/features/fledge-gfx.json`.
- `tools/fledge/generate.py` no longer compiles the C it only wants to read: about 30 s instead of 290 s, the same bytes.

NOT RUN: a browser with WebGPU, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly, the whole suite.

Next: the Vulkan backend itself with `std/vk`, in a Fledge library of its own (`nemi_gfx_fdg`): its state must live longer than the memory
of a call, which the wrappers of `nemi_fdg` free all the time.
- PASSED on Linux x64 with all targets built: `ctest -R fledge_`, 79 of 80. The 80th, `fledge_shaders_gles`, needs EGL, which the cloud
  container does not have: NOT run.
