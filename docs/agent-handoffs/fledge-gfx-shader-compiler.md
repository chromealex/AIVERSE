# fledge-gfx — stage 7: the compiler of shaders for Vulkan

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/gfx/fledge/vulkan/shaders.fdg` compiles GLSL with the vendored glslang through its C interface: programs of two stages, compute
shaders, those with ray queries, the files of compiled ones, the recordings for WGSL and `NEMI_VK_SPV_DIR`. `VkShaderCompiler.cpp` keeps
the functions for callers in C++. It hands over the text of `glsl_text.fdg`, which is in the other Fledge library.

New: compute shaders are in the folder of compiled programs too, so from the second start 173 of them take 17 ms, not 414. Up to four
shaders compile at the same time; before, one waited for the other. A file with the wrong length is made again.

Compared with the C++ before it: 34 programs for both kinds of target, 173 compute shaders and 3 with ray queries, recorded from the tests
of Vulkan, and 4700 spoiled texts give the same words and the same messages. A program that is known takes the same time.

Run on Linux x64, GCC 13, Release, with the software driver: `fledge_vulkan_shaders`, `fledge_gfx_vulkan`, `vulkan_backend`,
`vulkan_lod_fade`, `vulkan_two_pass_hiz`, `fledge_kernels_spirv`, `rt_shader_compile`, `rt_gbuffer_shader_compile`, `ssr_shader_compile`,
`terrain_vulkan_glsl` and `splat_gpu_vulkan` pass. Not run: macOS, Windows, Android.
`mutex` of Fledge copies its whole value for every `lock`, and a map in it had a fault (PR 108 of chromealex/fledge), so the table of
programs is memory of C behind a mutex.

Next: the archives of pages, the streaming, GLES/WebGL and WebGPU wait for the next version of Fledge in `generated/VERSION`.
