# fledge-render — light from several kinds of rays

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-ao-hardware.md.

- `mixed_screen.fdg`, `mixed_rays.fdg`; `engine/render/fledge/MixedScreen.cpp`, `MixedRays.cpp` are what is left between the headers and Fledge.
- `LumaWeaveHybridPipelineOwner.h` and `LumaWeaveHybridAoRuntime.h` are gone: only the coordinator and the owner used them.
- `HybridAoOwner::run`, `encodeHybridTraceFrame`, `encodeHybridNativeAoFrame` take `std::function` now and are no templates.
- `HybridViewRuntime` belongs to its coordinator and is no longer made alone.
- `LumaWeaveHybridHost.h` and the retirement of textures wait for `LumaWeavePostProcess.h`.
- Next: `LumaWeaveHybridAo{GpuSources,GeometryCooker,RendererCapture,AlphaRegistry}.h`, `HybridAoSceneHost.h`, `HybridAoScenePolicy.h`, then `LumaWeaveScreenMetal.h`.

Compared with the C++ before: the same calls of the device and the same answers, with GCC and with Clang. Digests: tests/fledge/mixed_light.cpp.

RUN: cloud Linux x64, the test above against a partial build, syntax check of the files that use the changed headers.
NOT RUN: the full build of the engine, a real graphics card with ray tracing, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
