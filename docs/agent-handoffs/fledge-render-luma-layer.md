# fledge-render — the light of LUMA in the finished picture

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-luma-screen.md.

- `luma_layer.fdg` (direct light half of `LumaWeavePostProcess.h`) over `luma_owner.fdg` (state of `LumaScreen.cpp` and `LumaSend.cpp`). Moved, waits for the
  switch: nothing in C++ calls them, no C functions were made. The caller hands over the pass of the scene and calls the effects behind the layer itself.
- One difference: none seen. A layer that is started again keeps the views of before, as the old class did; they are not read without a history.
- Next: the shadows in corners of the same header (requests, the choice of the way to trace, the pass that adds them), then `LumaHost.h`.

Compared with the old class by a scratch program: random games of settings, lamps, trees, views, passes and a card that fails; the same calls and answers with
GCC and Clang. `fledge test luma_layer.fdg`: 38 passed.

RUN: cloud Linux x64, the comparison and the tests above.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
