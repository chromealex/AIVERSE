# Studio preview sessions — Stage 2b native lifecycle acceptance

Base [4d3d309d](https://github.com/chromealex/AIVERSE/commit/4d3d309d5dadb019ccaf6c1e93b2c385ee07e4a7), branch feature/studio-preview-sessions.

- StudioPreviewRenderer: separate successful submission and retirement service phases. The owner can close an outstanding submitted ticket even if a driver's readback callback completed synchronously. Both slots may submit before waiting for retirement. submittedCount reports outstanding submitted tickets, not hardware execution or a GPU fence. Existing invalidation, idle barriers and readback ownership remain in use.
- Extended existing linked studio_preview_gpu acceptance: change the actual TGA texture at the same byte size with a changed timestamp after a successful frame is queued; stale delivery must contain an error and no pixels; the following request must visibly render the blue replacement. Require a submitted outstanding ticket before close, zero after retirement, and a valid green frame from the surviving independent camera. Added two PNG outputs to the existing fixture. Other fixture checks cover detached heightfield loading, two real native contexts, backpressure, stale camera, planet surface, missing texture, map and Scene sentinel.
- Native fixture is registered for macOS Metal and Linux Vulkan Studio builds, but NOT COMPILED OR RUN in this environment. No full checkout, no Apple GPU. Vulkan may use a software driver; no physical-GPU claim. Windows registration, authored forest pixel fixture, actual asynchronous driver cancellation and latency/memory measurement remain outstanding. Separate phases guarantee a post-submission cancellation point, not that GPU hardware is still executing.

On configured Studio build:
```sh
cmake --build "$BUILD" --target aiverse_studio_preview_gpu_tests --parallel 4
ctest --test-dir "$BUILD" -R '^studio_preview_gpu$' --output-on-failure
```
No merge to main or Hospital pin change. Next: native compile/acceptance and Stage 3 extension owner binding, shared HTML5 viewport, picking, MCP and skills.
