# fledge-render — shadows in corners with ray tracing hardware

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-ao-frames.md.

- `ao_hardware.fdg` (models of the scene, trees of the card, single passes), `ao_ahead.fdg` (hardware ahead of software, checks of its answers, trials of
  speed); `engine/render/fledge/AoHardware.cpp` is what is left between the headers and Fledge.
- The shader texts and `create...` functions stay in the headers: shaders have their own session.
- The owner of the check and the owner of the assist share their three rooms of buffers in `ao_ahead.fdg`.
- Next: `LumaWeaveHybridNative*.h`, `MaterialQuery.h`, `EvidenceFusion.h`, `HybridAoRuntime.h`, `HybridAoOwner.h`, `BackendPolicy.h`.

Compared with the C++ before: the same calls of the device and the same answers, with GCC and with Clang. Digests: tests/fledge/ao_hardware.cpp.

RUN: cloud Linux x64, the test above and lumaweave_hybrid_ao_gpu_layout against a partial build, syntax check of the files that use the changed headers.
NOT RUN: the full build of the engine, a real graphics card with ray tracing, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
