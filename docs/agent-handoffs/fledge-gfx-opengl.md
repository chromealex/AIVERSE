# fledge-gfx — stage 10: OpenGL in Fledge

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`engine/gfx/gl/fledge` takes the place of `GfxGL.cpp` and `GlesComputeRuntime.h`: GLES 3, WebGL 2 and desktop OpenGL 3.3 over the module
`gl` of Fledge (its PR 84). The CMake target `nemi_gfx_gl` is linked by the runtime on Linux, Windows, Android and the web and by every
check that had `GfxGL.cpp` among its sources. `tools/fledge/object.sh OUT gl` builds the C for the scripts of the web demos.

Still C++: `OpenGLDevice.cpp` (the `gfx::Device` for callers in C++), `WglWindow.h` (contexts of Studio on Windows), `GLApi.h` for code that calls OpenGL itself.

Checked on Linux with llvmpipe (ES 3.2): all 29 targets of the build that draw or compute with GLES, among them `gl_state_cache_gpu`,
`gles_capture_transfer`, `nereid_sea_gles`, `sun_virtual_shadows_gles`, `compute_gpu_gles`, `pulse_gl_device`. The web demo `physical-sky-mobile`
draws its sky in Chromium. The sources compile for Android arm64 and armv7 (NDK r27c, API 26) and for Windows (MinGW).

Not run: a phone, a real GPU, Windows, macOS (`nemi_hdr_gl`, `nemi_renderbench_gl`), a whole game in a browser.

`web-gl-status-comparison.yml` compared two versions of `GfxGL.cpp` in one tree; now it builds the last commit with the C++ as the other side.

Next: WebGPU, which needs Fledge PR 88.

Later: threads that build programs and the files of programs are Fledge too, see fledge-gfx-build-threads.md.
