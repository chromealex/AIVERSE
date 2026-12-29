# fledge-render — pictures with shadows in corners

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-ao-trees.md.

- `ao_passes.fdg`, `ao_frames.fdg`, `ao_steady.fdg`, `ao_ring.fdg`; `engine/render/fledge/AoFrames.cpp` is what is left between the headers and Fledge.
- `HybridAoSoftwareOwner::run` and `HybridAoTemporalOwner::run` take `std::function` now and are no templates.
- The checks of settings (`valid()` in the headers) stay in C++ until `LumaWeavePostProcess.h`, which fills these structures, is in Fledge.
- `fdg_c_offset` counts bytes, whatever the array holds.
- Next: `LumaWeaveHybridAoNativeOpaque*.h`, `NativeAssist`, `NativeDiagnostic`, `HybridAoRuntime.h` with ray tracing hardware, then `LumaWeaveScreenMetal.h`.

Compared with the C++ before: the same calls of the device and the same answers, with GCC and with Clang. Digests: tests/fledge/ao_frames.cpp.

RUN: cloud Linux x64, the test above against a partial build, syntax check of the files that use the changed headers.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
