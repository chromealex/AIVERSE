# Fledge, graphics: size of the frame on OpenGL and WebGPU

Base: f86ca1d711 of `claude/project-thread-85kgdi`.

- The whole game was linked for the browser (Emscripten, Release, WebGL 2 and WebGPU) and started in Chromium: the match, the panel and
  the map in the corner worked, the world was black.
- Cause: the devices for OpenGL and WebGPU did not keep the size given to `beginFrame`, so `framebufferWidth()` was 0 and the renderer drew
  the world into one pixel. Vulkan, Direct3D, Metal and the CPU keep it. The tests of the devices gave their own sizes and did not notice.
- Fixed in `engine/gfx/gl/fledge/OpenGLDevice.cpp` and `engine/gfx/webgpu/fledge/WebGPUDevice.cpp`. `gles_capture_transfer` asks for the size
  now: it fails with the device before and passes with this one (llvmpipe).
- After the fix, Chromium on SwiftShader draws the match (`?map=0&spectate`) with WebGL 2 and with WebGPU: the world, shadows, particles, the
  panel and the corner map, no errors of either API. The pack for WebGPU was recorded and translated for this run: 47 programs of 47.
- The web build needs Fledge PR 125 (`getentropy`) or a declaration of `arc4random` in the C flags.

Next: a browser with a real GPU, and a phone.
