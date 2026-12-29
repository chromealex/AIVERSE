# fledge-render — shadows in corners of LUMA

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-luma-layer.md.

- `ao_layer.fdg` over `ao_owners.fdg` and `ao_scene.fdg`: the second half of `LumaWeavePostProcess.h`, so the whole file is written. Nothing in C++ calls
  them and no C functions were made; the C++ goes with its callers (`docs/fledge/render.md`, "Ready, waits for its callers").
- The other `ao_*` files and `mixed_rays.fdg` got functions that make their empty state. `ao_steady.fdg` writes the matrix of the picture before into both
  sets of numbers, as the C++ around it did.
- The caller must not ask, prepare or trace with a layer whose start failed: `AoAround.ready`.

Compared with the old class by a scratch program: 480 random games of 80 frames, with a card that fails, the same calls and answers with GCC and Clang.
Not compared: `mix_light` and exceptions of the C++. `fledge test`: ao_layer 19 passed, ao_owners 6, ao_scene 6, ao_ring, ao_frames, ao_steady, ao_ahead 2 each.

Next: `LumaHost.h`, the rosters of casters, then `GeometryScene`.

RUN: cloud Linux x64, the comparison and the tests above.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
