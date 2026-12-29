# fledge-render — direct light of lamps on the whole screen

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-ao-capture.md.

- `luma_screen.fdg`, `luma_send.fdg`, `shadow_packet.fdg`; `engine/render/LumaScreen.cpp` and `engine/render/fledge/LumaSend.cpp` go when their callers move.
- `LumaScreen.cpp` needs `RtDeform.cpp`, so it is in the lists of the renderer, not in `nemi_fledge`.
- Next: `LumaWeavePostProcess.h`, `LumaHost.h`, `LumaMixedCasterRoster.h`, as Fledge that calls these files directly.

Compared with the C++ before: the same calls and answers with GCC and with Clang. Digests: tests/fledge/luma_screen.cpp. Not in the comparison: relief and
terrain relief trees, clusters and poses as sources of triangles.

RUN: cloud Linux x64, the test above against a partial build, syntax check of the files that use the changed headers.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
