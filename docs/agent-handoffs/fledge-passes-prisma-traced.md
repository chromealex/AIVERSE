# fledge-passes — stage 9: PRISMA's reflections with rays

Owner: passes (FBX, the passes of Renderer3D, PRISMA). Branch `claude/project-thread-uonxyl`, target `6.0.0`.

- `post_traced.fdg`: how much the card can do in time (`govern`), whether the rays run and why not, the rays, the kernels against noise or the mix with the
  frame before, the last mix with the picture (`trace`), what the rays did (`paths`). It calls `ray_mirror`, `ray_smooth` and `post_passes` directly.
- C++ that stays until the frame moves: `PrismaDrawing::traced`, `Prisma::governTraced`, the measured times and the report in `Prisma::resolve`.
  `engine/render/fledge/RayGiven.h` gives the scene of the rays to Fledge, for this and for `RtReflectionPass::dispatch`.
- Checked with `tests/fledge/prisma_calls.cpp`: 400 scenes and 400 with rays, close views and refusals, each call to the device equal to the C++ before
  (sums 8a7e0673 and 24bfaafc). `tests/fledge/ray_passes.cpp` holds its sums.

NOT RUN: the whole engine and its tests on the merged tree (the core thread does), Metal, MSVC, phones, web, a real card with ray tracing.

Next: frames brought together, the frame.
