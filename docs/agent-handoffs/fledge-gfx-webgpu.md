# fledge-gfx — stage 11: WebGPU in Fledge

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/gfx/webgpu/fledge` takes the place of `GfxWebGPU.cpp` and `WgslPack.h`, over the module `webgpu` of Fledge (its PR 88). The CMake
target `nemi_gfx_webgpu` exists for Emscripten only. The reader of the shader pack is `engine/fledge/wgsl_pack.fdg`; its checks are
`tests/fledge/modules/wgsl_pack_test.fdg` in place of `tests/webgpu/wgsl_pack_test.cpp`.

Still C++: `WebGPUDevice.cpp` (the `gfx::Device` for callers in C++) and the small headers around it.

Checked after joining with the shared branch: the page of `tests/webgpu/webgpu_smoke_app.cpp` in Chromium (WebGPU on SwiftShader, the case `webgpu`
of `tools/webgpu/smoke.mjs`: 90 frames, pixels, read-backs, timeline and scissor right), and `python3 tools/fledge/module_tests.py wgsl_pack`.

Not yet: the whole game in a browser with this backend; it follows after landing.

Not run: a real GPU, a phone.

Next: the rest of streaming, which needs Fledge PR 103, then `MetalShaderAssets.h` and the small headers with their callers.
