# fledge-render — shadow pages

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-cameras.md.

- `shadow_pages.fdg`: the pages of the sun and of lamps over `virtual_pages.fdg`: plan, finish, forget. `shadow_wishes.fdg`: what a picture reads and what lies
  beside it, several views together, what a scene without a picture asks for, neighbours drawn at once.
  `sun_shadow.fdg`: windows of the sun, matrices, the filter. `lamp_shadow.fdg`: cones and cubes of lamps, matrices, boxes, the filter.
- `engine/fledge/Shadows.cpp` is what is left between the headers and Fledge. `engine/gfx/VirtualTexturePages.h` got one friend, for the memory of the pages.
- Next: casters (`SunShadowCasterPages.h`, `VirtualShadowLocalCasterPages.h`, `SunShadowStrataLeaves.h`). They still test boxes one by one.

Compared with the C++ before, on random and spoiled inputs, with GCC and with Clang: the same digests (only the sign of a zero differs in places).
Digests: tests/fledge/shadow_maps.cpp. Speeds: docs/fledge/render.md.

RUN: cloud Linux x64, GCC, build with the engine: ctest 199 of 199 selected tests (rendering, MACRO, shadows, cameras, games, Fledge); nemi_tests 280962 checks and nemi_gameplay_tests without a failure.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
