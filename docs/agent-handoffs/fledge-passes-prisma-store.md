# fledge-passes — stage 6: PRISMA's pictures, graph and compositor

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `post_store.fdg`, `frame_graph.fdg`, `post_draw.fdg`, `post_compositor.fdg`, `exports/passes.fdg`; C++ side `PrismaStore.h`, `fledge/PrismaStore.cpp`.
- Five headers of the graph are gone; their contracts are tests in Fledge now.
- A recording device saw the same calls from old and new code (`tests/fledge/prisma_calls.cpp`); GCC and Clang, both number modes, 400 scenes of 6 to 17 frames.
- Speeds: `docs/fledge/passes.md`.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), Metal, MSVC, phones, web.

Next: the blocks of `Prisma::resolve` one by one on top of `post_draw.Drawing`.
