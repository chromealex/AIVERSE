# fledge-render — grids of light probes on the card

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-ao-layer.md.

- `probe_rooms.fdg` is the part of `LumaWeaveDdgi*.h` that calls the card. No C functions were made; the headers go with `LumaHost.h`, their only caller.
- `probe_grids.fdg`: `no_picture` can be used from outside.

Compared with the old headers by a scratch program: 600 random games of 400 steps, with a card that fails, the same calls and answers with GCC and Clang.
`fledge test probe_rooms.fdg`: 6 passed.

Next: `LumaHost.h`, the rosters of casters, then `GeometryScene`.

RUN: cloud Linux x64, the comparison and the tests above.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
