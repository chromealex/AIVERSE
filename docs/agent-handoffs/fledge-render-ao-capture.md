# fledge-render — shadows in corners for a whole scene

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-mixed-light.md.

- `ao_policy.fdg`, `ao_capture.fdg`, `ao_sources.fdg`; `engine/render/fledge/AoPolicy.cpp`, `AoSources.cpp` and `engine/render/AoCapture.cpp` are what is
  left between the headers and Fledge. `AoCapture.cpp` needs `RtDeform.cpp`, so it is in the lists of the renderer, not in `nemi_fledge`.
- The lists of a capture (shapes, things, pictures before) are kept by C++ and written by Fledge.
- The camera and the line of text of `HybridAoSceneHost.h` are functions of `HybridAoScenePolicy.h` now: `sceneAoEyeMove`, `sceneAoStatus`.
- Next: `LumaWeaveScreenMetal.h`, `LumaWeavePagedGeometryUpload.h`, `LumaWeaveShadowGpu{Upload,Packet}.h`, `LumaWeavePostProcess.h`, `LumaHost.h`.

Compared with the C++ before: the same answers with GCC and with Clang. Digests: tests/fledge/ao_capture.cpp.

RUN: cloud Linux x64, the test above and lumaweave_hybrid_ao_gpu_layout, hybrid_ao_scene_policy, lumaweave_hybrid_ao_geometry_cooker,
lumaweave_hybrid_ao_alpha_registry against a partial build, syntax check of the files that use the changed headers.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
