# fledge-render — the owner of LUMA

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-probe-rooms.md.

- `luma_host.fdg`: `LumaHost.h`, `LumaWeaveHybridHost.h`, `VirtualShadowHostSettings.h`. No C functions were made; the headers go with the C++ of the clients.
- `luma_view.fdg`: `luma_layer.fdg` and `ao_layer.fdg` together, in the order of `LumaWeavePostProcess.h`.
- Not here yet: `configureMobileAutomaticAoPbr` of `LumaHost.h`. It goes with `HybridAoSceneHost.h` into the next stage.

Compared with the old headers by a scratch program: 600 random games of 50 frames, each also with a card that fails, 0 of 1201 lines differ with GCC and Clang.
The order of up to four triangles inside one leaf is another one; the scratch program sorts them.
`fledge test luma_host.fdg`: passed, with the tests of the files it uses.

Next: `HybridAoSceneHost.h`, the rosters of casters, then `GeometryScene`.

RUN: cloud Linux x64, the comparison and the tests above.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
