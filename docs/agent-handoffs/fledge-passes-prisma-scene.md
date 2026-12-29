# fledge-passes — stage 7: PRISMA's passes with depth, light and the last passes

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `post_scene.fdg`, `post_eye.fdg`, `post_finish.fdg`; C++ side `PrismaPasses.h`, `fledge/PrismaPasses.cpp`.
- `tests/fledge/prisma_calls.cpp` gives the sum of the C++ before: GCC and Clang, both number modes. Its sum is unchanged from stage 6.
- `prismaCornerRows` and the like of `PrismaFrame.h` stay only for `tests/fledge/post_passes.cpp`; they go when `Prisma.cpp` has moved.
- Speeds: `docs/fledge/passes.md`.
- Parts of Renderer3D that this thread will not reach soon are offered to other threads.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), Metal, MSVC, phones, web. Traced reflections draw through
`mirror` in hybrid mode; no recorded scene has ray tracing.

Next: bringing frames together, the lens of MACRO, traced reflections, the frame.
