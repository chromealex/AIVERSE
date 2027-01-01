# fledge-render — casters of shadows

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-shadow-pages.md.

- `shadow_leaves.fdg`: that the leaves of a STRATA tree are the whole model, where they lie in a map, which ranges a page draws (also by a tree over them),
  where these lie on the graphics card, which leaves the picture would like to have.
- `shadow_casters.fdg`: which casters are valid, their order, what changed since the last frame for the sun and for lamps, whether two frames have the
  same casters, what a page draws and what of it at once, how many pages a frame may draw.
- `engine/fledge/ShadowCasters.cpp` is what is left between the headers and Fledge. The renderer still draws, and asks `SunVsmCasterRoster::cast` for a page.
- Next: the sources of casters (`SunShadow*Source.h`, `SunShadowWindPose.h`, `SunShadowRigidPose.h`), then passes of the renderer with `gpu.fdg`.

Compared with the C++ before, on random and spoiled inputs, with GCC and with Clang: the same digests. Digests: tests/fledge/shadow_casters.cpp.
Speeds: docs/fledge/render.md.

RUN: cloud Linux x64, GCC, build with the engine: ctest 33 of 33 selected tests (shadows, STRATA, PRISMA, materials, Fledge), nemi_prisma_graph_tests; nemi_tests 280962 checks and nemi_gameplay_tests without a failure.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
